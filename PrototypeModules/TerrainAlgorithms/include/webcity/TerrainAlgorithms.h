#pragma once

#include <cstdint>
#include <vector>

namespace webcity {
struct Point2 { float x = 0.0F; float y = 0.0F; };
struct PoissonDiskConfig {
    float width = 100.0F, height = 100.0F, minimum_distance = 5.0F;
    std::uint32_t attempts_per_active_point = 30, maximum_samples = 100000;
    std::uint64_t seed = 1;
};
struct PoissonDiskResult { std::vector<Point2> points; bool configuration_valid = true; };
class PoissonDiskSampler final {
public: PoissonDiskResult generate(const PoissonDiskConfig& config) const;
};
struct HydraulicErosionConfig {
    std::uint32_t droplet_count = 4000, maximum_lifetime = 40, erosion_radius = 2;
    float inertia = 0.05F, sediment_capacity_factor = 4.0F, minimum_slope = 0.01F;
    float deposit_rate = 0.3F, erode_rate = 0.3F, evaporation_rate = 0.015F;
    float gravity = 4.0F, initial_speed = 1.0F, initial_water = 1.0F;
    std::uint64_t seed = 1;
};
struct HydraulicErosionResult {
    std::vector<float> heights; double total_eroded = 0.0, total_deposited = 0.0;
    std::uint32_t droplets_processed = 0; bool configuration_valid = true;
};
class HydraulicErosion final {
public:
    HydraulicErosionResult apply(const std::vector<float>& heights, std::uint32_t width,
                                 std::uint32_t height, const HydraulicErosionConfig& config) const;
};
struct MpmParticle2D {
    float x=0.0F,y=0.0F,velocity_x=0.0F,velocity_y=0.0F;
    float deformation_00=1.0F,deformation_01=0.0F,deformation_10=0.0F,deformation_11=1.0F;
    float affine_00=0.0F,affine_01=0.0F,affine_10=0.0F,affine_11=0.0F;
    float mass=1.0F,volume=1.0F;
};
struct Mpm2DConfig {
    std::uint32_t grid_resolution=64;
    float time_step=0.0005F,gravity_x=0.0F,gravity_y=-9.81F;
    float lame_lambda=20.0F,lame_mu=20.0F;
    std::uint32_t maximum_particles=100000;
};
struct Mpm2DResult { std::vector<MpmParticle2D> particles; bool configuration_valid=true; };
/** One deterministic 2-D MLS-MPM time step with quadratic B-spline transfer. */
class MaterialPointMethod2D final {
public:
    Mpm2DResult step(const std::vector<MpmParticle2D>& particles,const Mpm2DConfig& config) const;
};
} // namespace webcity
