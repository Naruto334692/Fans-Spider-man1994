#pragma once

#include "CoreMinimal.h"
#include "Subsystems/WorldSubsystem.h"
#include "WorldSimulationQualitySubsystem.generated.h"

UENUM(BlueprintType)
enum class EWorldSimulationFeature : uint8
{
    InteriorMapping, Cloth, Skin, Grass, Hair, Asphalt, Clouds, Leaves, Flowers,
    Scales, EnemyQuality, Aerodynamics, BallPhysics, ActionPhysics,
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
    ColorGrading
};
UENUM(BlueprintType)
enum class EWorldSimulationQuality : uint8 { Off, Low, Medium, High, Ultra };
UENUM(BlueprintType)
enum class EWorldSimulationActorClass : uint8 {
    StaticWorld, Player, Enemy, Foliage, Weather, Vehicle, Ball, Prop
};

USTRUCT(BlueprintType)
struct FWorldSimulationActorInput
{
    GENERATED_BODY()
    UPROPERTY(EditAnywhere, BlueprintReadWrite, Category="World Simulation") int64 ActorId = 0;
    UPROPERTY(EditAnywhere, BlueprintReadWrite, Category="World Simulation") EWorldSimulationActorClass ActorClass = EWorldSimulationActorClass::Prop;
    UPROPERTY(EditAnywhere, BlueprintReadWrite, Category="World Simulation", meta=(ClampMin="0", ClampMax="100")) uint8 Importance = 50;
    UPROPERTY(EditAnywhere, BlueprintReadWrite, Category="World Simulation", meta=(ClampMin="0", ClampMax="65535")) uint16 DistanceToCameraCm = 0;
    UPROPERTY(EditAnywhere, BlueprintReadWrite, Category="World Simulation", meta=(ClampMin="0", ClampMax="1000")) uint16 ProjectedSizePermille = 500;
    UPROPERTY(EditAnywhere, BlueprintReadWrite, Category="World Simulation") bool bVisible = true;
    UPROPERTY(EditAnywhere, BlueprintReadWrite, Category="World Simulation") bool bOnScreen = true;
    UPROPERTY(EditAnywhere, BlueprintReadWrite, Category="World Simulation") bool bGameplayCritical = false;
    UPROPERTY(EditAnywhere, BlueprintReadWrite, Category="World Simulation") bool bMoving = false;

