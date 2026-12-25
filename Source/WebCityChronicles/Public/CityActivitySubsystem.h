#pragma once

#include "CoreMinimal.h"
#include "Subsystems/WorldSubsystem.h"
#include "CityActivitySubsystem.generated.h"

UENUM(BlueprintType)
enum class ECityPolicePhase : uint8
{
    Monitoring UMETA(DisplayName = "Monitoring"),
    EnRoute UMETA(DisplayName = "En Route"),
    Containment UMETA(DisplayName = "Containment"),
    Investigating UMETA(DisplayName = "Investigating")
};

UENUM(BlueprintType)
enum class ECityTrafficDirective : uint8
{
    Resume UMETA(DisplayName = "Resume"),
    SlowDown UMETA(DisplayName = "Slow Down"),
    YieldToEmergency UMETA(DisplayName = "Yield To Emergency"),
    Reroute UMETA(DisplayName = "Reroute"),
    StopAndHold UMETA(DisplayName = "Stop And Hold")
};

UENUM(BlueprintType)
enum class ECityCivilianDirective : uint8
{
    Resume UMETA(DisplayName = "Resume"),
    Cautious UMETA(DisplayName = "Cautious"),
    Shelter UMETA(DisplayName = "Shelter"),
    Flee UMETA(DisplayName = "Flee")
};

UENUM(BlueprintType)
enum class ECityMissionBranch : uint8
{
    Active UMETA(DisplayName = "Active"),
    Commended UMETA(DisplayName = "Commended"),
    Standard UMETA(DisplayName = "Standard"),
    Compromised UMETA(DisplayName = "Compromised"),
    Escalated UMETA(DisplayName = "Escalated")
};

USTRUCT(BlueprintType)
struct FCityIncidentInput
{
    GENERATED_BODY()

    UPROPERTY(EditAnywhere, BlueprintReadWrite, Category = "City Activity")
    bool bActive = false;

    UPROPERTY(EditAnywhere, BlueprintReadWrite, Category = "City Activity", meta = (ClampMin = "0.0"))
    float IncidentAgeSeconds = 0.0f;

    UPROPERTY(EditAnywhere, BlueprintReadWrite, Category = "City Activity")
    bool bThreatsActive = false;

    UPROPERTY(EditAnywhere, BlueprintReadWrite, Category = "City Activity", meta = (ClampMin = "0", ClampMax = "255"))
    uint8 ActiveThreats = 0;

    UPROPERTY(EditAnywhere, BlueprintReadWrite, Category = "City Activity", meta = (ClampMin = "0", ClampMax = "100"))
    uint8 ThreatPressure = 0;

    UPROPERTY(EditAnywhere, BlueprintReadWrite, Category = "City Activity", meta = (ClampMin = "0", ClampMax = "255"))
    uint8 CiviliansAtRisk = 0;

    UPROPERTY(EditAnywhere, BlueprintReadWrite, Category = "City Activity", meta = (ClampMin = "0", ClampMax = "255"))
    uint8 BlockedLanes = 0;

    UPROPERTY(EditAnywhere, BlueprintReadWrite, Category = "City Activity")
    bool bPoliceApproaching = false;

    UPROPERTY(EditAnywhere, BlueprintReadWrite, Category = "City Activity")
    bool bSafeRouteAvailable = true;
};

USTRUCT(BlueprintType)
struct FCityActivityResponse
{
    GENERATED_BODY()

    UPROPERTY(BlueprintReadOnly, Category = "City Activity")
    ECityPolicePhase PolicePhase = ECityPolicePhase::Monitoring;

    UPROPERTY(BlueprintReadOnly, Category = "City Activity")
    ECityTrafficDirective Traffic = ECityTrafficDirective::Resume;

    UPROPERTY(BlueprintReadOnly, Category = "City Activity")
    ECityCivilianDirective Civilians = ECityCivilianDirective::Resume;

    UPROPERTY(BlueprintReadOnly, Category = "City Activity")
    uint8 DispatchedUnits = 0;

