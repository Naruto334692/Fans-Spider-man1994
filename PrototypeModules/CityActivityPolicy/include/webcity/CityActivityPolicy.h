#pragma once

#include <cstdint>

namespace webcity {

enum class PolicePhase : std::uint8_t {
    Monitoring,
    EnRoute,
    Containment,
    Investigating
};

enum class TrafficDirective : std::uint8_t {
    Resume,
    SlowDown,
    YieldToEmergency,
    Reroute,
    StopAndHold
};

enum class CivilianDirective : std::uint8_t {
    Resume,
    Cautious,
    Shelter,
    Flee
};

enum class MissionBranch : std::uint8_t {
    Active,
    Commended,
    Standard,
    Compromised,
    Escalated
};

struct CityActivityConfig {
    std::uint32_t police_dispatch_after_ms{1800};
    std::uint32_t police_containment_after_ms{6500};
    std::uint8_t civilian_cautious_pressure{20};
    std::uint8_t civilian_shelter_pressure{40};
    std::uint8_t civilian_flee_pressure{75};
    std::uint8_t max_rescues_for_score{2};
};

struct IncidentSnapshot {
    bool active{false};
    std::uint64_t age_ms{0};
    bool threats_active{false};
    std::uint8_t active_threats{0};
    std::uint8_t threat_pressure{0};
    std::uint8_t civilians_at_risk{0};
    std::uint8_t blocked_lanes{0};
    bool police_approaching{false};
    bool safe_route_available{true};
};

struct CityActivityResponse {
    PolicePhase police_phase{PolicePhase::Monitoring};
    TrafficDirective traffic{TrafficDirective::Resume};
    CivilianDirective civilians{CivilianDirective::Resume};
    std::uint8_t dispatched_units{0};
    bool request_area_containment{false};
};

struct MissionLedger {
    bool completed{false};
    bool threat_neutralized{false};
    std::uint8_t civilians_rescued{0};
    std::uint8_t collateral_events{0};
    bool incident_ignored{false};
};

class CityActivityPolicy {
public:
    explicit CityActivityPolicy(CityActivityConfig config = {});

    CityActivityResponse evaluate(const IncidentSnapshot& incident) const;
    MissionBranch evaluate_mission(const MissionLedger& ledger) const;
    std::uint8_t mission_score(const MissionLedger& ledger) const;
    bool is_valid() const noexcept { return configuration_valid_; }

private:
    CityActivityConfig config_;
    bool configuration_valid_{true};
};

}  // namespace webcity
