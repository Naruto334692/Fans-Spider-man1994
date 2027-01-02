#pragma once

#include <cstdint>
#include <godot_cpp/classes/ref_counted.hpp>
#include <godot_cpp/variant/dictionary.hpp>
#include "wcc/simulation_core.hpp"

namespace godot {
class WCCSimulationBridge : public RefCounted {
    GDCLASS(WCCSimulationBridge, RefCounted)
private:
    wcc::sim::FixedStepClock fixed_clock_{120.0, 8U};
    wcc::sim::LightResponseConfig light_response_{};
    wcc::sim::LocalTimeClock local_clock_{};
protected:
    static void _bind_methods();
public:
    WCCSimulationBridge() = default;
    ~WCCSimulationBridge() override = default;
    void set_light_response(double minimum_scale, double maximum_scale, double response_power);
    [[nodiscard]] Dictionary advance_world(double elapsed_seconds);
    [[nodiscard]] Dictionary advance_local_clock(double world_delta_seconds, double received_light);
    [[nodiscard]] Dictionary calculate_capacity(std::int64_t memory_budget_bytes,
        std::int64_t max_storage_buffer_bytes,
        std::int64_t water_particle_count = 10'000'000,
        std::int64_t fire_cell_count = 1'000'000) const;
    [[nodiscard]] Dictionary get_contract() const;
    void reset_local_clock();
};
} // namespace godot
