#pragma once

#include "CoreMinimal.h"
#include "Subsystems/WorldSubsystem.h"
#include "TerrainGenerationSubsystem.generated.h"

USTRUCT(BlueprintType)
struct FPoissonDiskSettings
{
    GENERATED_BODY()
    UPROPERTY(EditAnywhere, BlueprintReadWrite, Category="Terrain|Poisson Disk") float Width = 100.0f;
    UPROPERTY(EditAnywhere, BlueprintReadWrite, Category="Terrain|Poisson Disk") float Height = 100.0f;
    UPROPERTY(EditAnywhere, BlueprintReadWrite, Category="Terrain|Poisson Disk") float MinimumDistance = 5.0f;
    UPROPERTY(EditAnywhere, BlueprintReadWrite, Category="Terrain|Poisson Disk", meta=(ClampMin="1", ClampMax="256")) int32 AttemptsPerActivePoint = 30;
    UPROPERTY(EditAnywhere, BlueprintReadWrite, Category="Terrain|Poisson Disk", meta=(ClampMin="1", ClampMax="500000")) int32 MaximumSamples = 100000;
    UPROPERTY(EditAnywhere, BlueprintReadWrite, Category="Terrain|Poisson Disk") int64 Seed = 1;
};
USTRUCT(BlueprintType)
struct FPoissonDiskResult
{
    GENERATED_BODY()
    UPROPERTY(BlueprintReadOnly, Category="Terrain|Poisson Disk") TArray<FVector2D> Points;
    UPROPERTY(BlueprintReadOnly, Category="Terrain|Poisson Disk") bool bConfigurationValid = true;
};
USTRUCT(BlueprintType)
struct FHydraulicErosionSettings
{
    GENERATED_BODY()
    UPROPERTY(EditAnywhere, BlueprintReadWrite, Category="Terrain|Hydraulic Erosion", meta=(ClampMin="0", ClampMax="2000000")) int32 DropletCount = 4000;
    UPROPERTY(EditAnywhere, BlueprintReadWrite, Category="Terrain|Hydraulic Erosion", meta=(ClampMin="1", ClampMax="1000")) int32 MaximumLifetime = 40;
    UPROPERTY(EditAnywhere, BlueprintReadWrite, Category="Terrain|Hydraulic Erosion", meta=(ClampMin="0", ClampMax="32")) int32 ErosionRadius = 2;
    UPROPERTY(EditAnywhere, BlueprintReadWrite, Category="Terrain|Hydraulic Erosion") float Inertia = 0.05f;
    UPROPERTY(EditAnywhere, BlueprintReadWrite, Category="Terrain|Hydraulic Erosion") float SedimentCapacityFactor = 4.0f;
    UPROPERTY(EditAnywhere, BlueprintReadWrite, Category="Terrain|Hydraulic Erosion") float MinimumSlope = 0.01f;
    UPROPERTY(EditAnywhere, BlueprintReadWrite, Category="Terrain|Hydraulic Erosion") float DepositRate = 0.3f;
    UPROPERTY(EditAnywhere, BlueprintReadWrite, Category="Terrain|Hydraulic Erosion") float ErodeRate = 0.3f;
    UPROPERTY(EditAnywhere, BlueprintReadWrite, Category="Terrain|Hydraulic Erosion") float EvaporationRate = 0.015f;
    UPROPERTY(EditAnywhere, BlueprintReadWrite, Category="Terrain|Hydraulic Erosion") float Gravity = 4.0f;
    UPROPERTY(EditAnywhere, BlueprintReadWrite, Category="Terrain|Hydraulic Erosion") float InitialSpeed = 1.0f;
    UPROPERTY(EditAnywhere, BlueprintReadWrite, Category="Terrain|Hydraulic Erosion") float InitialWater = 1.0f;
    UPROPERTY(EditAnywhere, BlueprintReadWrite, Category="Terrain|Hydraulic Erosion") int64 Seed = 1;
};
USTRUCT(BlueprintType)
struct FHydraulicErosionResult
{
    GENERATED_BODY()
    UPROPERTY(BlueprintReadOnly, Category="Terrain|Hydraulic Erosion") TArray<float> Heights;
    UPROPERTY(BlueprintReadOnly, Category="Terrain|Hydraulic Erosion") double TotalEroded = 0.0;
    UPROPERTY(BlueprintReadOnly, Category="Terrain|Hydraulic Erosion") double TotalDeposited = 0.0;
    UPROPERTY(BlueprintReadOnly, Category="Terrain|Hydraulic Erosion") int32 DropletsProcessed = 0;
    UPROPERTY(BlueprintReadOnly, Category="Terrain|Hydraulic Erosion") bool bConfigurationValid = true;
};
USTRUCT(BlueprintType)
struct FMaterialPointParticle2D
{
    GENERATED_BODY()
    UPROPERTY(EditAnywhere, BlueprintReadWrite, Category="Physics|MPM") FVector2D Position = FVector2D::ZeroVector;
    UPROPERTY(EditAnywhere, BlueprintReadWrite, Category="Physics|MPM") FVector2D Velocity = FVector2D::ZeroVector;
    UPROPERTY(EditAnywhere, BlueprintReadWrite, Category="Physics|MPM") FVector4 Deformation = FVector4(1,0,0,1);
    UPROPERTY(EditAnywhere, BlueprintReadWrite, Category="Physics|MPM") FVector4 AffineVelocity = FVector4(0,0,0,0);
    UPROPERTY(EditAnywhere, BlueprintReadWrite, Category="Physics|MPM") float Mass = 1.0f;
    UPROPERTY(EditAnywhere, BlueprintReadWrite, Category="Physics|MPM") float Volume = 1.0f;
};
USTRUCT(BlueprintType)
struct FMaterialPointMethod2DSettings
{
    GENERATED_BODY()
    UPROPERTY(EditAnywhere, BlueprintReadWrite, Category="Physics|MPM", meta=(ClampMin="8", ClampMax="256")) int32 GridResolution = 64;
    UPROPERTY(EditAnywhere, BlueprintReadWrite, Category="Physics|MPM") float TimeStep = 0.0005f;
    UPROPERTY(EditAnywhere, BlueprintReadWrite, Category="Physics|MPM") FVector2D Gravity = FVector2D(0.0, -9.81);
    UPROPERTY(EditAnywhere, BlueprintReadWrite, Category="Physics|MPM") float LameLambda = 20.0f;
    UPROPERTY(EditAnywhere, BlueprintReadWrite, Category="Physics|MPM") float LameMu = 20.0f;
    UPROPERTY(EditAnywhere, BlueprintReadWrite, Category="Physics|MPM", meta=(ClampMin="1", ClampMax="200000")) int32 MaximumParticles = 100000;
};
USTRUCT(BlueprintType)
struct FMaterialPointMethod2DResult
{
    GENERATED_BODY()
    UPROPERTY(BlueprintReadOnly, Category="Physics|MPM") TArray<FMaterialPointParticle2D> Particles;
    UPROPERTY(BlueprintReadOnly, Category="Physics|MPM") bool bConfigurationValid = true;
};

/** Procedural/physics algorithms. Call in bounded tasks, never from Actor Tick. */
UCLASS()
class WEBCITYCHRONICLES_API UTerrainGenerationSubsystem : public UWorldSubsystem
{
    GENERATED_BODY()
public:
    UFUNCTION(BlueprintCallable, Category="Terrain|Generation")
    FPoissonDiskResult GeneratePoissonDiskSamples(const FPoissonDiskSettings& Settings) const;

    UFUNCTION(BlueprintCallable, Category="Terrain|Generation")
    FHydraulicErosionResult ApplyHydraulicErosion(
        const TArray<float>& Heightmap, int32 Width, int32 Height,
        const FHydraulicErosionSettings& Settings) const;

    UFUNCTION(BlueprintCallable, Category="Physics|MPM")
    FMaterialPointMethod2DResult StepMaterialPointMethod2D(
        const TArray<FMaterialPointParticle2D>& Particles,
        const FMaterialPointMethod2DSettings& Settings) const;
};
