#include "CityAgentSubsystem.h"
#include "webcity/CityAgentPolicy.h"

#include "Math/UnrealMathUtility.h"

#include <vector>

namespace
{
    std::vector<webcity::RouteCandidate> ToCoreRoutes(
        const TArray<FCityAgentRouteCandidate>& Routes)
    {
        std::vector<webcity::RouteCandidate> Result;
        Result.reserve(static_cast<std::size_t>(Routes.Num()));
        for (const FCityAgentRouteCandidate& Route : Routes)
        {
            if (Route.RouteId <= 0 || Route.TravelTimeMs < 0)
            {
                continue;
            }
            webcity::RouteCandidate Candidate;
            Candidate.route_id = static_cast<uint32>(Route.RouteId);
            Candidate.travel_time_ms = static_cast<uint32>(FMath::Min<int64>(Route.TravelTimeMs, MAX_uint32));
            Candidate.hazard_pressure = Route.HazardPressure;
            Candidate.remaining_capacity = Route.RemainingCapacity;
            Candidate.blocked = Route.bBlocked;
            Candidate.safe_for_police = Route.bSafeForPolice;
            Candidate.safe_for_civilians = Route.bSafeForCivilians;
            Result.push_back(Candidate);
        }
        return Result;
    }

    ECityPoliceMovement ToBlueprint(webcity::PoliceMovement Value)
    {
        switch (Value)
        {
            case webcity::PoliceMovement::Respond: return ECityPoliceMovement::Respond;
            case webcity::PoliceMovement::Contain: return ECityPoliceMovement::Contain;
            case webcity::PoliceMovement::Investigate: return ECityPoliceMovement::Investigate;
            case webcity::PoliceMovement::ReturnToPatrol: return ECityPoliceMovement::ReturnToPatrol;
            case webcity::PoliceMovement::Hold: return ECityPoliceMovement::Hold;
            default: return ECityPoliceMovement::Patrol;
        }
    }

    ECityTrafficAction ToBlueprint(webcity::TrafficAction Value)
    {
        switch (Value)
        {
            case webcity::TrafficAction::SlowDown: return ECityTrafficAction::SlowDown;
            case webcity::TrafficAction::YieldToEmergency: return ECityTrafficAction::YieldToEmergency;
            case webcity::TrafficAction::Reroute: return ECityTrafficAction::Reroute;
            case webcity::TrafficAction::StopAndHold: return ECityTrafficAction::StopAndHold;
            default: return ECityTrafficAction::Proceed;
        }
    }

    ECityCivilianAction ToBlueprint(webcity::CivilianAction Value)
    {
        switch (Value)
        {
            case webcity::CivilianAction::Cautious: return ECityCivilianAction::Cautious;
            case webcity::CivilianAction::SeekShelter: return ECityCivilianAction::SeekShelter;
            case webcity::CivilianAction::Evacuate: return ECityCivilianAction::Evacuate;
            case webcity::CivilianAction::ShelterInPlace: return ECityCivilianAction::ShelterInPlace;
            default: return ECityCivilianAction::Normal;
        }
    }
}

struct FCityAgentSubsystemImpl
{
    webcity::CityAgentPolicy Policy;
};

UCityAgentSubsystem::UCityAgentSubsystem() = default;
UCityAgentSubsystem::~UCityAgentSubsystem() = default;

void UCityAgentSubsystem::Initialize(FSubsystemCollectionBase& Collection)
{
    Super::Initialize(Collection);
    Runtime = MakeUnique<FCityAgentSubsystemImpl>();
}

void UCityAgentSubsystem::Deinitialize()
{
    Runtime.Reset();
    Super::Deinitialize();
}

FCityPoliceAgentDecision UCityAgentSubsystem::EvaluatePoliceAgent(
    const FCityAgentIncidentInput& Incident,
    const TArray<FCityAgentRouteCandidate>& Routes) const
{
    FCityPoliceAgentDecision Result;
    if (!Runtime)
    {
        Result.Movement = ECityPoliceMovement::Hold;
        Result.SpeedPermille = 0;
        return Result;
    }

    webcity::PoliceAgentInput Input;
    Input.incident_active = Incident.bIncidentActive;
    const double AgeSeconds = FMath::IsFinite(Incident.IncidentAgeSeconds)
        ? FMath::Max(0.0, static_cast<double>(Incident.IncidentAgeSeconds)) : 0.0;
    Input.incident_age_ms = static_cast<uint64>(FMath::Min(AgeSeconds * 1000.0, 86400000.0));
    Input.threats_active = Incident.bThreatsActive;
    Input.active_threats = Incident.ActiveThreats;
    Input.assigned_to_incident = Incident.bAssignedToIncident;

    const webcity::PoliceAgentDecision Decision =
        Runtime->Policy.evaluate_police(Input, ToCoreRoutes(Routes));
    Result.Movement = ToBlueprint(Decision.movement);
    Result.bRouteFound = Decision.route_found;
    Result.RouteId = Decision.route_found ? static_cast<int32>(Decision.route_id) : 0;
    Result.bUseSiren = Decision.use_siren;
    Result.SpeedPermille = Decision.speed_permille;
    return Result;
}

FCityTrafficAgentDecision UCityAgentSubsystem::EvaluateTrafficAgent(
    const FCityTrafficAgentInput& Traffic) const
{
    FCityTrafficAgentDecision Result;
    if (!Runtime)
    {
        Result.Action = ECityTrafficAction::StopAndHold;
        Result.SpeedPermille = 0;
        return Result;
    }

    webcity::TrafficAgentInput Input;
    Input.incident_active = Traffic.bIncidentActive;
    Input.distance_to_incident_m = Traffic.DistanceToIncidentMeters;
    Input.threat_pressure = Traffic.ThreatPressure;
    Input.blocked_lanes = Traffic.BlockedLanes;
    Input.emergency_vehicle_nearby = Traffic.bEmergencyVehicleNearby;
    Input.safe_detour_available = Traffic.bSafeDetourAvailable;

    const webcity::TrafficAgentDecision Decision = Runtime->Policy.evaluate_traffic(Input);
    Result.Action = ToBlueprint(Decision.action);
    Result.SpeedPermille = Decision.speed_permille;
    return Result;
}

FCityCivilianAgentDecision UCityAgentSubsystem::EvaluateCivilianAgent(
    const FCityCivilianAgentInput& Civilian,
    const TArray<FCityAgentRouteCandidate>& Routes) const
{
    FCityCivilianAgentDecision Result;
    if (!Runtime)
    {
        Result.Action = ECityCivilianAction::ShelterInPlace;
        return Result;
    }

    webcity::CivilianAgentInput Input;
    Input.at_risk = Civilian.bAtRisk;
    Input.evacuation_required = Civilian.bEvacuationRequired;
    Input.threat_pressure = Civilian.ThreatPressure;

    const webcity::CivilianAgentDecision Decision =
        Runtime->Policy.evaluate_civilian(Input, ToCoreRoutes(Routes));
    Result.Action = ToBlueprint(Decision.action);
    Result.bRouteFound = Decision.route_found;
    Result.RouteId = Decision.route_found ? static_cast<int32>(Decision.route_id) : 0;
    return Result;
}