    UPROPERTY(BlueprintReadOnly, Category = "City Activity")
    bool bRequestAreaContainment = false;
};

USTRUCT(BlueprintType)
struct FCityMissionResult
{
    GENERATED_BODY()

    UPROPERTY(BlueprintReadOnly, Category = "City Activity|Mission")
    ECityMissionBranch Branch = ECityMissionBranch::Active;

    UPROPERTY(BlueprintReadOnly, Category = "City Activity|Mission", meta = (ClampMin = "0", ClampMax = "100"))
    uint8 Score = 0;

    UPROPERTY(BlueprintReadOnly, Category = "City Activity|Mission")
    bool bFinalized = false;
};

DECLARE_DYNAMIC_MULTICAST_DELEGATE_OneParam(FOnCityPolicePhaseChanged, ECityPolicePhase, NewPhase);
DECLARE_DYNAMIC_MULTICAST_DELEGATE_OneParam(FOnCityPoliceResponseChanged, FCityActivityResponse, NewResponse);
DECLARE_DYNAMIC_MULTICAST_DELEGATE_OneParam(FOnCityTrafficDirectiveChanged, ECityTrafficDirective, NewDirective);
DECLARE_DYNAMIC_MULTICAST_DELEGATE_OneParam(FOnCityCivilianDirectiveChanged, ECityCivilianDirective, NewDirective);
DECLARE_DYNAMIC_MULTICAST_DELEGATE_OneParam(FOnCityMissionFinalized, FCityMissionResult, Result);

struct FCityActivitySubsystemImpl;

/** Blueprint bridge for the portable CityActivityPolicy/runtime state machine. */
UCLASS()
class WEBCITYCHRONICLES_API UCityActivitySubsystem : public UWorldSubsystem
{
    GENERATED_BODY()

public:
    UCityActivitySubsystem();
    virtual ~UCityActivitySubsystem() override;
    virtual void Initialize(FSubsystemCollectionBase& Collection) override;
    virtual void Deinitialize() override;

    /** Call from one city manager on state changes or a fixed update interval, not once per NPC. */
    UFUNCTION(BlueprintCallable, Category = "City Activity")
    FCityActivityResponse UpdateIncident(const FCityIncidentInput& Incident);

    UFUNCTION(BlueprintCallable, Category = "City Activity|Mission")
    void BeginMission();

    /** Stable non-zero IDs make rescue events idempotent. */
    UFUNCTION(BlueprintCallable, Category = "City Activity|Mission")
    bool RecordCivilianRescue(int64 CivilianId);

    /** Stable non-zero IDs make collateral events idempotent. */
    UFUNCTION(BlueprintCallable, Category = "City Activity|Mission")
    bool RecordCollateralEvent(int64 EventId);

    UFUNCTION(BlueprintCallable, Category = "City Activity|Mission")
    bool MarkThreatNeutralized();

    UFUNCTION(BlueprintCallable, Category = "City Activity|Mission")
    bool MarkIncidentIgnored();

    UFUNCTION(BlueprintCallable, Category = "City Activity|Mission")
    FCityMissionResult CompleteMission();

    UPROPERTY(BlueprintAssignable, Category = "City Activity|Events")
    FOnCityPolicePhaseChanged OnPolicePhaseChanged;

    UPROPERTY(BlueprintAssignable, Category = "City Activity|Events")
    FOnCityPoliceResponseChanged OnPoliceResponseChanged;

    UPROPERTY(BlueprintAssignable, Category = "City Activity|Events")
    FOnCityTrafficDirectiveChanged OnTrafficDirectiveChanged;

    UPROPERTY(BlueprintAssignable, Category = "City Activity|Events")
    FOnCityCivilianDirectiveChanged OnCivilianDirectiveChanged;

    UPROPERTY(BlueprintAssignable, Category = "City Activity|Mission|Events")
    FOnCityMissionFinalized OnMissionFinalized;

private:
    TUniquePtr<FCityActivitySubsystemImpl> Runtime;
};
