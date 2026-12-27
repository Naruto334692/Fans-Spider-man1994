#include "webcity/CityAgentPolicy.h"

#include <cstdlib>
#include <iostream>
#include <limits>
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
    CityAgentPolicy policy;
    check(policy.is_valid(), "default config is valid");

    const std::vector<RouteCandidate> routes{
        {1, 3000, 80, 10, false, true, true},
        {2, 7000, 40, 8, false, true, true},
        {3, 1000, 0, 0, false, false, true},
        {4, 500, 0, 10, true, true, true},
        {5, 1000, 10, 10, false, false, false},
        {6, 2000, 10, 10, false, false, false},
        {7, 2500, 15, 5, false, true, true},
        {8, 2500, 15, 5, false, true, true}
    };

    PoliceAgentInput police;
    police.incident_active = true;
    police.threats_active = true;
    police.active_threats = 2;
    police.incident_age_ms = 2000;
    auto police_decision = policy.evaluate_police(police, routes);
    check(police_decision.movement == PoliceMovement::Respond, "police dispatch to active threat");
    check(police_decision.route_found && police_decision.route_id == 7,
          "police choose lowest-risk safe route with deterministic tie break");
    check(police_decision.use_siren && police_decision.speed_permille == 1500,
          "responding police enable siren and emergency speed profile");

    police.incident_age_ms = 7000;
    police_decision = policy.evaluate_police(police, routes);
    check(police_decision.movement == PoliceMovement::Contain, "long incident switches to containment");
    check(police_decision.route_found && police_decision.route_id == 7,
          "containment route remains safe and deterministic");
    police.threats_active = false;
    police.active_threats = 0;
    police_decision = policy.evaluate_police(police, routes);
    check(police_decision.movement == PoliceMovement::Investigate,
          "neutralized incident switches police to investigation");
    police.incident_active = false;
    police.assigned_to_incident = true;
    police_decision = policy.evaluate_police(police, routes);
    check(police_decision.movement == PoliceMovement::ReturnToPatrol,
          "cleared incident sends assigned police back to patrol");
    police.assigned_to_incident = false;
    police_decision = policy.evaluate_police(police, routes);
    check(police_decision.movement == PoliceMovement::Patrol,
          "unassigned police continue normal patrol");

    const std::vector<RouteCandidate> no_police_route{
        {9, 100, 0, 0, false, false, true},
        {10, 100, 0, 0, true, true, true}
    };
    police.incident_active = true;
    police.threats_active = true;
    police.active_threats = 1;
    police_decision = policy.evaluate_police(police, no_police_route);
    check(police_decision.movement == PoliceMovement::Hold && !police_decision.route_found &&
          police_decision.speed_permille == 0 && !police_decision.use_siren,
          "no safe police route fails closed instead of choosing a blocked route");

    TrafficAgentInput traffic;
    auto traffic_decision = policy.evaluate_traffic(traffic);
    check(traffic_decision.action == TrafficAction::Proceed && traffic_decision.speed_permille == 1000,
          "traffic proceeds on an unaffected road");
    traffic.incident_active = true;
    traffic.distance_to_incident_m = 100;
    traffic.threat_pressure = 50;
    traffic_decision = policy.evaluate_traffic(traffic);
    check(traffic_decision.action == TrafficAction::SlowDown && traffic_decision.speed_permille == 700,
          "traffic slows near a medium-pressure incident");
    traffic.emergency_vehicle_nearby = true;
    traffic_decision = policy.evaluate_traffic(traffic);
    check(traffic_decision.action == TrafficAction::YieldToEmergency &&
          traffic_decision.speed_permille == 350,
          "traffic yields with configured minimum speed");
    traffic.blocked_lanes = 2;
    traffic.safe_detour_available = true;
    traffic_decision = policy.evaluate_traffic(traffic);
    check(traffic_decision.action == TrafficAction::Reroute,
          "blocked road with detour is rerouted before yield handling");
    traffic.safe_detour_available = false;
    traffic_decision = policy.evaluate_traffic(traffic);
    check(traffic_decision.action == TrafficAction::StopAndHold && traffic_decision.speed_permille == 0,
          "blocked road without safe detour stops traffic");

    CivilianAgentInput civilian;
    auto civilian_decision = policy.evaluate_civilian(civilian, routes);
    check(civilian_decision.action == CivilianAction::Normal,
          "safe civilians continue normal activity");
    civilian.at_risk = true;
    civilian.threat_pressure = 45;
    civilian_decision = policy.evaluate_civilian(civilian, routes);
    check(civilian_decision.action == CivilianAction::SeekShelter &&
          civilian_decision.route_found && civilian_decision.route_id == 7,
          "at-risk civilian selects safe shelter route with capacity");
    civilian.evacuation_required = true;
    civilian.threat_pressure = 90;
    civilian_decision = policy.evaluate_civilian(civilian, routes);
    check(civilian_decision.action == CivilianAction::Evacuate &&
          civilian_decision.route_found && civilian_decision.route_id == 7,
          "critical threat triggers safe evacuation");
    civilian_decision = policy.evaluate_civilian(civilian, no_police_route);
    check(civilian_decision.action == CivilianAction::ShelterInPlace &&
          !civilian_decision.route_found,
          "civilian shelters in place rather than taking unsafe or blocked route");
    civilian.at_risk = false;
    civilian.evacuation_required = false;
    civilian.threat_pressure = 30;
    civilian_decision = policy.evaluate_civilian(civilian, routes);
    check(civilian_decision.action == CivilianAction::Cautious &&
          !civilian_decision.route_found,
          "low-level pressure selects cautious behavior without unnecessary routing");

    const std::vector<RouteCandidate> huge_cost{
        {100, std::numeric_limits<std::uint32_t>::max(), 100, 1, false, true, true},
        {101, 1, 0, 1, false, true, true}
    };
    police_decision = policy.evaluate_police(police, huge_cost);
    check(police_decision.route_found && police_decision.route_id == 101,
          "route scoring handles large travel-time values without overflow");

    CityAgentConfig invalid;
    invalid.traffic_min_speed_permille = 1200;
    CityAgentPolicy invalid_policy(invalid);
    check(!invalid_policy.is_valid(), "invalid agent config is detected");
    traffic = TrafficAgentInput{};
    traffic_decision = invalid_policy.evaluate_traffic(traffic);
    check(traffic_decision.action == TrafficAction::StopAndHold &&
          traffic_decision.speed_permille == 0,
          "invalid config fails closed for traffic");

    std::cout << "CityAgentPolicyTests: all checks passed\n";
    return EXIT_SUCCESS;
}
