#include "TerrainGenerationSubsystem.h"
#include "webcity/TerrainAlgorithms.h"

FPoissonDiskResult UTerrainGenerationSubsystem::GeneratePoissonDiskSamples(
    const FPoissonDiskSettings& Settings) const
{
    webcity::PoissonDiskConfig Config;
    Config.width = Settings.Width;
    Config.height = Settings.Height;
    Config.minimum_distance = Settings.MinimumDistance;
    Config.attempts_per_active_point = Settings.AttemptsPerActivePoint > 0
        ? static_cast<uint32>(Settings.AttemptsPerActivePoint) : 0u;
    Config.maximum_samples = Settings.MaximumSamples > 0
        ? static_cast<uint32>(Settings.MaximumSamples) : 0u;
    Config.seed = static_cast<uint64>(Settings.Seed);
    const auto Core = webcity::PoissonDiskSampler{}.generate(Config);
    FPoissonDiskResult Result;
    Result.bConfigurationValid = Core.configuration_valid;
    Result.Points.Reserve(static_cast<int32>(Core.points.size()));
    for (const auto& Point : Core.points) Result.Points.Add(FVector2D(Point.x, Point.y));
    return Result;
}

FHydraulicErosionResult UTerrainGenerationSubsystem::ApplyHydraulicErosion(
    const TArray<float>& Heightmap, int32 Width, int32 Height,
    const FHydraulicErosionSettings& Settings) const
{
    webcity::HydraulicErosionConfig Config;
    Config.droplet_count = Settings.DropletCount > 0 ? static_cast<uint32>(Settings.DropletCount) : 0u;
    Config.maximum_lifetime = Settings.MaximumLifetime > 0 ? static_cast<uint32>(Settings.MaximumLifetime) : 0u;
    Config.erosion_radius = Settings.ErosionRadius >= 0 ? static_cast<uint32>(Settings.ErosionRadius) : 33u;
    Config.inertia = Settings.Inertia; Config.sediment_capacity_factor = Settings.SedimentCapacityFactor;
    Config.minimum_slope = Settings.MinimumSlope; Config.deposit_rate = Settings.DepositRate;
    Config.erode_rate = Settings.ErodeRate; Config.evaporation_rate = Settings.EvaporationRate;
    Config.gravity = Settings.Gravity; Config.initial_speed = Settings.InitialSpeed;
    Config.initial_water = Settings.InitialWater; Config.seed = static_cast<uint64>(Settings.Seed);
    std::vector<float> Input;
    Input.reserve(static_cast<std::size_t>(Heightmap.Num()));
    for (const float Value : Heightmap) Input.push_back(Value);
    const auto Core = webcity::HydraulicErosion{}.apply(
        Input, Width > 0 ? static_cast<uint32>(Width) : 0u,
        Height > 0 ? static_cast<uint32>(Height) : 0u, Config);
    FHydraulicErosionResult Result;
    Result.bConfigurationValid = Core.configuration_valid;
    Result.TotalEroded = Core.total_eroded; Result.TotalDeposited = Core.total_deposited;
    Result.DropletsProcessed = static_cast<int32>(Core.droplets_processed);
    Result.Heights.Reserve(static_cast<int32>(Core.heights.size()));
    for (const float Value : Core.heights) Result.Heights.Add(Value);
    return Result;
}

FMaterialPointMethod2DResult UTerrainGenerationSubsystem::StepMaterialPointMethod2D(
    const TArray<FMaterialPointParticle2D>& Particles,
    const FMaterialPointMethod2DSettings& Settings) const
{
    webcity::Mpm2DConfig Config;
    Config.grid_resolution = Settings.GridResolution > 0 ? static_cast<uint32>(Settings.GridResolution) : 0u;
    Config.time_step = Settings.TimeStep; Config.gravity_x = static_cast<float>(Settings.Gravity.X);
    Config.gravity_y = static_cast<float>(Settings.Gravity.Y); Config.lame_lambda = Settings.LameLambda;
    Config.lame_mu = Settings.LameMu;
    Config.maximum_particles = Settings.MaximumParticles > 0
        ? static_cast<uint32>(Settings.MaximumParticles) : 0u;
    std::vector<webcity::MpmParticle2D> Input;
    Input.reserve(static_cast<std::size_t>(Particles.Num()));
    for (const auto& Particle : Particles) {
        webcity::MpmParticle2D P;
        P.x = static_cast<float>(Particle.Position.X); P.y = static_cast<float>(Particle.Position.Y);
        P.velocity_x = static_cast<float>(Particle.Velocity.X); P.velocity_y = static_cast<float>(Particle.Velocity.Y);
        P.deformation_00 = static_cast<float>(Particle.Deformation.X);
        P.deformation_01 = static_cast<float>(Particle.Deformation.Y);
        P.deformation_10 = static_cast<float>(Particle.Deformation.Z);
        P.deformation_11 = static_cast<float>(Particle.Deformation.W);
        P.affine_00 = static_cast<float>(Particle.AffineVelocity.X);
        P.affine_01 = static_cast<float>(Particle.AffineVelocity.Y);
        P.affine_10 = static_cast<float>(Particle.AffineVelocity.Z);
        P.affine_11 = static_cast<float>(Particle.AffineVelocity.W);
        P.mass = Particle.Mass; P.volume = Particle.Volume; Input.push_back(P);
    }
    const auto Core = webcity::MaterialPointMethod2D{}.step(Input, Config);
    FMaterialPointMethod2DResult Result;
    Result.bConfigurationValid = Core.configuration_valid;
    Result.Particles.Reserve(static_cast<int32>(Core.particles.size()));
    for (const auto& P : Core.particles) {
        FMaterialPointParticle2D Out;
        Out.Position = FVector2D(P.x, P.y); Out.Velocity = FVector2D(P.velocity_x, P.velocity_y);
        Out.Deformation = FVector4(P.deformation_00, P.deformation_01, P.deformation_10, P.deformation_11);
        Out.AffineVelocity = FVector4(P.affine_00, P.affine_01, P.affine_10, P.affine_11);
        Out.Mass = P.mass; Out.Volume = P.volume; Result.Particles.Add(Out);
    }
    return Result;
}
