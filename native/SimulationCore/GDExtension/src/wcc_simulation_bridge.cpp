#include "wcc_simulation_bridge.hpp"
#include <algorithm>
#include <cmath>
#include <godot_cpp/core/class_db.hpp>
#include <godot_cpp/variant/utility_functions.hpp>

namespace godot {
void WCCSimulationBridge::_bind_methods() {
    ClassDB::bind_method(D_METHOD("set_light_response", "minimum_scale", "maximum_scale", "response_power"),
        &WCCSimulationBridge::set_light_response);
    ClassDB::bind_method(D_METHOD("advance_world", "elapsed_seconds"), &WCCSimulationBridge::advance_world);
    ClassDB::bind_method(D_METHOD("advance_local_clock", "world_delta_seconds", "received_light"),
        &WCCSimulationBridge::advance_local_clock);
    ClassDB::bind_method(D_METHOD("calculate_capacity", "memory_budget_bytes", "max_storage_buffer_bytes",
            "water_particle_count", "fire_cell_count"),
        &WCCSimulationBridge::calculate_capacity, DEFVAL(10'000'000), DEFVAL(1'000'000));
    ClassDB::bind_method(D_METHOD("get_contract"), &WCCSimulationBridge::get_contract);
    ClassDB::bind_method(D_METHOD("reset_local_clock"), &WCCSimulationBridge::reset_local_clock);
}

void WCCSimulationBridge::set_light_response(double minimum_scale, double maximum_scale,
                                               double response_power) {
    if (!std::isfinite(minimum_scale) || !std::isfinite(maximum_scale) || !std::isfinite(response_power)) {
        UtilityFunctions::push_warning("WCCSimulationBridge: ignored non-finite light response settings.");
        return;
    }
    const double low = std::clamp(std::min(minimum_scale, maximum_scale), 0.0, 8.0);
    const double high = std::clamp(std::max(minimum_scale, maximum_scale), low, 8.0);
    light_response_.min_time_scale = static_cast<float>(low);
    light_response_.max_time_scale = static_cast<float>(high);
    light_response_.response_power = static_cast<float>(std::clamp(response_power, 0.01, 8.0));
}

Dictionary WCCSimulationBridge::advance_world(double elapsed_seconds) {
    Dictionary result;
    if (!std::isfinite(elapsed_seconds) || elapsed_seconds <= 0.0) {
        result["fixed_steps"] = 0;
        result["step_seconds"] = fixed_clock_.step_seconds();
        result["total_steps"] = static_cast<std::int64_t>(fixed_clock_.total_steps());
        result["dropped_seconds"] = fixed_clock_.dropped_seconds();
        result["accepted"] = false;
        return result;
    }
    const std::uint32_t steps = fixed_clock_.advance(elapsed_seconds);
    result["fixed_steps"] = static_cast<std::int64_t>(steps);
    result["step_seconds"] = fixed_clock_.step_seconds();
    result["total_steps"] = static_cast<std::int64_t>(fixed_clock_.total_steps());
    result["dropped_seconds"] = fixed_clock_.dropped_seconds();
    result["accepted"] = true;
    return result;
}

Dictionary WCCSimulationBridge::advance_local_clock(double world_delta_seconds, double received_light) {
    local_clock_.tick(static_cast<float>(world_delta_seconds), static_cast<float>(received_light), light_response_);
    Dictionary result;
    result["local_seconds"] = local_clock_.local_seconds;
    result["time_scale"] = static_cast<double>(local_clock_.time_scale);
    result["received_light"] = static_cast<double>(local_clock_.last_received_light);
    return result;
}

Dictionary WCCSimulationBridge::calculate_capacity(std::int64_t memory_budget_bytes,
        std::int64_t max_storage_buffer_bytes, std::int64_t water_particle_count,
        std::int64_t fire_cell_count) const {
    const auto non_negative = [](std::int64_t value) noexcept -> std::uint64_t {
        return static_cast<std::uint64_t>(std::max<std::int64_t>(0, value));
    };
    const auto plan = wcc::sim::plan_capacity(non_negative(memory_budget_bytes),
        non_negative(max_storage_buffer_bytes), non_negative(water_particle_count), non_negative(fire_cell_count));
    Dictionary result;
    result["water_particle_count"] = static_cast<std::int64_t>(plan.water_particle_count);
    result["fire_cell_count"] = static_cast<std::int64_t>(plan.fire_cell_count);
    result["water_bytes"] = static_cast<std::int64_t>(plan.water_bytes);
    result["fire_ping_pong_bytes"] = static_cast<std::int64_t>(plan.fire_ping_pong_bytes);
    result["minimum_total_bytes"] = static_cast<std::int64_t>(plan.minimum_total_bytes);
    result["water_chunk_count"] = static_cast<std::int64_t>(plan.water_chunk_count);
    result["water_chunk_capacity"] = static_cast<std::int64_t>(plan.water_chunk_capacity);
    result["fits_declared_budget"] = plan.fits_declared_budget;
    return result;
}

Dictionary WCCSimulationBridge::get_contract() const {
    Dictionary result;
    result["engine"] = "Godot 4.8";
    result["native_api"] = "GDExtension";
    result["simulation_language"] = "C++17";
    result["fixed_physics_hz"] = 120;
    result["maximum_catch_up_steps"] = 8;
    result["light_driven_local_time"] = true;
    result["capacity_planner"] = true;
    result["gpu_dispatch_connected"] = false;
    result["hardware_ray_tracing_output"] = false;
    return result;
}
void WCCSimulationBridge::reset_local_clock() { local_clock_ = wcc::sim::LocalTimeClock{}; }
} // namespace godot
