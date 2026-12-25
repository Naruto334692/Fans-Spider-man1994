#include "webcity/CityActivityRuntime.h"

#include <cstdlib>
#include <iostream>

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
    CityActivityRuntime runtime;
    IncidentSnapshot incident;
    auto first = runtime.update_incident(incident);
    check(first.police_phase_changed, "first sample emits initial police phase");
    check(first.police_response_changed, "first sample emits initial police response");
    check(first.traffic_changed, "first sample emits initial traffic state");
    check(first.civilians_changed, "first sample emits initial civilian state");

    auto stable = runtime.update_incident(incident);
    check(!stable.police_phase_changed, "stable police phase does not re-emit");
    check(!stable.police_response_changed, "stable police response does not re-emit");
    check(!stable.traffic_changed, "stable traffic state does not re-emit");
    check(!stable.civilians_changed, "stable civilian state does not re-emit");

    incident.active = true;
    incident.threats_active = true;
    incident.active_threats = 1;
    incident.age_ms = 2000;
    incident.threat_pressure = 55;
    auto changed = runtime.update_incident(incident);
    check(changed.police_phase_changed, "police phase transition is detected");
    check(changed.police_response_changed, "police response transition is detected");
    check(changed.traffic_changed, "traffic transition is detected");
    check(changed.civilians_changed, "civilian transition is detected");
    stable = runtime.update_incident(incident);
    check(!stable.police_phase_changed && !stable.police_response_changed &&
          !stable.traffic_changed && !stable.civilians_changed,
          "identical incident sample is idempotent");

    incident.age_ms = 7000;
    incident.active_threats = 1;
    incident.threat_pressure = 55;
    runtime.update_incident(incident);
    incident.active_threats = 2;
    changed = runtime.update_incident(incident);
    check(!changed.police_phase_changed && changed.police_response_changed,
          "police support response changes without phase change");

    runtime.begin_mission();
    check(runtime.record_civilian_rescue(1001), "first rescue is recorded");
    check(!runtime.record_civilian_rescue(1001), "duplicate rescue id is ignored");
    check(!runtime.record_civilian_rescue(0), "zero rescue id is rejected");
    check(runtime.record_civilian_rescue(1002), "second distinct rescue is recorded");
    check(runtime.record_collateral_event(5001), "collateral event is recorded");
    check(!runtime.record_collateral_event(5001), "duplicate collateral event id is ignored");
    check(runtime.mark_threat_neutralized(), "threat neutralization is recorded");
    check(!runtime.mark_threat_neutralized(), "neutralization event is idempotent");
    MissionResult result = runtime.complete_mission();
    check(result.finalized, "mission result is finalized");
    check(result.score == 85, "mission score reflects two rescues and one collateral event");
    check(result.branch == MissionBranch::Commended, "score selects commended branch");
    const MissionResult repeated = runtime.complete_mission();
    check(repeated.score == result.score && repeated.branch == result.branch,
          "repeated completion returns frozen result");
    check(!runtime.record_civilian_rescue(1003), "finalized mission rejects later rescue events");
    check(!runtime.record_collateral_event(5002), "finalized mission rejects later collateral events");

    runtime.begin_mission();
    check(runtime.mission_ledger().civilians_rescued == 0, "new mission resets rescue ledger");
    check(!runtime.mission_finalized(), "new mission clears finalized state");
    stable = runtime.update_incident(incident);
    check(stable.police_phase_changed && stable.police_response_changed &&
          stable.traffic_changed && stable.civilians_changed,
          "new mission re-emits initial city state after reset");
    check(runtime.mark_incident_ignored(), "ignored incident is recorded");
    result = runtime.complete_mission();
    check(result.branch == MissionBranch::Escalated, "ignored incident affects mission branch");

    std::cout << "CityActivityRuntimeTests: all checks passed\n";
    return EXIT_SUCCESS;
}
