#include "CityActivitySubsystem.h"
#include "webcity/CityActivityRuntime.h"

#include "Math/UnrealMathUtility.h"

#include <cmath>

namespace
{
    ECityPolicePhase ToBlueprint(webcity::PolicePhase Value)
    {
        switch (Value)
        {
            case webcity::PolicePhase::EnRoute: return ECityPolicePhase::EnRoute;
            case webcity::PolicePhase::Containment: return ECityPolicePhase::Containment;
            case webcity::PolicePhase::Investigating: return ECityPolicePhase::Investigating;
            default: return ECityPolicePhase::Monitoring;
        }
    }

    ECityTrafficDirective ToBlueprint(webcity::TrafficDirective Value)
    {
        switch (Value)
        {
            case webcity::TrafficDirective::SlowDown: return ECityTrafficDirective::SlowDown;
            case webcity::TrafficDirective::YieldToEmergency: return ECityTrafficDirective::YieldToEmergency;
            case webcity::TrafficDirective::Reroute: return ECityTrafficDirective::Reroute;
            case webcity::TrafficDirective::StopAndHold: return ECityTrafficDirective::StopAndHold;
            default: return ECityTrafficDirective::Resume;
        }
    }

    ECityCivilianDirective ToBlueprint(webcity::CivilianDirective Value)
    {
        switch (Value)
        {
            case webcity::CivilianDirective::Cautious: return ECityCivilianDirective::Cautious;
            case webcity::CivilianDirective::Shelter: return ECityCivilianDirective::Shelter;
            case webcity::CivilianDirective::Flee: return ECityCivilianDirective::Flee;
            default: return ECityCivilianDirective::Resume;
        }
    }

    ECityMissionBranch ToBlueprint(webcity::MissionBranch Value)
    {
        switch (Value)
        {
            case webcity::MissionBranch::Commended: return ECityMissionBranch::Commended;
            case webcity::MissionBranch::Standard: return ECityMissionBranch::Standard;
            case webcity::MissionBranch::Compromised: return ECityMissionBranch::Compromised;
            case webcity::MissionBranch::Escalated: return ECityMissionBranch::Escalated;
            default: return ECityMissionBranch::Active;
        }
    }

    FCityActivityResponse ToBlueprint(const webcity::CityActivityResponse& Value)
    {
        FCityActivityResponse Result;
        Result.PolicePhase = ToBlueprint(Value.police_phase);
        Result.Traffic = ToBlueprint(Value.traffic);
        Result.Civilians = ToBlueprint(Value.civilians);
        Result.DispatchedUnits = Value.dispatched_units;
        Result.bRequestAreaContainment = Value.request_area_containment;
        return Result;
    }

    FCityMissionResult ToBlueprint(const webcity::MissionResult& Value)
    {
        FCityMissionResult Result;
        Result.Branch = ToBlueprint(Value.branch);
        Result.Score = Value.score;
        Result.bFinalized = Value.finalized;
        return Result;
    }
}

struct FCityActivitySubsystemImpl
{
    webcity::CityActivityRuntime Runtime;
};

UCityActivitySubsystem::UCityActivitySubsystem() = default;
UCityActivitySubsystem::~UCityActivitySubsystem() = default;

void UCityActivitySubsystem::Initialize(FSubsystemCollectionBase& Collection)
{
    Super::Initialize(Collection);
    Runtime = MakeUnique<FCityActivitySubsystemImpl>();
}

void UCityActivitySubsystem::Deinitialize()
{
    Runtime.Reset();
    Super::Deinitialize();
}

FCityActivityResponse UCityActivitySubsystem::UpdateIncident(const FCityIncidentInput& Incident)
{
    if (!Runtime)
    {
        return FCityActivityResponse{};
    }

    webcity::IncidentSnapshot Snapshot;
    Snapshot.active = Incident.bActive;
    const double AgeSeconds = FMath::IsFinite(Incident.IncidentAgeSeconds)
        ? FMath::Max(0.0, static_cast<double>(Incident.IncidentAgeSeconds)) : 0.0;
    Snapshot.age_ms = static_cast<uint64>(FMath::Min(AgeSeconds * 1000.0, 86400000.0));
    Snapshot.threats_active = Incident.bThreatsActive;
    Snapshot.active_threats = Incident.ActiveThreats;
    Snapshot.threat_pressure = Incident.ThreatPressure;
    Snapshot.civilians_at_risk = Incident.CiviliansAtRisk;
    Snapshot.blocked_lanes = Incident.BlockedLanes;
    Snapshot.police_approaching = Incident.bPoliceApproaching;
    Snapshot.safe_route_available = Incident.bSafeRouteAvailable;

    const webcity::CityActivityChanges Changes = Runtime->Runtime.update_incident(Snapshot);
    if (Changes.police_phase_changed)
    {
        OnPolicePhaseChanged.Broadcast(ToBlueprint(Changes.response.police_phase));
    }
    if (Changes.police_response_changed)
    {
        OnPoliceResponseChanged.Broadcast(ToBlueprint(Changes.response));
    }
    if (Changes.traffic_changed)
    {
        OnTrafficDirectiveChanged.Broadcast(ToBlueprint(Changes.response.traffic));
    }
    if (Changes.civilians_changed)
    {
        OnCivilianDirectiveChanged.Broadcast(ToBlueprint(Changes.response.civilians));
    }
    return ToBlueprint(Changes.response);
}

void UCityActivitySubsystem::BeginMission()
{
    if (Runtime)
    {
        Runtime->Runtime.begin_mission();
    }
}

bool UCityActivitySubsystem::RecordCivilianRescue(int64 CivilianId)
{
    return Runtime && CivilianId > 0 &&
        Runtime->Runtime.record_civilian_rescue(static_cast<uint64>(CivilianId));
}

bool UCityActivitySubsystem::RecordCollateralEvent(int64 EventId)
{
    return Runtime && EventId > 0 &&
        Runtime->Runtime.record_collateral_event(static_cast<uint64>(EventId));
}

bool UCityActivitySubsystem::MarkThreatNeutralized()
{
    return Runtime && Runtime->Runtime.mark_threat_neutralized();
}

bool UCityActivitySubsystem::MarkIncidentIgnored()
{
    return Runtime && Runtime->Runtime.mark_incident_ignored();
}

FCityMissionResult UCityActivitySubsystem::CompleteMission()
{
    if (!Runtime)
    {
        return FCityMissionResult{};
    }
    const bool bWasFinalized = Runtime->Runtime.mission_finalized();
    const FCityMissionResult Result = ToBlueprint(Runtime->Runtime.complete_mission());
    if (!bWasFinalized)
    {
        OnMissionFinalized.Broadcast(Result);
    }
    return Result;
}
