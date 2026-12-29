#pragma once

#include <cstddef>
#include <cstdint>
#include <vector>

namespace webcity {

enum class SquadArchetype : std::uint8_t {
    Grunt,
    Ranged,
    Bruiser,
    Boss
};

enum class SquadAction : std::uint8_t {
    Inactive,
    Attack,
    QueuedAttack,
    Flank,
    RangedSupport,
    Guard,
    Recover,
    Retreat,
    Reposition
};

struct SquadTacticsConfig {
    std::uint8_t max_simultaneous_attackers{2};
    std::uint8_t max_flankers{1};
    std::uint16_t melee_attack_range_cm{280};
    std::uint16_t ranged_min_range_cm{620};
    std::uint16_t ranged_max_range_cm{1650};
    std::uint16_t minimum_attack_stamina_permille{250};
    std::uint16_t retreat_health_permille{150};
    std::uint32_t queued_attack_gap_ms{450};
    std::uint32_t maximum_queue_delay_ms{2700};
};

struct SquadMemberInput {
    std::uint64_t member_id{0};
    SquadArchetype archetype{SquadArchetype::Grunt};
    std::uint8_t threat_priority{50};
    std::uint16_t distance_to_hero_cm{0};
    std::uint16_t health_permille{1000};
    std::uint16_t stamina_permille{1000};
    std::uint32_t attack_cooldown_remaining_ms{0};
    bool alive{true};
    bool stunned{false};
    bool has_line_of_sight{true};
    bool is_committed_to_attack{false};
    bool flank_path_available{false};
    bool has_clear_ranged_shot{false};
    bool boss_phase_telegraph_ready{false};
};

struct SquadMemberDecision {
    std::uint64_t member_id{0};
    SquadAction action{SquadAction::Inactive};
    bool start_attack{false};
    std::uint32_t retry_after_ms{0};
    std::uint16_t movement_scale_permille{1000};
};

struct SquadTacticsResult {
    std::vector<SquadMemberDecision> members;
    std::uint8_t committed_attackers{0};
    std::uint8_t new_attackers{0};
    std::uint8_t flankers{0};
    bool configuration_valid{true};
};

/** Deterministic, actor-free coordination policy for a small enemy group. */
class EnemySquadPolicy {
public:
    explicit EnemySquadPolicy(SquadTacticsConfig config = {});

    SquadTacticsResult evaluate(const std::vector<SquadMemberInput>& members) const;
    bool is_valid() const noexcept { return configuration_valid_; }

private:
    SquadTacticsConfig config_;
    bool configuration_valid_{true};
};

}  // namespace webcity
