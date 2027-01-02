#include "wcc/simulation_core.hpp"

#include <algorithm>
#include <cmath>
#include <limits>

namespace wcc::sim {
namespace {
float clamp01(float value) noexcept { return std::clamp(value, 0.0F, 1.0F); }
Vec3 subtract(Vec3 a, Vec3 b) noexcept { return {a.x - b.x, a.y - b.y, a.z - b.z}; }
Vec3 scale(Vec3 v, float s) noexcept { return {v.x * s, v.y * s, v.z * s}; }
Vec3 add(Vec3 a, Vec3 b) noexcept { return {a.x + b.x, a.y + b.y, a.z + b.z}; }
}

float LightResponseConfig::calculate(float received_light) const noexcept {
    const float low = std::max(0.0F, std::min(min_time_scale, max_time_scale));
    const float high = std::max(low, std::max(min_time_scale, max_time_scale));
    const float normalized = std::pow(clamp01(received_light), std::max(0.01F, response_power));
    return low + (high - low) * normalized;
}

void LocalTimeClock::tick(float world_delta_seconds, float received_light,
                          const LightResponseConfig& config) noexcept {
    if (!std::isfinite(world_delta_seconds) || world_delta_seconds <= 0.0F) return;
    last_received_light = clamp01(received_light);
    time_scale = config.calculate(last_received_light);
    local_seconds += static_cast<double>(world_delta_seconds) * static_cast<double>(time_scale);
}

FixedStepClock::FixedStepClock(double frequency_hz, std::uint32_t max_catch_up_steps) noexcept
    : step_seconds_(1.0 / std::max(1.0, frequency_hz)),
      max_catch_up_steps_(std::max(1U, max_catch_up_steps)) {}

std::uint32_t FixedStepClock::advance(double elapsed_seconds) noexcept {
    if (!std::isfinite(elapsed_seconds) || elapsed_seconds <= 0.0) return 0U;
    accumulator_ += elapsed_seconds;
    const auto available = static_cast<std::uint64_t>(accumulator_ / step_seconds_);
    const auto steps = static_cast<std::uint32_t>(std::min<std::uint64_t>(available, max_catch_up_steps_));
    accumulator_ -= static_cast<double>(steps) * step_seconds_;
    total_steps_ += steps;
    if (available > max_catch_up_steps_) {
        const double dropped = accumulator_ - std::fmod(accumulator_, step_seconds_);
        dropped_seconds_ += dropped;
        accumulator_ -= dropped;
    }
    return steps;
}

void RigidBodyState::apply_force(Vec3 force) noexcept { accumulated_force = add(accumulated_force, force); }

void RigidBodyState::step(float delta_seconds, Vec3 gravity) noexcept {
    if (!std::isfinite(delta_seconds) || delta_seconds <= 0.0F ||
        !std::isfinite(mass) || mass <= 0.0F) {
        accumulated_force = {};
        return;
    }
    const Vec3 acceleration = add(gravity, scale(accumulated_force, 1.0F / mass));
    velocity = add(velocity, scale(acceleration, delta_seconds));
    position = add(position, scale(velocity, delta_seconds));
    accumulated_force = {};
}

void LeafState::step(float delta_seconds, Vec3 wind_velocity, float drag) noexcept {
    if (!std::isfinite(delta_seconds) || delta_seconds <= 0.0F) return;
    const Vec3 relative_wind = subtract(wind_velocity, velocity);
    const Vec3 acceleration = scale(relative_wind, std::max(0.0F, drag));
    velocity = add(velocity, scale(acceleration, delta_seconds));
    position = add(position, scale(velocity, delta_seconds));
    angular_velocity += (relative_wind.x * 0.35F - angular_velocity * 0.8F) * delta_seconds;
    yaw_radians += angular_velocity * delta_seconds;
}

SandHeightField::SandHeightField(std::uint32_t width, std::uint32_t height, float cell_size,
                                 float initial_height)
    : width_(width), height_(height), cell_size_(cell_size) {
    if (width < 3U || height < 3U || !std::isfinite(cell_size) || cell_size <= 0.0F) {
        width_ = height_ = 0U; cell_size_ = 0.0F; return;
    }
    const std::uint64_t count = static_cast<std::uint64_t>(width) * height;
    if (count > 16'777'216ULL) { width_ = height_ = 0U; cell_size_ = 0.0F; return; }
    heights_.assign(static_cast<std::size_t>(count), initial_height);
}

bool SandHeightField::valid() const noexcept {
    return width_ >= 3U && height_ >= 3U &&
        heights_.size() == static_cast<std::size_t>(width_) * height_;
}

void SandHeightField::apply_impact(float world_x, float world_z, float radius, float depth) noexcept {
    if (!valid() || !std::isfinite(radius) || !std::isfinite(depth) || radius <= 0.0F || depth <= 0.0F) return;
    const float cx = world_x / cell_size_ + static_cast<float>(width_ - 1U) * 0.5F;
    const float cz = world_z / cell_size_ + static_cast<float>(height_ - 1U) * 0.5F;
    const int extent = static_cast<int>(std::ceil(radius / cell_size_));
    const int min_x = std::max(1, static_cast<int>(std::floor(cx)) - extent);
    const int max_x = std::min(static_cast<int>(width_) - 2, static_cast<int>(std::ceil(cx)) + extent);
    const int min_z = std::max(1, static_cast<int>(std::floor(cz)) - extent);
    const int max_z = std::min(static_cast<int>(height_) - 2, static_cast<int>(std::ceil(cz)) + extent);
    for (int z = min_z; z <= max_z; ++z) for (int x = min_x; x <= max_x; ++x) {
        const float dx = (static_cast<float>(x) - cx) * cell_size_;
        const float dz = (static_cast<float>(z) - cz) * cell_size_;
        const float distance = std::sqrt(dx * dx + dz * dz);
        if (distance < radius) {
            const float t = 1.0F - distance / radius;
            const float weight = t * t * (3.0F - 2.0F * t);
            heights_[static_cast<std::size_t>(z) * width_ + static_cast<std::size_t>(x)] -= depth * weight;
        }
    }
}

void SandHeightField::relax(float delta_seconds, float relaxation_rate) {
    if (!valid() || !std::isfinite(delta_seconds) || delta_seconds <= 0.0F) return;
    const float alpha = std::clamp(delta_seconds * std::max(0.0F, relaxation_rate), 0.0F, 0.25F);
    std::vector<float> next = heights_;
    for (std::uint32_t z = 1U; z + 1U < height_; ++z) for (std::uint32_t x = 1U; x + 1U < width_; ++x) {
        const std::size_t i = static_cast<std::size_t>(z) * width_ + x;
        const float average = (heights_[i - 1U] + heights_[i + 1U] +
                               heights_[i - width_] + heights_[i + width_]) * 0.25F;
        next[i] = heights_[i] + (average - heights_[i]) * alpha;
    }
    heights_.swap(next);
}

CapacityPlan plan_capacity(std::uint64_t memory_budget_bytes, std::uint64_t max_storage_buffer_bytes,
                           std::uint64_t requested_water_count,
                           std::uint64_t requested_fire_cells) noexcept {
    CapacityPlan plan;
    plan.water_particle_count = requested_water_count;
    plan.fire_cell_count = requested_fire_cells;
    constexpr std::uint64_t water_bytes_per_particle = sizeof(WaterParticle);
    constexpr std::uint64_t fire_bytes_per_cell = sizeof(FireCell);
    if (requested_water_count > std::numeric_limits<std::uint64_t>::max() / water_bytes_per_particle ||
        requested_fire_cells > std::numeric_limits<std::uint64_t>::max() / (fire_bytes_per_cell * 2ULL)) return plan;
    plan.water_bytes = requested_water_count * water_bytes_per_particle;
    plan.fire_ping_pong_bytes = requested_fire_cells * fire_bytes_per_cell * 2ULL;
    if (plan.water_bytes > std::numeric_limits<std::uint64_t>::max() - plan.fire_ping_pong_bytes) return plan;
    plan.minimum_total_bytes = plan.water_bytes + plan.fire_ping_pong_bytes;
    const std::uint64_t chunk_bytes = std::min<std::uint64_t>(max_storage_buffer_bytes, 64ULL * 1024ULL * 1024ULL);
    plan.water_chunk_capacity = chunk_bytes / water_bytes_per_particle;
    plan.water_chunk_count = plan.water_chunk_capacity == 0ULL ? 0ULL :
        (requested_water_count + plan.water_chunk_capacity - 1ULL) / plan.water_chunk_capacity;
    plan.fits_declared_budget = memory_budget_bytes >= plan.minimum_total_bytes &&
        max_storage_buffer_bytes >= fire_bytes_per_cell * 2ULL && plan.water_chunk_capacity > 0ULL;
    return plan;
}

} // namespace wcc::sim
