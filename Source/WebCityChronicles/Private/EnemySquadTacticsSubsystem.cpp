#include "EnemySquadTacticsSubsystem.h"
#include "webcity/EnemySquadPolicy.h"

namespace
{
    webcity::SquadArchetype ToCore(EEnemySquadArchetype Value)
    {
        switch (Value)
        {
            case EEnemySquadArchetype::Ranged: return webcity::SquadArchetype::Ranged;
            case EEnemySquadArchetype::Bruiser: return webcity::SquadArchetype::Bruiser;
            case EEnemySquadArchetype::Boss: return webcity::SquadArchetype::Boss;
            default: return webcity::SquadArchetype::Grunt;
        }
    }

    EEnemySquadAction ToBlueprint(webcity::SquadAction Value)
    {
        switch (Value)
        {
            case webcity::SquadAction::Attack: return EEnemySquadAction::Attack;
            case webcity::SquadAction::QueuedAttack: return EEnemySquadAction::QueuedAttack;
            case webcity::SquadAction::Flank: return EEnemySquadAction::Flank;
            case webcity::SquadAction::RangedSupport: return EEnemySquadAction::RangedSupport;
            case webcity::SquadAction::Guard: return EEnemySquadAction::Guard;
            case webcity::SquadAction::Recover: return EEnemySquadAction::Recover;
            case webcity::SquadAction::Retreat: return EEnemySquadAction::Retreat;
            case webcity::SquadAction::Reposition: return EEnemySquadAction::Reposition;
            default: return EEnemySquadAction::Inactive;
        }
    }
}

struct FEnemySquadTacticsSubsystemImpl
{
    webcity::EnemySquadPolicy Policy;
};

UEnemySquadTacticsSubsystem::UEnemySquadTacticsSubsystem() = default;
UEnemySquadTacticsSubsystem::~UEnemySquadTacticsSubsystem() = default;

void UEnemySquadTacticsSubsystem::Initialize(FSubsystemCollectionBase& Collection)
{
    Super::Initialize(Collection);
    Runtime = MakeUnique<FEnemySquadTacticsSubsystemImpl>();
}

void UEnemySquadTacticsSubsystem::Deinitialize()
{
    Runtime.Reset();
    Super::Deinitialize();
}

FEnemySquadTacticsResult UEnemySquadTacticsSubsystem::EvaluateSquadTactics(
    const TArray<FEnemySquadMemberInput>& Members) const
{
    FEnemySquadTacticsResult Result;
    Result.Members.SetNum(Members.Num());
    if (!Runtime)
    {
        Result.bConfigurationValid = false;
        for (FEnemySquadMemberDecision& Decision : Result.Members)
        {
            Decision.Action = EEnemySquadAction::Guard;
            Decision.MovementScalePermille = 0;
        }
        return Result;
    }

    std::vector<webcity::SquadMemberInput> CoreMembers;
    CoreMembers.reserve(static_cast<std::size_t>(Members.Num()));
    for (const FEnemySquadMemberInput& Member : Members)
    {
        webcity::SquadMemberInput Input;
        Input.member_id = Member.MemberId > 0 ? static_cast<uint64>(Member.MemberId) : 0;
        Input.archetype = ToCore(Member.Archetype);
        Input.threat_priority = Member.ThreatPriority;
        Input.distance_to_hero_cm = Member.DistanceToHeroCm;
        Input.health_permille = Member.HealthPermille;
        Input.stamina_permille = Member.StaminaPermille;
        Input.attack_cooldown_remaining_ms = Member.AttackCooldownRemainingMs > 0
            ? static_cast<uint32>(Member.AttackCooldownRemainingMs) : 0;
        Input.alive = Member.bAlive;
        Input.stunned = Member.bStunned;
        Input.has_line_of_sight = Member.bHasLineOfSight;
        Input.is_committed_to_attack = Member.bIsCommittedToAttack;
        Input.flank_path_available = Member.bFlankPathAvailable;
        Input.has_clear_ranged_shot = Member.bHasClearRangedShot;
        Input.boss_phase_telegraph_ready = Member.bBossPhaseTelegraphReady;
        CoreMembers.push_back(Input);
    }

    const webcity::SquadTacticsResult CoreResult = Runtime->Policy.evaluate(CoreMembers);
    Result.bConfigurationValid = CoreResult.configuration_valid;
    Result.CommittedAttackers = CoreResult.committed_attackers;
    Result.NewAttackers = CoreResult.new_attackers;
    Result.Flankers = CoreResult.flankers;
    for (int32 Index = 0; Index < Members.Num(); ++Index)
    {
        const webcity::SquadMemberDecision& CoreDecision = CoreResult.members[static_cast<std::size_t>(Index)];
        FEnemySquadMemberDecision& Decision = Result.Members[Index];
        Decision.MemberId = Members[Index].MemberId;
        Decision.Action = ToBlueprint(CoreDecision.action);
        Decision.bStartAttack = CoreDecision.start_attack;
        Decision.RetryAfterMs = static_cast<int32>(FMath::Min<std::uint32>(CoreDecision.retry_after_ms, MAX_int32));
        Decision.MovementScalePermille = CoreDecision.movement_scale_permille;
    }
    return Result;
}
