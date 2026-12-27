#pragma once

#include "CoreMinimal.h"
#include "Subsystems/WorldSubsystem.h"
#include "CityAgentSubsystem.generated.h"

UENUM(BlueprintType)
enum class ECityPoliceMovement : uint8
{
    Patrol UMETA(DisplayName = "Patrol"),
    Respond UMETA(DisplayName = "Respond"),
    Contain UMETA(DisplayName = "Contain"),
    Investigate UMETA(DisplayName = "Investigate"),
    ReturnToPatrol UMETA(DisplayName = "Return To Patrol"),
    Hold UMETA(DisplayName = "Hold")
};

UENUM(BlueprintType)
enum class ECityTrafficAction : uint8
{
    Proceed UMETA(DisplayName = "Proceed"),
    SlowDown UMETA(DisplayName = "Slow Down"),
    YieldToEmergency UMETA(DisplayName = "Yield To Emergency"),
    Reroute UMETA(DisplayName = "Reroute"),
    StopAndHold UMETA(DisplayName = "Stop And Hold")
};

UENUM(BlueprintType)
enum class ECityCivilianAction : uint8
{
    Normal UMETA(DisplayName = "Normal"),
    Cautious UMETA(DisplayName = "Cautious"),
    SeekShelter UMETA(DisplayName = "Seek Shelter"),
    Evacuate UMETA(DisplayName = "Evacuate"),
    ShelterInPlace UMETA(DisplayName = "Shelter In Place")
};

USTRUCT(BlueprintType)
struct FCityAgentRouteCandidate
{
    GENERATED_BODY()

    UPROPERTY(EditAnywhere, BlueprintReadWrite, Category = "City Agents")
    int32 RouteId = 0;

    UPROPERTY(EditAnywhere, BlueprintReadWrite, Category = "City Agents", meta = (ClampMin = "0"))
    int64 TravelTimeMs = 0;

    UPROPERTY(EditAnywhere, BlueprintReadWrite, Category = "City Agents", meta = (ClampMin = "0", ClampMax = "100"))
    uint8 HazardPressure = 0;

    UPROPERTY(EditAnywhere, BlueprintReadWrite, Category = "City Agents", meta = (ClampMin = "0", ClampMax = "255"))
    uint8 RemainingCapacity = 0;

    UPROPERTY(EditAnywhere, BlueprintReadWrite, Category = "City Agents")
    bool bBlocked = false;

    UPROPERTY(EditAnywhere, BlueprintReadWrite, Category = "City Agents")
    bool bSafeForPolice = false;

    UPROPERTY(EditAnywhere, BlueprintReadWrite, Category = "City Agents")
    bool bSafeForCivilians = false;
};

USTRUCT(BlueprintType)
struct FCityAgentIncidentInput
{
    GENERATED_BODY()

    UPROPERTY(EditAnywhere, BlueprintReadWrite, Category = "City Agents")
    bool bIncidentActive = false;

    UPROPERTY(EditAnywhere, BlueprintReadWrite, Category = "City Agents", meta = (ClampMin = "0.0"))
    float IncidentAgeSeconds = 0.0f;

    UPROPERTY(EditAnywhere, BlueprintReadWrite, Category = "City Agents")
    bool bThreatsActive = false;

    UPROPERTY(EditAnywhere, BlueprintReadWrite, Category = "City Agents", meta = (ClampMin = "0", ClampMax = "255"))
    uint8 ActiveThreats = 0;

    UPROPERTY(EditAnywhere, BlueprintReadWrite, Category = "City Agents")
    bool bAssignedToIncident = false;
};

USTRUCT(BlueprintType)
struct FCityTrafficAgentInput
{
    GENERATED_BODY()

    UPROPERTY(EditAnywhere, BlueprintReadWrite, Category = "City Agents")
    bool bIncidentActive = false;

    UPROPERTY(EditAnywhere, BlueprintReadWrite, Category = "City Agents", meta = (ClampMin = "0", ClampMax = "65535"))
    uint16 DistanceToIncidentMeters = 65535;

    UPROPERTY(EditAnywhere, BlueprintReadWrite, Category = "City Agents", meta = (ClampMin = "0", ClampMax = "100"))
    uint8 ThreatPressure = 0;

