#include "WorldSimulationQualitySubsystem.h"
#include "webcity/WorldSimulationPolicy.h"

namespace {
void AddFeatureRequests(const FWorldSimulationActorInput& Actor,
                        std::vector<webcity::WorldFeatureRequest>& Out)
{
    const bool Requested[] = {
        Actor.bInteriorMapping, Actor.bCloth, Actor.bSkin, Actor.bGrass,
        Actor.bHair, Actor.bAsphalt, Actor.bClouds, Actor.bLeaves,
        Actor.bFlowers, Actor.bScales, Actor.bEnemyQuality, Actor.bAerodynamics,
        Actor.bBallPhysics, Actor.bActionPhysics, Actor.bEnvironmentPhysics,
        Actor.bScreenSpaceReflections, Actor.bCubeShadowMaps,
        Actor.bMaterialPointMethod, Actor.bDepthOfField, Actor.bHydraulicErosion,
        Actor.bPoissonDiskSampling, Actor.bGaitBlending, Actor.bShellFur,
        Actor.bSoftParticles, Actor.bBehaviorTree,
        Actor.bRigidBodies,
        Actor.bVoronoiDestruction,
        Actor.bSoftBodies,
        Actor.bVerletIntegration,
        Actor.bRagdoll,
        Actor.bTimeDilation,
        Actor.bProceduralTerrain,
        Actor.bTriplanarTextures,
        Actor.bGerstnerWaves,
        Actor.bFresnelReflections,
        Actor.bGpuParticles,
        Actor.bAtmosphericScattering,
        Actor.bSnowDeformation,
        Actor.bSnowAccumulation,
        Actor.bMicroHighlights,
        Actor.bWindField,
        Actor.bSuspension,
        Actor.bAurora,
        Actor.bHeightmap,
        Actor.bTextureSplatting,
        Actor.bImpostors,
        Actor.bInverseKinematics,
        Actor.bRaymarching,
        Actor.bGlobalIllumination,
        Actor.bProceduralInstancing,
        Actor.bPBRTextures,
        Actor.bPlanarReflections,
        Actor.bEmissiveBloom,
        Actor.bVolumetricLight,
        Actor.bColorGrading
    };
    for (uint8 Index = 0; Index < UE_ARRAY_COUNT(Requested); ++Index) {
        if (!Requested[Index]) continue;
        webcity::WorldFeatureRequest R;
        R.actor_id = Actor.ActorId > 0 ? static_cast<uint64>(Actor.ActorId) : 0u;
        R.actor_class = static_cast<webcity::WorldActorClass>(Actor.ActorClass);
        R.feature = static_cast<webcity::WorldFeature>(Index);
        R.importance = Actor.Importance;
        R.distance_cm = Actor.DistanceToCameraCm;
        R.projected_size_permille = Actor.ProjectedSizePermille;
        R.visible = Actor.bVisible; R.on_screen = Actor.bOnScreen;
        R.gameplay_critical = Actor.bGameplayCritical; R.moving = Actor.bMoving;
        Out.push_back(R);
    }
}
}
struct FWorldSimulationQualitySubsystemImpl { webcity::WorldSimulationPolicy Policy; };

UWorldSimulationQualitySubsystem::UWorldSimulationQualitySubsystem() = default;
UWorldSimulationQualitySubsystem::~UWorldSimulationQualitySubsystem() = default;
void UWorldSimulationQualitySubsystem::Initialize(FSubsystemCollectionBase& Collection) {
    Super::Initialize(Collection); Runtime = MakeUnique<FWorldSimulationQualitySubsystemImpl>();
}
void UWorldSimulationQualitySubsystem::Deinitialize() {
    Runtime.Reset(); Super::Deinitialize();
}
FWorldSimulationQualityResult UWorldSimulationQualitySubsystem::EvaluateWorldSimulation(
    const TArray<FWorldSimulationActorInput>& Actors,
    const FWorldSimulationBudgetInput& Budget) const
{
    FWorldSimulationQualityResult Result;
    if (!Runtime) { Result.bConfigurationValid = false; return Result; }
    std::vector<webcity::WorldFeatureRequest> Requests;
    for (const FWorldSimulationActorInput& Actor : Actors) AddFeatureRequests(Actor, Requests);
    webcity::WorldSimulationBudget B;
    B.max_cost_units = Budget.MaxCostUnits;
    B.max_active_features = Budget.MaxActiveFeatures;
    B.quality_cap = static_cast<webcity::WorldQuality>(Budget.QualityCap);
    const auto Core = Runtime->Policy.evaluate(Requests, B);
    Result.bConfigurationValid = Core.configuration_valid;
    Result.EstimatedCostUnits = Core.estimated_cost_units;
    Result.ActiveFeatures = Core.active_features;
    Result.SkippedFeatures = Core.skipped_features;
    Result.Decisions.Reserve(static_cast<int32>(Core.decisions.size()));
    for (const auto& D : Core.decisions) {
        auto& Out = Result.Decisions.AddDefaulted_GetRef();
        Out.ActorId = static_cast<int64>(D.actor_id);
        Out.Feature = static_cast<EWorldSimulationFeature>(D.feature);
        Out.Quality = static_cast<EWorldSimulationQuality>(D.quality);
        Out.bEnabled = D.enabled; Out.EstimatedCostUnits = D.estimated_cost_units;
        Out.UpdateIntervalMs = D.update_interval_ms;
    }
    return Result;
}
