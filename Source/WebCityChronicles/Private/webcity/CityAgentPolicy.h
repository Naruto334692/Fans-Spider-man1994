#pragma once

#include <cstddef>
#include <cstdint>
#include <vector>

namespace webcity {

enum class PoliceMovement : std::uint8_t {
    Patrol,
    Respond,
    Contain,
    Investigate,
    ReturnToPatrol,
    Hold
};

enum class TrafficAction : std::uint8_t {
    Proceed,
    SlowDown,
    YieldToEmergency,
    Reroute,
    StopAndHold
};

enum class CivilianAction : std::uint8_t {
    Normal,
    Cautious,
    SeekShelter,
    Evacuate,
    ShelterInPlace
};

struct RouteCandidate {
    std::uint32_t route_id{0};
    std::uint32_t travel_time_ms{0};
    std::uint8_t hazard_pressure{0};
    std::uint8_t remaining_capacity{0};
    bool blocked{false};
    bool safe_for_police{false};
    bool safe_for_civilians{false};
};

struct CityAgentConfig {
    std::uint32_t police_containment_after_ms{6500};
    std::uint16_t traffic_slow_distance_m{160};
    std::uint8_t civilian_cautious_pressure{20};
    std::uint8_t civilian_shelter_pressure{40};
    std::uint8_t civilian_flee_pressure{75};
    std::uint16_t traffic_min_speed_permille{350};
};

struct PoliceAgentInput {
    bool incident_active{false};
    std::uint64_t incident_age_ms{0};
    bool threats_active{false};
    std::uint8_t active_threats{0};
    bool assigned_to_incident{false};
};

struct PoliceAgentDecision {
    PoliceMovement movement{PoliceMovement::Patrol};
    bool route_found{false};
    std::uint32_t route_id{0};
    bool use_siren{false};
    std::uint16_t speed_permille{1000};
};

struct TrafficAgentInput {
    bool incident_active{false};
    std::uint16_t distance_to_incident_m{65535};
    std::uint8_t threat_pressure{0};
    std::uint8_t blocked_lanes{0};
    bool emergency_vehicle_nearby{false};
    bool safe_detour_available{false};
};

struct TrafficAgentDecision {
    TrafficAction action{TrafficAction::Proceed};
    std::uint16_t speed_permille{1000};
};

struct CivilianAgentInput {
    bool at_risk{false};
    bool evacuation_required{false};
    std::uint8_t threat_pressure{0};
};

struct CivilianAgentDecision {
    CivilianAction action{CivilianAction::Normal};
    bool route_found{false};
    std::uint32_t route_id{0};
};

class CityAgentPolicy {
public:
    explicit CityAgentPolicy(CityAgentConfig config = {});

    PoliceAgentDecision evaluate_police(
        const PoliceAgentInput& input,
        const std::vector<RouteCandidate>& routes) const;
    TrafficAgentDecision evaluate_traffic(const TrafficAgentInput& input) const;
    CivilianAgentDecision evaluate_civilian(
        const CivilianAgentInput& input,
        const std::vector<RouteCandidate>& routes) const;

    bool is_valid() const noexcept { return configuration_valid_; }

private:
    CityAgentConfig config_;
    bool configuration_valid_{true};

    bool select_police_route(const std::vector<RouteCandidate>& routes,
                             std::uint32_t& route_id) const;
    bool select_civilian_route(const std::vector<RouteCandidate>& routes,
                               std::uint32_t& route_id) const;
};

}  // namespace webcity
