#pragma once

#include <cstddef>
#include <cstdint>
#include <vector>

namespace webcity {

enum class WorldFeature : std::uint8_t {
    InteriorMapping = 0, Cloth, Skin, Grass, Hair, Asphalt, Clouds, Leaves,
    Flowers, Scales, EnemyQuality, Aerodynamics, BallPhysics, ActionPhysics,
    EnvironmentPhysics, ScreenSpaceReflections, CubeShadowMaps, MaterialPointMethod,
    DepthOfField, HydraulicErosion, PoissonDiskSampling, GaitBlending,
    ShellFur, SoftParticles, BehaviorTree,
    RigidBodies,
    VoronoiDestruction,
    SoftBodies,
    VerletIntegration,
    Ragdoll,
    TimeDilation,
    ProceduralTerrain,
    TriplanarTextures,
    GerstnerWaves,
    FresnelReflections,
    GpuParticles,
    AtmosphericScattering,
    SnowDeformation,
    SnowAccumulation,
    MicroHighlights,
    WindField,
    Suspension,
    Aurora,
    Heightmap,
    TextureSplatting,
    Impostors,
    InverseKinematics,
    Raymarching,
    GlobalIllumination,
    ProceduralInstancing,
    PBRTextures,
    PlanarReflections,
    EmissiveBloom,
    VolumetricLight,
    ColorGrading, Count
};
enum class WorldQuality : std::uint8_t { Off = 0, Low, Medium, High, Ultra };
enum class WorldActorClass : std::uint8_t {
    StaticWorld = 0, Player, Enemy, Foliage, Weather, Vehicle, Ball, Prop
};

struct WorldFeatureRequest {
    std::uint64_t actor_id = 0;
    WorldActorClass actor_class = WorldActorClass::Prop;
    WorldFeature feature = WorldFeature::InteriorMapping;
    std::uint8_t importance = 50;
    std::uint16_t distance_cm = 0;
    std::uint16_t projected_size_permille = 500;
    bool visible = true;
    bool on_screen = true;
    bool gameplay_critical = false;
    bool moving = false;
};
struct WorldSimulationBudget {
    std::uint32_t max_cost_units = 320;
    std::uint16_t max_active_features = 64;
    WorldQuality quality_cap = WorldQuality::High;
};
struct WorldFeatureDecision {
    std::uint64_t actor_id = 0;
    WorldActorClass actor_class = WorldActorClass::Prop;
    WorldFeature feature = WorldFeature::InteriorMapping;
    WorldQuality quality = WorldQuality::Off;
    std::uint16_t estimated_cost_units = 0;
    std::uint16_t update_interval_ms = 0; // 0 = renderer/procedural-job cadence (not Actor Tick)
    bool enabled = false;
};
struct WorldSimulationResult {
    std::vector<WorldFeatureDecision> decisions;
    std::uint32_t estimated_cost_units = 0;
    std::uint16_t active_features = 0;
    std::uint16_t skipped_features = 0;
    bool configuration_valid = true;
};

class WorldSimulationPolicy final {
public:
    WorldSimulationResult evaluate(
        const std::vector<WorldFeatureRequest>& requests,
        const WorldSimulationBudget& budget) const noexcept;
    static constexpr std::uint64_t valid_feature_mask() noexcept {
        return (std::uint64_t{1} << static_cast<std::uint8_t>(WorldFeature::Count)) - 1u;
    }
};

} // namespace webcity
