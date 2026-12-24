#include "webcity/CityActivityPolicy.h"

#include <algorithm>
#include <stdexcept>

namespace webcity {
namespace {
std::uint8_t clamp_pressure(std::uint8_t value) {
    return std::min<std::uint8_t>(value, 100);
}
}

CityActivityPolicy::CityActivityPolicy(CityActivityConfig config) : config_(config) {
    if (config_.police_dispatch_after_ms == 0 ||
        config_.police_containment_after_ms <= config_.police_dispatch_after_ms ||
        config_.civilian_cautious_pressure > config_.civilian_shelter_pressure ||
        config_.civilian_shelter_pressure > config_.civilian_flee_pressure ||
        config_.civilian_flee_pressure > 100 || config_.max_rescues_for_score == 0) {
        throw std::invalid_argument("invalid city activity policy configuration");
    }
}

CityActivityResponse CityActivityPolicy::evaluate(const IncidentSnapshot& incident) const {
    CityActivityResponse response;
    if (!incident.active) {
        return response;
    }

    const bool threats_remain = incident.threats_active || incident.active_threats > 0;
    if (!threats_remain) {
        response.police_phase = PolicePhase::Investigating;
        response.dispatched_units = incident.age_ms >= config_.police_dispatch_after_ms ? 1 : 0;
    } else if (incident.age_ms >= config_.police_containment_after_ms) {
        response.police_phase = PolicePhase::Containment;
        response.dispatched_units = 2;
        response.request_area_containment =
            incident.active_threats >= 2 || clamp_pressure(incident.threat_pressure) >= 75;
    } else if (incident.age_ms >= config_.police_dispatch_after_ms) {
        response.police_phase = PolicePhase::EnRoute;
        response.dispatched_units = 1;
    }

    const bool emergency_vehicle_nearby = incident.police_approaching ||
        response.police_phase == PolicePhase::EnRoute ||
        response.police_phase == PolicePhase::Containment;
    if (incident.blocked_lanes >= 2) {
        response.traffic = incident.safe_route_available
            ? TrafficDirective::Reroute : TrafficDirective::StopAndHold;
    } else if (emergency_vehicle_nearby) {
        response.traffic = TrafficDirective::YieldToEmergency;
    } else if (threats_remain || clamp_pressure(incident.threat_pressure) >=
                                      config_.civilian_cautious_pressure) {
        response.traffic = TrafficDirective::SlowDown;
    }

    const auto pressure = clamp_pressure(incident.threat_pressure);
    if (!threats_remain && pressure < config_.civilian_cautious_pressure) {
        response.civilians = CivilianDirective::Resume;
    } else if (pressure >= config_.civilian_flee_pressure) {
        response.civilians = CivilianDirective::Flee;
    } else if (pressure >= config_.civilian_shelter_pressure ||
               incident.civilians_at_risk > 0) {
        response.civilians = incident.safe_route_available
            ? CivilianDirective::Shelter : CivilianDirective::Cautious;
    } else {
        response.civilians = CivilianDirective::Cautious;
    }

    return response;
}

std::uint8_t CityActivityPolicy::mission_score(const MissionLedger& ledger) const {
    if (!ledger.completed) {
        return 0;
    }

    int score = 50;
    if (ledger.threat_neutralized) {
        score += 25;
    }
    const auto rescues = std::min(ledger.civilians_rescued, config_.max_rescues_for_score);
    score += static_cast<int>(rescues) * 15;
    score -= static_cast<int>(ledger.collateral_events) * 20;
    if (ledger.incident_ignored) {
        score -= 35;
    }
    return static_cast<std::uint8_t>(std::clamp(score, 0, 100));
}

MissionBranch CityActivityPolicy::evaluate_mission(const MissionLedger& ledger) const {
    if (!ledger.completed) {
        return MissionBranch::Active;
    }
    const auto score = mission_score(ledger);
    if (score >= 80) {
        return MissionBranch::Commended;
    }
    if (score >= 60) {
        return MissionBranch::Standard;
    }
    if (score >= 35) {
        return MissionBranch::Compromised;
    }
    return MissionBranch::Escalated;
}

}  // namespace webcity
