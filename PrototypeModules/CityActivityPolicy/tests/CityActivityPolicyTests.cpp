#include "webcity/CityActivityPolicy.h"

#include <cstdlib>
#include <iostream>
#include <stdexcept>

using namespace webcity;

namespace {
void check(bool condition, const char* message) {
    if (!condition) {
        throw std::runtime_error(message);
    }
}
}

int main() {
    try {
        CityActivityPolicy policy;
        IncidentSnapshot incident;
        auto response = policy.evaluate(incident);
        check(response.police_phase == PolicePhase::Monitoring, "inactive incident keeps patrol monitoring");
        check(response.traffic == TrafficDirective::Resume, "clear road resumes traffic");
        check(response.civilians == CivilianDirective::Resume, "safe civilians resume activity");

        incident.active = true;
        incident.threats_active = true;
        incident.active_threats = 2;
        incident.threat_pressure = 82;
        incident.civilians_at_risk = 1;
        incident.age_ms = 1000;
        response = policy.evaluate(incident);
        check(response.police_phase == PolicePhase::Monitoring, "dispatch delay is respected");
        check(response.dispatched_units == 0, "no unit before dispatch threshold");
        check(response.civilians == CivilianDirective::Flee, "high threat pressure sends civilians fleeing");
        check(response.traffic == TrafficDirective::SlowDown, "traffic slows before police arrive");

        incident.age_ms = 2000;
        response = policy.evaluate(incident);
        check(response.police_phase == PolicePhase::EnRoute, "police enter en-route phase");
        check(response.dispatched_units == 1, "one initial unit dispatched");
        check(response.traffic == TrafficDirective::YieldToEmergency, "traffic yields to approaching police");

        incident.age_ms = 7000;
        response = policy.evaluate(incident);
        check(response.police_phase == PolicePhase::Containment, "police establish containment");
        check(response.dispatched_units == 2, "containment dispatches support unit");
        check(response.request_area_containment, "multiple threats request area containment");

        incident.blocked_lanes = 2;
        incident.safe_route_available = true;
        response = policy.evaluate(incident);
        check(response.traffic == TrafficDirective::Reroute, "blocked lanes with safe alternative reroute traffic");
        incident.safe_route_available = false;
        response = policy.evaluate(incident);
        check(response.traffic == TrafficDirective::StopAndHold, "blocked lanes without safe route stop traffic");

        incident.blocked_lanes = 0;
        incident.safe_route_available = true;
        incident.threats_active = false;
        incident.active_threats = 0;
        incident.threat_pressure = 55;
        response = policy.evaluate(incident);
        check(response.police_phase == PolicePhase::Investigating, "neutralized incident enters investigation");
        check(response.civilians == CivilianDirective::Shelter, "at-risk civilians shelter during investigation");
        incident.civilians_at_risk = 0;
        incident.threat_pressure = 10;
        response = policy.evaluate(incident);
        check(response.civilians == CivilianDirective::Resume, "safe zone returns civilians to normal activity");

        incident.threats_active = true;
        incident.active_threats = 1;
        incident.threat_pressure = 55;
        response = policy.evaluate(incident);
        check(response.civilians == CivilianDirective::Shelter, "medium threat pressure selects shelter behavior");
        incident.safe_route_available = false;
        response = policy.evaluate(incident);
        check(response.civilians == CivilianDirective::Cautious, "no safe route avoids unsafe evacuation");

        MissionLedger ledger;
        check(policy.evaluate_mission(ledger) == MissionBranch::Active, "unfinished mission remains active");
        check(policy.mission_score(ledger) == 0, "unfinished mission has no final score");
        ledger.completed = true;
        ledger.threat_neutralized = true;
        ledger.civilians_rescued = 3;
        check(policy.mission_score(ledger) == 100, "rescue score is capped at 100");
        check(policy.evaluate_mission(ledger) == MissionBranch::Commended, "clean rescue result is commended");

        ledger.collateral_events = 2;
        check(policy.mission_score(ledger) == 65, "collateral lowers capped mission score");
        check(policy.evaluate_mission(ledger) == MissionBranch::Standard, "moderate collateral changes mission branch");
        ledger.collateral_events = 3;
        check(policy.evaluate_mission(ledger) == MissionBranch::Compromised, "heavy collateral marks mission compromised");
        ledger.incident_ignored = true;
        check(policy.evaluate_mission(ledger) == MissionBranch::Escalated, "ignored incident escalates mission outcome");

        bool invalid_rejected = false;
        try {
            CityActivityConfig invalid;
            invalid.police_containment_after_ms = invalid.police_dispatch_after_ms;
            CityActivityPolicy rejected(invalid);
        } catch (const std::invalid_argument&) {
            invalid_rejected = true;
        }
        check(invalid_rejected, "invalid timing configuration is rejected");

        std::cout << "CityActivityPolicyTests: all checks passed\n";
        return EXIT_SUCCESS;
    } catch (const std::exception& error) {
        std::cerr << "FAIL: " << error.what() << '\n';
        return EXIT_FAILURE;
    }
}
