#pragma once

#include "webcity/CityActivityPolicy.h"

#include <cstdint>
#include <unordered_set>

namespace webcity {

struct CityActivityChanges {
    CityActivityResponse response{};
    bool police_phase_changed{false};
    bool police_response_changed{false};
    bool traffic_changed{false};
    bool civilians_changed{false};
};

struct MissionResult {
    MissionBranch branch{MissionBranch::Active};
    std::uint8_t score{0};
    bool finalized{false};
};

/** Stateful, idempotent event adapter around CityActivityPolicy.
 *  Intended to be called on the game thread from a WorldSubsystem or manager.
 */
class CityActivityRuntime {
public:
    explicit CityActivityRuntime(CityActivityConfig config = {});

    CityActivityChanges update_incident(const IncidentSnapshot& incident);
    void begin_mission();
    bool record_civilian_rescue(std::uint64_t civilian_id);
    bool record_collateral_event(std::uint64_t event_id);
    bool mark_threat_neutralized();
    bool mark_incident_ignored();
    MissionResult complete_mission();

    const MissionLedger& mission_ledger() const noexcept { return ledger_; }
    bool mission_finalized() const noexcept { return mission_result_.finalized; }

private:
    CityActivityPolicy policy_;
    MissionLedger ledger_{};
    MissionResult mission_result_{};
    CityActivityResponse last_response_{};
    bool has_last_response_{false};
    std::unordered_set<std::uint64_t> rescued_civilians_;
    std::unordered_set<std::uint64_t> collateral_events_;
};

}  // namespace webcity
