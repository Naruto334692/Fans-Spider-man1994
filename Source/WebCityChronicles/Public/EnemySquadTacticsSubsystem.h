#pragma once

#include "CoreMinimal.h"
#include "Subsystems/WorldSubsystem.h"
#include "EnemySquadTacticsSubsystem.generated.h"

UENUM(BlueprintType)
enum class EEnemySquadArchetype : uint8
{
    Grunt UMETA(DisplayName = "Grunt"),
    Ranged UMETA(DisplayName = "Ranged"),
    Bruiser UMETA(DisplayName = "Bruiser"),
    Boss UMETA(DisplayName = "Boss")
};

UENUM(BlueprintType)
enum class EEnemySquadAction : uint8
{
    Inactive UMETA(DisplayName = "Inactive"),
    Attack UMETA(DisplayName = "Attack"),
    QueuedAttack UMETA(DisplayName = "Queued Attack"),
    Flank UMETA(DisplayName = "Flank"),
    RangedSupport UMETA(DisplayName = "Ranged Support"),
    Guard UMETA(DisplayName = "Guard"),
    Recover UMETA(DisplayName = "Recover"),
    Retreat UMETA(DisplayName = "Retreat"),
    Reposition UMETA(DisplayName = "Reposition")
};

USTRUCT(BlueprintType)
struct FEnemySquadMemberInput
{
    GENERATED_BODY()

    UPROPERTY(EditAnywhere, BlueprintReadWrite, Category = "Enemy Squad")
    int64 MemberId = 0;

    UPROPERTY(EditAnywhere, BlueprintReadWrite, Category = "Enemy Squad")
    EEnemySquadArchetype Archetype = EEnemySquadArchetype::Grunt;

    UPROPERTY(EditAnywhere, BlueprintReadWrite, Category = "Enemy Squad", meta = (ClampMin = "0", ClampMax = "100"))
    uint8 ThreatPriority = 50;

    UPROPERTY(EditAnywhere, BlueprintReadWrite, Category = "Enemy Squad", meta = (ClampMin = "0", ClampMax = "65535"))
    uint16 DistanceToHeroCm = 0;

    UPROPERTY(EditAnywhere, BlueprintReadWrite, Category = "Enemy Squad", meta = (ClampMin = "0", ClampMax = "1000"))
    uint16 HealthPermille = 1000;

    UPROPERTY(EditAnywhere, BlueprintReadWrite, Category = "Enemy Squad", meta = (ClampMin = "0", ClampMax = "1000"))
    uint16 StaminaPermille = 1000;

    UPROPERTY(EditAnywhere, BlueprintReadWrite, Category = "Enemy Squad", meta = (ClampMin = "0"))
    int32 AttackCooldownRemainingMs = 0;

    UPROPERTY(EditAnywhere, BlueprintReadWrite, Category = "Enemy Squad")
    bool bAlive = true;

    UPROPERTY(EditAnywhere, BlueprintReadWrite, Category = "Enemy Squad")
    bool bStunned = false;

    UPROPERTY(EditAnywhere, BlueprintReadWrite, Category = "Enemy Squad")
    bool bHasLineOfSight = true;

    UPROPERTY(EditAnywhere, BlueprintReadWrite, Category = "Enemy Squad")
    bool bIsCommittedToAttack = false;

    UPROPERTY(EditAnywhere, BlueprintReadWrite, Category = "Enemy Squad")
    bool bFlankPathAvailable = false;

    UPROPERTY(EditAnywhere, BlueprintReadWrite, Category = "Enemy Squad")
    bool bHasClearRangedShot = false;

    UPROPERTY(EditAnywhere, BlueprintReadWrite, Category = "Enemy Squad")
    bool bBossPhaseTelegraphReady = false;
};

USTRUCT(BlueprintType)
struct FEnemySquadMemberDecision
{
    GENERATED_BODY()

    UPROPERTY(BlueprintReadOnly, Category = "Enemy Squad")
    int64 MemberId = 0;

    UPROPERTY(BlueprintReadOnly, Category = "Enemy Squad")
    EEnemySquadAction Action = EEnemySquadAction::Inactive;

    UPROPERTY(BlueprintReadOnly, Category = "Enemy Squad")
    bool bStartAttack = false;

    UPROPERTY(BlueprintReadOnly, Category = "Enemy Squad", meta = (ClampMin = "0"))
    int32 RetryAfterMs = 0;

    UPROPERTY(BlueprintReadOnly, Category = "Enemy Squad", meta = (ClampMin = "0", ClampMax = "1500"))
    uint16 MovementScalePermille = 1000;
};

USTRUCT(BlueprintType)
struct FEnemySquadTacticsResult
{
    GENERATED_BODY()

    UPROPERTY(BlueprintReadOnly, Category = "Enemy Squad")
    TArray<FEnemySquadMemberDecision> Members;

    UPROPERTY(BlueprintReadOnly, Category = "Enemy Squad")
    uint8 CommittedAttackers = 0;

    UPROPERTY(BlueprintReadOnly, Category = "Enemy Squad")
    uint8 NewAttackers = 0;

    UPROPERTY(BlueprintReadOnly, Category = "Enemy Squad")
    uint8 Flankers = 0;

    UPROPERTY(BlueprintReadOnly, Category = "Enemy Squad")
    bool bConfigurationValid = true;
};

struct FEnemySquadTacticsSubsystemImpl;

/** Batch decision subsystem; call from a BT Service or StateTree task, not every frame. */
UCLASS()
class WEBCITYCHRONICLES_API UEnemySquadTacticsSubsystem : public UWorldSubsystem
{
    GENERATED_BODY()

public:
    UEnemySquadTacticsSubsystem();
    virtual ~UEnemySquadTacticsSubsystem() override;
    virtual void Initialize(FSubsystemCollectionBase& Collection) override;
    virtual void Deinitialize() override;

    UFUNCTION(BlueprintCallable, Category = "Enemy Squad|Tactics")
    FEnemySquadTacticsResult EvaluateSquadTactics(
        const TArray<FEnemySquadMemberInput>& Members) const;

private:
    TUniquePtr<FEnemySquadTacticsSubsystemImpl> Runtime;
};
