#pragma once

#include <array>
#include <cstddef>
#include <cstdint>
#include <vector>

namespace wcc::sim {

struct Vec3 {
    float x{0.0F};
    float y{0.0F};
    float z{0.0F};
};

struct LightResponseConfig {
    float min_time_scale{0.25F};
    float max_time_scale{2.0F};
    float response_power{1.0F};
    [[nodiscard]] float calculate(float received_light) const noexcept;
};

struct LocalTimeClock {
    double local_seconds{0.0};
    float time_scale{1.0F};
    float last_received_light{0.0F};
    void tick(float world_delta_seconds, float received_light, const LightResponseConfig& config) noexcept;
};

class FixedStepClock {
public:
    explicit FixedStepClock(double frequency_hz = 120.0, std::uint32_t max_catch_up_steps = 8U) noexcept;
    [[nodiscard]] std::uint32_t advance(double elapsed_seconds) noexcept;
    [[nodiscard]] double step_seconds() const noexcept { return step_seconds_; }
    [[nodiscard]] std::uint64_t total_steps() const noexcept { return total_steps_; }
    [[nodiscard]] double dropped_seconds() const noexcept { return dropped_seconds_; }
private:
    double step_seconds_;
    double accumulator_{0.0};
    std::uint32_t max_catch_up_steps_;
    std::uint64_t total_steps_{0U};
    double dropped_seconds_{0.0};
};

// GPU std430: two vec4 groups, 32 bytes per water particle.
struct alignas(16) WaterParticle {
    std::array<float, 4> position_age{};   // xyz position, w local age
    std::array<float, 4> velocity_mass{};  // xyz velocity, w mass
};
static_assert(sizeof(WaterParticle) == 32U, "WaterParticle must match std430 GPU layout");

// Same compact std430 layout for independently timed sand grains.
struct alignas(16) SandGrain {
    std::array<float, 4> position_age{};
    std::array<float, 4> velocity_mass{};
};
static_assert(sizeof(SandGrain) == 32U, "SandGrain must match std430 GPU layout");

// GPU std430: one vec4 per volumetric fire cell, 16 bytes.
struct alignas(16) FireCell {
    float density{0.0F};
    float temperature{0.0F};
    float fuel{0.0F};
    float local_seconds{0.0F};
};
static_assert(sizeof(FireCell) == 16U, "FireCell must match std430 GPU layout");

// Ember / flame-glint particle: 32 bytes, each keeps an independent local age.
struct alignas(16) FireSpark {
    std::array<float, 4> position_age{};
    std::array<float, 4> velocity_intensity{};
};
static_assert(sizeof(FireSpark) == 32U, "FireSpark must match std430 GPU layout");

struct RigidBodyState {
    Vec3 position{};
    Vec3 velocity{};
    Vec3 accumulated_force{};
    float mass{1.0F};
    void apply_force(Vec3 force) noexcept;
    void step(float delta_seconds, Vec3 gravity = {0.0F, -9.81F, 0.0F}) noexcept;
};

struct LeafState {
    Vec3 position{};
    Vec3 velocity{};
    float yaw_radians{0.0F};
    float angular_velocity{0.0F};
    void step(float delta_seconds, Vec3 wind_velocity, float drag = 1.8F) noexcept;
};

class SandHeightField {
public:
    SandHeightField(std::uint32_t width, std::uint32_t height, float cell_size, float initial_height = 0.0F);
    [[nodiscard]] bool valid() const noexcept;
    [[nodiscard]] std::uint32_t width() const noexcept { return width_; }
    [[nodiscard]] std::uint32_t height() const noexcept { return height_; }
    [[nodiscard]] const std::vector<float>& samples() const noexcept { return heights_; }
    void apply_impact(float world_x, float world_z, float radius, float depth) noexcept;
    void relax(float delta_seconds, float relaxation_rate = 0.35F);
private:
    std::uint32_t width_;
    std::uint32_t height_;
    float cell_size_;
    std::vector<float> heights_;
};

struct CapacityPlan {
    std::uint64_t water_particle_count{10'000'000ULL};
    std::uint64_t fire_cell_count{1'000'000ULL};
    std::uint64_t water_bytes{0ULL};
    std::uint64_t fire_ping_pong_bytes{0ULL};
    std::uint64_t minimum_total_bytes{0ULL};
    std::uint64_t water_chunk_count{0ULL};
    std::uint64_t water_chunk_capacity{0ULL};
    bool fits_declared_budget{false};
};

[[nodiscard]] CapacityPlan plan_capacity(std::uint64_t memory_budget_bytes,
    std::uint64_t max_storage_buffer_bytes,
    std::uint64_t requested_water_count = 10'000'000ULL,
    std::uint64_t requested_fire_cells = 1'000'000ULL) noexcept;

} // namespace wcc::sim
