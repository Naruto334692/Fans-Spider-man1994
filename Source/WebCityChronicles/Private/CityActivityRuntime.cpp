#include "webcity/CityActivityRuntime.h"

namespace webcity {

CityActivityRuntime::CityActivityRuntime(CityActivityConfig config) : policy_(config) {}

CityActivityChanges CityActivityRuntime::update_incident(const IncidentSnapshot& incident) {
    CityActivityChanges changes;
    changes.response = policy_.evaluate(incident);
    changes.police_phase_changed = !has_last_response_ ||
        changes.response.police_phase != last_response_.police_phase;
    changes.police_response_changed = !has_last_response_ ||
        changes.response.police_phase != last_response_.police_phase ||
        changes.response.dispatched_units != last_response_.dispatched_units ||
        changes.response.request_area_containment != last_response_.request_area_containment;
    changes.traffic_changed = !has_last_response_ ||
        changes.response.traffic != last_response_.traffic;
    changes.civilians_changed = !has_last_response_ ||
        changes.response.civilians != last_response_.civilians;
    last_response_ = changes.response;
    has_last_response_ = true;
    return changes;
}

void CityActivityRuntime::begin_mission() {
    ledger_ = MissionLedger{};
    mission_result_ = MissionResult{};
    rescued_civilians_.clear();
    collateral_events_.clear();
    last_response_ = CityActivityResponse{};
    has_last_response_ = false;
}

bool CityActivityRuntime::record_civilian_rescue(std::uint64_t civilian_id) {
    if (mission_result_.finalized || civilian_id == 0 || rescued_civilians_.size() >= 255) {
        return false;
    }
    const bool inserted = rescued_civilians_.insert(civilian_id).second;
    if (inserted) {
        ledger_.civilians_rescued = static_cast<std::uint8_t>(rescued_civilians_.size());
    }
    return inserted;
}

bool CityActivityRuntime::record_collateral_event(std::uint64_t event_id) {
    if (mission_result_.finalized || event_id == 0 || collateral_events_.size() >= 255) {
        return false;
    }
    const bool inserted = collateral_events_.insert(event_id).second;
    if (inserted) {
        ledger_.collateral_events = static_cast<std::uint8_t>(collateral_events_.size());
    }
    return inserted;
}

bool CityActivityRuntime::mark_threat_neutralized() {
    if (mission_result_.finalized || ledger_.threat_neutralized) {
        return false;
    }
    ledger_.threat_neutralized = true;
    return true;
}

bool CityActivityRuntime::mark_incident_ignored() {
    if (mission_result_.finalized || ledger_.incident_ignored) {
        return false;
    }
    ledger_.incident_ignored = true;
    return true;
}

MissionResult CityActivityRuntime::complete_mission() {
    if (mission_result_.finalized) {
        return mission_result_;
    }
    ledger_.completed = true;
    mission_result_.branch = policy_.evaluate_mission(ledger_);
    mission_result_.score = policy_.mission_score(ledger_);
    mission_result_.finalized = true;
    return mission_result_;
}

}  // namespace webcity
