#include "webcity/EnemySquadPolicy.h"

#include <cstdlib>
#include <iostream>
#include <vector>

using namespace webcity;

namespace {
void check(bool condition, const char* message) {
    if (!condition) {
        std::cerr << "FAIL: " << message << '\n';
        std::exit(EXIT_FAILURE);
    }
}
}

int main() {
    EnemySquadPolicy policy;
    check(policy.is_valid(), "default squad policy config is valid");

    const std::vector<SquadMemberInput> squad{
        {101, SquadArchetype::Grunt, 80, 120, 900, 850, 0, true, false, true,
         false, false, false, false},
        {102, SquadArchetype::Boss, 70, 220, 1000, 900, 0, true, false, true,
         false, false, false, true},
        {103, SquadArchetype::Ranged, 90, 900, 800, 900, 0, true, false, true,
         false, false, true, false},
        {104, SquadArchetype::Bruiser, 60, 390, 900, 800, 0, true, false, true,
         false, true, false, false},
        {105, SquadArchetype::Grunt, 99, 100, 100, 800, 0, true, false, true,
         false, false, false, false},
        {106, SquadArchetype::Grunt, 100, 90, 900, 800, 0, true, true, true,
         false, false, false, false},
        {107, SquadArchetype::Grunt, 40, 350, 900, 800, 500, true, false, true,
         false, true, false, false}
    };

    const SquadTacticsResult result = policy.evaluate(squad);
    check(result.configuration_valid, "result marks config valid");
    check(result.members.size() == squad.size(), "one decision is returned per input entry");
    check(result.committed_attackers == 0, "initial squad has no committed attacks");
    check(result.new_attackers == 2, "attacker budget limits new attacks to two");
    check(result.flankers == 1, "flanker budget is respected");
    check(result.members[1].action == SquadAction::Attack && result.members[1].start_attack,
          "boss phase telegraph receives first attack slot");
    check(result.members[2].action == SquadAction::Attack && result.members[2].start_attack,
          "ranged enemy with clear shot receives second attack slot");
    check(result.members[0].action == SquadAction::QueuedAttack &&
          result.members[0].retry_after_ms > 0,
          "excess melee attacker is queued rather than starting another attack");
    check(result.members[3].action == SquadAction::Flank,
          "eligible bruiser uses available flank path");
    check(result.members[4].action == SquadAction::Retreat,
          "low-health non-boss retreats before taking an attack slot");
    check(result.members[5].action == SquadAction::Recover,
          "stunned enemy enters recovery");
    check(result.members[6].action == SquadAction::Recover,
          "enemy with active attack cooldown waits in recovery");

    const std::vector<SquadMemberInput> committed{
        {201, SquadArchetype::Grunt, 10, 800, 900, 900, 500, true, false, false,
         true, false, false, false},
        {202, SquadArchetype::Bruiser, 80, 150, 900, 900, 0, true, false, true,
         false, false, false, false},
        {203, SquadArchetype::Grunt, 90, 160, 900, 900, 0, true, false, true,
         false, false, false, false}
    };
    const auto committed_result = policy.evaluate(committed);
    check(committed_result.committed_attackers == 1,
          "committed attack is preserved and counted");
    check(committed_result.new_attackers == 1,
          "only one additional attack starts when one is already committed");
    check(committed_result.members[0].action == SquadAction::Attack &&
          !committed_result.members[0].start_attack,
          "committed attack survives LOS/cooldown change and is never re-triggered");
    check(committed_result.members[2].action == SquadAction::Attack &&
          committed_result.members[2].start_attack,
          "higher threat-priority ready member takes the remaining slot");
    check(committed_result.members[1].action == SquadAction::QueuedAttack,
          "lower-priority member waits for the next attack slot");

    const std::vector<SquadMemberInput> deterministic{
        {9, SquadArchetype::Grunt, 50, 180, 900, 800, 0, true, false, true,
         false, false, false, false},
        {4, SquadArchetype::Bruiser, 50, 180, 900, 800, 0, true, false, true,
         false, false, false, false},
        {7, SquadArchetype::Grunt, 50, 180, 900, 800, 0, true, false, true,
         false, false, false, false}
    };
    const auto tie_result = policy.evaluate(deterministic);
    check(tie_result.members[1].action == SquadAction::Attack &&
          tie_result.members[2].action == SquadAction::Attack,
          "equal candidates use stable member-id tie breaking");
    check(tie_result.members[0].action == SquadAction::QueuedAttack,
          "last equal candidate remains queued");

    const std::vector<SquadMemberInput> unsafe{
        {301, SquadArchetype::Grunt, 100, 90, 900, 900, 0, true, false, false,
         false, false, false, false},
        {302, SquadArchetype::Ranged, 90, 400, 900, 900, 0, true, false, true,
         false, false, true, false},
        {303, SquadArchetype::Grunt, 30, 200, 900, 900, 0, false, false, true,
         false, false, false, false},
        {0, SquadArchetype::Boss, 100, 100, 1000, 1000, 0, true, false, true,
         false, false, false, true}
    };
    const auto unsafe_result = policy.evaluate(unsafe);
    check(unsafe_result.members[0].action == SquadAction::Reposition,
          "melee enemy without line of sight repositions");
    check(unsafe_result.members[1].action == SquadAction::Reposition,
          "ranged enemy inside its minimum range repositions");
    check(unsafe_result.members[2].action == SquadAction::Inactive,
          "dead enemy stays inactive");
    check(unsafe_result.members[3].action == SquadAction::Inactive,
          "zero ID is rejected");

    const std::vector<SquadMemberInput> duplicates{
        {401, SquadArchetype::Grunt, 70, 100, 900, 900, 0, true, false, true,
         false, false, false, false},
        {401, SquadArchetype::Bruiser, 99, 100, 900, 900, 0, true, false, true,
         false, false, false, false}
    };
    const auto duplicate_result = policy.evaluate(duplicates);
    check(duplicate_result.members[0].action == SquadAction::Attack,
          "first unique member ID is evaluated");
    check(duplicate_result.members[1].action == SquadAction::Inactive,
          "duplicate member ID cannot consume a second slot");

    SquadTacticsConfig invalid;
    invalid.max_simultaneous_attackers = 0;
    EnemySquadPolicy invalid_policy(invalid);
    check(!invalid_policy.is_valid(), "zero attack slots invalidate the config");
    const auto fail_closed = invalid_policy.evaluate(squad);
    check(!fail_closed.configuration_valid, "invalid config is exposed in result");
    for (const auto& decision : fail_closed.members) {
        check(decision.action == SquadAction::Guard && !decision.start_attack,
              "invalid policy never initiates an attack");
    }

    std::cout << "EnemySquadPolicyTests: all checks passed\n";
    return EXIT_SUCCESS;
}