    UPROPERTY(EditAnywhere, BlueprintReadWrite, Category="World Simulation|Features") bool bInteriorMapping = false;
    UPROPERTY(EditAnywhere, BlueprintReadWrite, Category="World Simulation|Features") bool bCloth = false;
    UPROPERTY(EditAnywhere, BlueprintReadWrite, Category="World Simulation|Features") bool bSkin = false;
    UPROPERTY(EditAnywhere, BlueprintReadWrite, Category="World Simulation|Features") bool bGrass = false;
    UPROPERTY(EditAnywhere, BlueprintReadWrite, Category="World Simulation|Features") bool bHair = false;
    UPROPERTY(EditAnywhere, BlueprintReadWrite, Category="World Simulation|Features") bool bAsphalt = false;
    UPROPERTY(EditAnywhere, BlueprintReadWrite, Category="World Simulation|Features") bool bClouds = false;
    UPROPERTY(EditAnywhere, BlueprintReadWrite, Category="World Simulation|Features") bool bLeaves = false;
    UPROPERTY(EditAnywhere, BlueprintReadWrite, Category="World Simulation|Features") bool bFlowers = false;
    UPROPERTY(EditAnywhere, BlueprintReadWrite, Category="World Simulation|Features") bool bScales = false;
    UPROPERTY(EditAnywhere, BlueprintReadWrite, Category="World Simulation|Features") bool bEnemyQuality = false;
    UPROPERTY(EditAnywhere, BlueprintReadWrite, Category="World Simulation|Features") bool bAerodynamics = false;
    UPROPERTY(EditAnywhere, BlueprintReadWrite, Category="World Simulation|Features") bool bBallPhysics = false;
    UPROPERTY(EditAnywhere, BlueprintReadWrite, Category="World Simulation|Features") bool bActionPhysics = false;
    UPROPERTY(EditAnywhere, BlueprintReadWrite, Category="World Simulation|Features") bool bEnvironmentPhysics = false;
    UPROPERTY(EditAnywhere, BlueprintReadWrite, Category="World Simulation|Features") bool bScreenSpaceReflections = false;
    UPROPERTY(EditAnywhere, BlueprintReadWrite, Category="World Simulation|Features") bool bCubeShadowMaps = false;
    UPROPERTY(EditAnywhere, BlueprintReadWrite, Category="World Simulation|Features") bool bMaterialPointMethod = false;
    UPROPERTY(EditAnywhere, BlueprintReadWrite, Category="World Simulation|Features") bool bDepthOfField = false;
    UPROPERTY(EditAnywhere, BlueprintReadWrite, Category="World Simulation|Features") bool bHydraulicErosion = false;
    UPROPERTY(EditAnywhere, BlueprintReadWrite, Category="World Simulation|Features") bool bPoissonDiskSampling = false;
    UPROPERTY(EditAnywhere, BlueprintReadWrite, Category="World Simulation|Features") bool bGaitBlending = false;
    UPROPERTY(EditAnywhere, BlueprintReadWrite, Category="World Simulation|Features") bool bShellFur = false;
    UPROPERTY(EditAnywhere, BlueprintReadWrite, Category="World Simulation|Features") bool bSoftParticles = false;
    UPROPERTY(EditAnywhere, BlueprintReadWrite, Category="World Simulation|Features") bool bBehaviorTree = false;
    UPROPERTY(EditAnywhere, BlueprintReadWrite, Category="World Simulation|Features") bool bRigidBodies = false;
    UPROPERTY(EditAnywhere, BlueprintReadWrite, Category="World Simulation|Features") bool bVoronoiDestruction = false;
    UPROPERTY(EditAnywhere, BlueprintReadWrite, Category="World Simulation|Features") bool bSoftBodies = false;
    UPROPERTY(EditAnywhere, BlueprintReadWrite, Category="World Simulation|Features") bool bVerletIntegration = false;
    UPROPERTY(EditAnywhere, BlueprintReadWrite, Category="World Simulation|Features") bool bRagdoll = false;
    UPROPERTY(EditAnywhere, BlueprintReadWrite, Category="World Simulation|Features") bool bTimeDilation = false;
    UPROPERTY(EditAnywhere, BlueprintReadWrite, Category="World Simulation|Features") bool bProceduralTerrain = false;
    UPROPERTY(EditAnywhere, BlueprintReadWrite, Category="World Simulation|Features") bool bTriplanarTextures = false;
    UPROPERTY(EditAnywhere, BlueprintReadWrite, Category="World Simulation|Features") bool bGerstnerWaves = false;
    UPROPERTY(EditAnywhere, BlueprintReadWrite, Category="World Simulation|Features") bool bFresnelReflections = false;
    UPROPERTY(EditAnywhere, BlueprintReadWrite, Category="World Simulation|Features") bool bGpuParticles = false;
    UPROPERTY(EditAnywhere, BlueprintReadWrite, Category="World Simulation|Features") bool bAtmosphericScattering = false;
    UPROPERTY(EditAnywhere, BlueprintReadWrite, Category="World Simulation|Features") bool bSnowDeformation = false;
    UPROPERTY(EditAnywhere, BlueprintReadWrite, Category="World Simulation|Features") bool bSnowAccumulation = false;
    UPROPERTY(EditAnywhere, BlueprintReadWrite, Category="World Simulation|Features") bool bMicroHighlights = false;
    UPROPERTY(EditAnywhere, BlueprintReadWrite, Category="World Simulation|Features") bool bWindField = false;
    UPROPERTY(EditAnywhere, BlueprintReadWrite, Category="World Simulation|Features") bool bSuspension = false;
    UPROPERTY(EditAnywhere, BlueprintReadWrite, Category="World Simulation|Features") bool bAurora = false;
    UPROPERTY(EditAnywhere, BlueprintReadWrite, Category="World Simulation|Features") bool bHeightmap = false;
    UPROPERTY(EditAnywhere, BlueprintReadWrite, Category="World Simulation|Features") bool bTextureSplatting = false;
    UPROPERTY(EditAnywhere, BlueprintReadWrite, Category="World Simulation|Features") bool bImpostors = false;
    UPROPERTY(EditAnywhere, BlueprintReadWrite, Category="World Simulation|Features") bool bInverseKinematics = false;
    UPROPERTY(EditAnywhere, BlueprintReadWrite, Category="World Simulation|Features") bool bRaymarching = false;
    UPROPERTY(EditAnywhere, BlueprintReadWrite, Category="World Simulation|Features") bool bGlobalIllumination = false;
    UPROPERTY(EditAnywhere, BlueprintReadWrite, Category="World Simulation|Features") bool bProceduralInstancing = false;
    UPROPERTY(EditAnywhere, BlueprintReadWrite, Category="World Simulation|Features") bool bPBRTextures = false;
    UPROPERTY(EditAnywhere, BlueprintReadWrite, Category="World Simulation|Features") bool bPlanarReflections = false;
    UPROPERTY(EditAnywhere, BlueprintReadWrite, Category="World Simulation|Features") bool bEmissiveBloom = false;
    UPROPERTY(EditAnywhere, BlueprintReadWrite, Category="World Simulation|Features") bool bVolumetricLight = false;
    UPROPERTY(EditAnywhere, BlueprintReadWrite, Category="World Simulation|Features") bool bColorGrading = false;
};
USTRUCT(BlueprintType)
struct FWorldSimulationBudgetInput
{
    GENERATED_BODY()
    UPROPERTY(EditAnywhere, BlueprintReadWrite, Category="World Simulation", meta=(ClampMin="0")) uint32 MaxCostUnits = 320;
    UPROPERTY(EditAnywhere, BlueprintReadWrite, Category="World Simulation", meta=(ClampMin="0")) uint16 MaxActiveFeatures = 64;
    UPROPERTY(EditAnywhere, BlueprintReadWrite, Category="World Simulation") EWorldSimulationQuality QualityCap = EWorldSimulationQuality::High;
};
USTRUCT(BlueprintType)
struct FWorldSimulationFeatureDecision
{
    GENERATED_BODY()
    UPROPERTY(BlueprintReadOnly, Category="World Simulation") int64 ActorId = 0;
    UPROPERTY(BlueprintReadOnly, Category="World Simulation") EWorldSimulationFeature Feature = EWorldSimulationFeature::InteriorMapping;
    UPROPERTY(BlueprintReadOnly, Category="World Simulation") EWorldSimulationQuality Quality = EWorldSimulationQuality::Off;
    UPROPERTY(BlueprintReadOnly, Category="World Simulation") bool bEnabled = false;
    UPROPERTY(BlueprintReadOnly, Category="World Simulation") uint16 EstimatedCostUnits = 0;
    UPROPERTY(BlueprintReadOnly, Category="World Simulation") uint16 UpdateIntervalMs = 0;
};
USTRUCT(BlueprintType)
struct FWorldSimulationQualityResult
{
    GENERATED_BODY()
    UPROPERTY(BlueprintReadOnly, Category="World Simulation") TArray<FWorldSimulationFeatureDecision> Decisions;
    UPROPERTY(BlueprintReadOnly, Category="World Simulation") uint32 EstimatedCostUnits = 0;
    UPROPERTY(BlueprintReadOnly, Category="World Simulation") uint16 ActiveFeatures = 0;
    UPROPERTY(BlueprintReadOnly, Category="World Simulation") uint16 SkippedFeatures = 0;
    UPROPERTY(BlueprintReadOnly, Category="World Simulation") bool bConfigurationValid = true;
};

struct FWorldSimulationQualitySubsystemImpl;

/** Batch quality scheduler. Call from a quality/update manager, not every Actor Tick. */
UCLASS()
class WEBCITYCHRONICLES_API UWorldSimulationQualitySubsystem : public UWorldSubsystem
{
    GENERATED_BODY()
public:
    UWorldSimulationQualitySubsystem();
    virtual ~UWorldSimulationQualitySubsystem() override;
    virtual void Initialize(FSubsystemCollectionBase& Collection) override;
    virtual void Deinitialize() override;

    UFUNCTION(BlueprintCallable, Category="World Simulation|Quality")
    FWorldSimulationQualityResult EvaluateWorldSimulation(
        const TArray<FWorldSimulationActorInput>& Actors,
        const FWorldSimulationBudgetInput& Budget) const;
private:
    TUniquePtr<FWorldSimulationQualitySubsystemImpl> Runtime;
};