    UPROPERTY(EditAnywhere, BlueprintReadWrite, Category = "City Agents", meta = (ClampMin = "0", ClampMax = "255"))
    uint8 BlockedLanes = 0;

    UPROPERTY(EditAnywhere, BlueprintReadWrite, Category = "City Agents")
    bool bEmergencyVehicleNearby = false;

    UPROPERTY(EditAnywhere, BlueprintReadWrite, Category = "City Agents")
    bool bSafeDetourAvailable = false;
};

USTRUCT(BlueprintType)
struct FCityCivilianAgentInput
{
    GENERATED_BODY()

    UPROPERTY(EditAnywhere, BlueprintReadWrite, Category = "City Agents")
    bool bAtRisk = false;

    UPROPERTY(EditAnywhere, BlueprintReadWrite, Category = "City Agents")
    bool bEvacuationRequired = false;

    UPROPERTY(EditAnywhere, BlueprintReadWrite, Category = "City Agents", meta = (ClampMin = "0", ClampMax = "100"))
    uint8 ThreatPressure = 0;
};

USTRUCT(BlueprintType)
struct FCityPoliceAgentDecision
{
    GENERATED_BODY()

    UPROPERTY(BlueprintReadOnly, Category = "City Agents")
    ECityPoliceMovement Movement = ECityPoliceMovement::Patrol;

    UPROPERTY(BlueprintReadOnly, Category = "City Agents")
    bool bRouteFound = false;

    UPROPERTY(BlueprintReadOnly, Category = "City Agents")
    int32 RouteId = 0;

    UPROPERTY(BlueprintReadOnly, Category = "City Agents")
    bool bUseSiren = false;

    UPROPERTY(BlueprintReadOnly, Category = "City Agents", meta = (ClampMin = "0", ClampMax = "2000"))
    uint16 SpeedPermille = 1000;
};

USTRUCT(BlueprintType)
struct FCityTrafficAgentDecision
{
    GENERATED_BODY()

    UPROPERTY(BlueprintReadOnly, Category = "City Agents")
    ECityTrafficAction Action = ECityTrafficAction::Proceed;

    UPROPERTY(BlueprintReadOnly, Category = "City Agents", meta = (ClampMin = "0", ClampMax = "1000"))
    uint16 SpeedPermille = 1000;
};

USTRUCT(BlueprintType)
struct FCityCivilianAgentDecision
{
    GENERATED_BODY()

    UPROPERTY(BlueprintReadOnly, Category = "City Agents")
    ECityCivilianAction Action = ECityCivilianAction::Normal;

    UPROPERTY(BlueprintReadOnly, Category = "City Agents")
    bool bRouteFound = false;

    UPROPERTY(BlueprintReadOnly, Category = "City Agents")
    int32 RouteId = 0;
};

struct FCityAgentSubsystemImpl;

/** Stateless Blueprint bridge for safe city-agent route and movement decisions. */
UCLASS()
class WEBCITYCHRONICLES_API UCityAgentSubsystem : public UWorldSubsystem
{
    GENERATED_BODY()

public:
    UCityAgentSubsystem();
    virtual ~UCityAgentSubsystem() override;
    virtual void Initialize(FSubsystemCollectionBase& Collection) override;
    virtual void Deinitialize() override;

    UFUNCTION(BlueprintCallable, Category = "City Agents|Police")
    FCityPoliceAgentDecision EvaluatePoliceAgent(
        const FCityAgentIncidentInput& Incident,
        const TArray<FCityAgentRouteCandidate>& Routes) const;

    UFUNCTION(BlueprintCallable, Category = "City Agents|Traffic")
    FCityTrafficAgentDecision EvaluateTrafficAgent(const FCityTrafficAgentInput& Traffic) const;

    UFUNCTION(BlueprintCallable, Category = "City Agents|Civilians")
    FCityCivilianAgentDecision EvaluateCivilianAgent(
        const FCityCivilianAgentInput& Civilian,
        const TArray<FCityAgentRouteCandidate>& Routes) const;

private:
    TUniquePtr<FCityAgentSubsystemImpl> Runtime;
};
