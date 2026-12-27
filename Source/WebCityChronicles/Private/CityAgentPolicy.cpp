#include "webcity/CityAgentPolicy.h"

#include <algorithm>
#include <limits>

namespace webcity {

CityAgentPolicy::CityAgentPolicy(CityAgentConfig config) : config_(config) {
    configuration_valid_ = config_.police_containment_after_ms > 0 &&
        config_.traffic_slow_distance_m > 0 &&
        config_.civilian_cautious_pressure <= config_.civilian_shelter_pressure &&
        config_.civilian_shelter_pressure <= config_.civilian_flee_pressure &&
        config_.civilian_flee_pressure <= 100 &&
        config_.traffic_min_speed_permille > 0 &&
        config_.traffic_min_speed_permille <= 1000;
}

bool CityAgentPolicy::select_police_route(
    const std::vector<RouteCandidate>& routes, std::uint32_t& route_id) const {
    bool found = false;
    std::uint64_t best_cost = std::numeric_limits<std::uint64_t>::max();
    std::uint32_t best_id = 0;
    for (const RouteCandidate& route : routes) {
        if (route.route_id == 0 || route.blocked || !route.safe_for_police) {
            continue;
        }
        const std::uint64_t cost = static_cast<std::uint64_t>(route.travel_time_ms) +
            static_cast<std::uint64_t>(std::min<std::uint8_t>(route.hazard_pressure, 100)) * 500U;
        if (!found || cost < best_cost || (cost == best_cost && route.route_id < best_id)) {
            found = true;
            best_cost = cost;
            best_id = route.route_id;
        }
    }
    if (found) {
        route_id = best_id;
    }
    return found;
}

bool CityAgentPolicy::select_civilian_route(
    const std::vector<RouteCandidate>& routes, std::uint32_t& route_id) const {
    bool found = false;
    std::uint64_t best_cost = std::numeric_limits<std::uint64_t>::max();
    std::uint32_t best_id = 0;
    for (const RouteCandidate& route : routes) {
        if (route.route_id == 0 || route.blocked || !route.safe_for_civilians ||
            route.remaining_capacity == 0) {
            continue;
        }
        const std::uint64_t cost = static_cast<std::uint64_t>(route.travel_time_ms) +
            static_cast<std::uint64_t>(std::min<std::uint8_t>(route.hazard_pressure, 100)) * 2500U;
        if (!found || cost < best_cost || (cost == best_cost && route.route_id < best_id)) {
            found = true;
            best_cost = cost;
            best_id = route.route_id;
        }
    }
    if (found) {
        route_id = best_id;
    }
    return found;
}

PoliceAgentDecision CityAgentPolicy::evaluate_police(
    const PoliceAgentInput& input,
    const std::vector<RouteCandidate>& routes) const {
    PoliceAgentDecision decision;
    if (!configuration_valid_) {
        decision.movement = PoliceMovement::Hold;
        decision.speed_permille = 0;
        return decision;
    }

    const bool threats_remain = input.threats_active || input.active_threats > 0;
    if (input.incident_active && threats_remain) {
        if (input.incident_age_ms >= config_.police_containment_after_ms) {
            decision.movement = PoliceMovement::Contain;
            decision.speed_permille = 700;
            decision.use_siren = true;
        } else {
            decision.movement = PoliceMovement::Respond;
            decision.speed_permille = 1500;
            decision.use_siren = true;
        }
    } else if (input.incident_active) {
        decision.movement = PoliceMovement::Investigate;
        decision.speed_permille = 800;
    } else if (input.assigned_to_incident) {
        decision.movement = PoliceMovement::ReturnToPatrol;
        decision.speed_permille = 1100;
    } else {
        decision.movement = PoliceMovement::Patrol;
        decision.speed_permille = 1000;
        return decision;
    }

    decision.route_found = select_police_route(routes, decision.route_id);
    if (!decision.route_found) {
        decision.movement = PoliceMovement::Hold;
        decision.speed_permille = 0;
        decision.use_siren = false;
    }
    return decision;
}

TrafficAgentDecision CityAgentPolicy::evaluate_traffic(const TrafficAgentInput& input) const {
    TrafficAgentDecision decision;
    if (!configuration_valid_) {
        decision.action = TrafficAction::StopAndHold;
        decision.speed_permille = 0;
        return decision;
    }

    if (input.blocked_lanes >= 2) {
        if (input.safe_detour_available) {
            decision.action = TrafficAction::Reroute;
            decision.speed_permille = 1000;
        } else {
            decision.action = TrafficAction::StopAndHold;
            decision.speed_permille = 0;
        }
        return decision;
    }

    if (input.emergency_vehicle_nearby) {
        decision.action = TrafficAction::YieldToEmergency;
        decision.speed_permille = config_.traffic_min_speed_permille;
        return decision;
    }

    if (!input.incident_active || input.distance_to_incident_m > config_.traffic_slow_distance_m) {
        return decision;
    }

    const std::uint16_t pressure = std::min<std::uint16_t>(input.threat_pressure, 100);
    const std::uint16_t calculated_speed = static_cast<std::uint16_t>(1000U - pressure * 6U);
    decision.action = TrafficAction::SlowDown;
    decision.speed_permille = std::max(config_.traffic_min_speed_permille, calculated_speed);
    return decision;
}

CivilianAgentDecision CityAgentPolicy::evaluate_civilian(
    const CivilianAgentInput& input,
    const std::vector<RouteCandidate>& routes) const {
    CivilianAgentDecision decision;
    if (!configuration_valid_) {
        decision.action = CivilianAction::ShelterInPlace;
        return decision;
    }

    const std::uint8_t pressure = std::min<std::uint8_t>(input.threat_pressure, 100);
    if (!input.at_risk && !input.evacuation_required &&
        pressure < config_.civilian_cautious_pressure) {
        decision.action = CivilianAction::Normal;
        return decision;
    }

    const bool must_evacuate = input.evacuation_required ||
        pressure >= config_.civilian_flee_pressure;
    const bool should_shelter = input.at_risk ||
        pressure >= config_.civilian_shelter_pressure;

    if (must_evacuate) {
        decision.action = CivilianAction::Evacuate;
    } else if (should_shelter) {
        decision.action = CivilianAction::SeekShelter;
    } else {
        decision.action = CivilianAction::Cautious;
        return decision;
    }

    decision.route_found = select_civilian_route(routes, decision.route_id);
    if (!decision.route_found) {
        decision.action = CivilianAction::ShelterInPlace;
    }
    return decision;
}

}  // namespace webcity
