#include "webcity/EnemySquadPolicy.h"

#include <algorithm>
#include <limits>
#include <unordered_set>
#include <vector>

namespace webcity {
namespace {

struct Candidate {
    std::size_t index{0};
    std::uint64_t member_id{0};
    bool committed{false};
    bool boss_telegraph{false};
    std::uint8_t priority{0};
    std::uint16_t distance{0};
};

bool is_known_archetype(SquadArchetype value) {
    switch (value) {
        case SquadArchetype::Grunt:
        case SquadArchetype::Ranged:
        case SquadArchetype::Bruiser:
        case SquadArchetype::Boss:
            return true;
    }
    return false;
}

std::uint32_t bounded_queue_delay(std::uint32_t gap, std::size_t rank,
                                  std::size_t capacity, std::uint32_t maximum) {
    const std::size_t extra = rank >= capacity ? rank - capacity + 1U : 0U;
    if (extra == 0U || gap == 0U) {
        return 0;
    }
    const std::uint64_t delay = static_cast<std::uint64_t>(extra) * gap;
    return static_cast<std::uint32_t>(std::min<std::uint64_t>(delay, maximum));
}

}  // namespace

EnemySquadPolicy::EnemySquadPolicy(SquadTacticsConfig config) : config_(config) {
    configuration_valid_ = config_.max_simultaneous_attackers > 0 &&
        config_.max_flankers <= 8 &&
        config_.melee_attack_range_cm > 0 &&
        config_.ranged_min_range_cm > 0 &&
        config_.ranged_max_range_cm > config_.ranged_min_range_cm &&
        config_.minimum_attack_stamina_permille <= 1000 &&
        config_.retreat_health_permille <= 1000 &&
        config_.queued_attack_gap_ms > 0 &&
        config_.maximum_queue_delay_ms >= config_.queued_attack_gap_ms;
}

SquadTacticsResult EnemySquadPolicy::evaluate(
    const std::vector<SquadMemberInput>& members) const {
    SquadTacticsResult result;
    result.configuration_valid = configuration_valid_;
    result.members.resize(members.size());

    if (!configuration_valid_) {
        for (std::size_t i = 0; i < members.size(); ++i) {
            result.members[i].member_id = members[i].member_id;
            result.members[i].action = SquadAction::Guard;
            result.members[i].movement_scale_permille = 0;
        }
        return result;
    }

    std::unordered_set<std::uint64_t> seen_ids;
    seen_ids.reserve(members.size());
    std::vector<Candidate> attack_candidates;
    attack_candidates.reserve(members.size());
    std::vector<std::size_t> flank_candidates;
    flank_candidates.reserve(members.size());

    // First pass: produce fail-safe base decisions and collect unique eligible actors.
    for (std::size_t i = 0; i < members.size(); ++i) {
        const SquadMemberInput& member = members[i];
        SquadMemberDecision& decision = result.members[i];
        decision.member_id = member.member_id;
        decision.action = SquadAction::Inactive;
        decision.movement_scale_permille = 1000;

        if (member.member_id == 0 || !seen_ids.insert(member.member_id).second ||
            !is_known_archetype(member.archetype) || !member.alive) {
            continue;
        }

        if (member.health_permille > 1000 || member.stamina_permille > 1000) {
            decision.action = SquadAction::Guard;
            decision.movement_scale_permille = 0;
            continue;
        }

        if (member.stunned) {
            decision.action = SquadAction::Recover;
            decision.movement_scale_permille = 650;
            continue;
        }

        // Preserve an already-started attack across LOS/range/cooldown changes.
        // Stun and death still interrupt it; the policy never re-triggers its montage.
        if (member.is_committed_to_attack) {
            attack_candidates.push_back({i, member.member_id, true,
                member.archetype == SquadArchetype::Boss && member.boss_phase_telegraph_ready,
                member.threat_priority, member.distance_to_hero_cm});
            continue;
        }

        if (member.health_permille <= config_.retreat_health_permille &&
            member.archetype != SquadArchetype::Boss) {
            decision.action = SquadAction::Retreat;
            decision.movement_scale_permille = 1250;
            continue;
        }

        if (member.attack_cooldown_remaining_ms > 0) {
            decision.action = SquadAction::Recover;
            decision.movement_scale_permille = 650;
            continue;
        }

        if (!member.has_line_of_sight) {
            if (member.flank_path_available && member.archetype != SquadArchetype::Ranged) {
                flank_candidates.push_back(i);
                decision.action = SquadAction::Guard;
            } else {
                decision.action = SquadAction::Reposition;
                decision.movement_scale_permille = 900;
            }
            continue;
        }

        const bool ranged = member.archetype == SquadArchetype::Ranged;
        if (ranged && (member.distance_to_hero_cm < config_.ranged_min_range_cm ||
                       member.distance_to_hero_cm > config_.ranged_max_range_cm)) {
            decision.action = SquadAction::Reposition;
            decision.movement_scale_permille = 850;
            continue;
        }

        const bool in_melee_range = member.distance_to_hero_cm <= config_.melee_attack_range_cm;
        const bool ranged_ready = ranged && member.has_clear_ranged_shot;
        const bool stamina_ready = member.stamina_permille >= config_.minimum_attack_stamina_permille;
        const bool can_attack = stamina_ready && (ranged_ready || (!ranged && in_melee_range));

        if (can_attack) {
            attack_candidates.push_back({i, member.member_id, false,
                member.archetype == SquadArchetype::Boss && member.boss_phase_telegraph_ready,
                member.threat_priority, member.distance_to_hero_cm});
        } else if (member.flank_path_available && !ranged) {
            flank_candidates.push_back(i);
            decision.action = SquadAction::Guard;
        } else if (ranged) {
            decision.action = SquadAction::RangedSupport;
            decision.movement_scale_permille = 750;
        } else {
            decision.action = SquadAction::Guard;
        }
    }

    // Keep already committed attacks first, then prioritize boss phase telegraphs,
    // threat value, distance and finally stable member ID.
    std::sort(attack_candidates.begin(), attack_candidates.end(),
        [](const Candidate& left, const Candidate& right) {
            if (left.committed != right.committed) return left.committed > right.committed;
            if (left.boss_telegraph != right.boss_telegraph) return left.boss_telegraph > right.boss_telegraph;
            if (left.priority != right.priority) return left.priority > right.priority;
            if (left.distance != right.distance) return left.distance < right.distance;
            return left.member_id < right.member_id;
        });

    std::size_t committed_count = 0;
    for (const Candidate& candidate : attack_candidates) {
        if (candidate.committed) {
            ++committed_count;
            SquadMemberDecision& decision = result.members[candidate.index];
            decision.action = SquadAction::Attack;
            decision.start_attack = false;  // Never re-trigger an attack already in progress.
        }
    }
    result.committed_attackers = static_cast<std::uint8_t>(
        std::min<std::size_t>(committed_count, 255U));

    std::size_t available_slots = committed_count >= config_.max_simultaneous_attackers
        ? 0U : static_cast<std::size_t>(config_.max_simultaneous_attackers) - committed_count;
    std::size_t new_count = 0;
    std::size_t flank_count = 0;

    for (std::size_t rank = 0; rank < attack_candidates.size(); ++rank) {
        const Candidate& candidate = attack_candidates[rank];
        if (candidate.committed) {
            continue;
        }

        SquadMemberDecision& decision = result.members[candidate.index];
        if (available_slots > 0U) {
            decision.action = SquadAction::Attack;
            decision.start_attack = true;
            decision.retry_after_ms = 0;
            --available_slots;
            ++new_count;
        } else {
            decision.action = SquadAction::QueuedAttack;
            decision.start_attack = false;
            decision.retry_after_ms = bounded_queue_delay(
                config_.queued_attack_gap_ms, rank, config_.max_simultaneous_attackers,
                config_.maximum_queue_delay_ms);
        }
    }

    // Assign flankers only after attack slots are distributed. A flanker changes
    // position but does not independently start an attack in this update.
    std::sort(flank_candidates.begin(), flank_candidates.end(),
        [&members](std::size_t left, std::size_t right) {
            if (members[left].threat_priority != members[right].threat_priority) {
                return members[left].threat_priority > members[right].threat_priority;
            }
            if (members[left].distance_to_hero_cm != members[right].distance_to_hero_cm) {
                return members[left].distance_to_hero_cm > members[right].distance_to_hero_cm;
            }
            return members[left].member_id < members[right].member_id;
        });

    for (const std::size_t index : flank_candidates) {
        if (flank_count >= config_.max_flankers) {
            break;
        }
        SquadMemberDecision& decision = result.members[index];
        if (decision.action == SquadAction::Guard) {
            decision.action = SquadAction::Flank;
            decision.start_attack = false;
            decision.movement_scale_permille = 1100;
            ++flank_count;
        }
    }

    result.new_attackers = static_cast<std::uint8_t>(std::min<std::size_t>(new_count, 255U));
    result.flankers = static_cast<std::uint8_t>(std::min<std::size_t>(flank_count, 255U));
    return result;
}

}  // namespace webcity
