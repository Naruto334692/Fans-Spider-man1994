#pragma once

#include "CoreMinimal.h"
#include "Components/ActorComponent.h"
#include "HeroCombatComponent.generated.h"

class AActor;
struct FHeroCombatRuntimeImpl;

UENUM(BlueprintType)
enum class EHeroCombatHitResult : uint8
{
    Ignored UMETA(DisplayName = "Ignored"),
    Started UMETA(DisplayName = "Combo Started"),
    Continued UMETA(DisplayName = "Combo Continued"),
    Finisher UMETA(DisplayName = "Combo Finisher")
};

DECLARE_DYNAMIC_MULTICAST_DELEGATE_TwoParams(FOnHeroComboChanged, int32, ComboCount, EHeroCombatHitResult, Result);
DECLARE_DYNAMIC_MULTICAST_DELEGATE(FOnHeroCounterWindowOpened);
DECLARE_DYNAMIC_MULTICAST_DELEGATE_TwoParams(FOnHeroTargetControlApplied, AActor*, Target, float, DurationSeconds);

/** Blueprint-facing adapter for the portable HeroCombatPolicy rules. */
UCLASS(ClassGroup=(Gameplay), meta=(BlueprintSpawnableComponent))
class WEBCITYCHRONICLES_API UHeroCombatComponent : public UActorComponent
{
    GENERATED_BODY()

public:
    UHeroCombatComponent();
    virtual ~UHeroCombatComponent() override;

    /** Call once when a player melee hit has actually connected. */
    UFUNCTION(BlueprintCallable, Category="Combat|Combo")
    EHeroCombatHitResult RegisterHeroHit();

    /** Call only after the dodge has successfully avoided an incoming attack. */
    UFUNCTION(BlueprintCallable, Category="Combat|Counter")
    void RegisterSuccessfulDodge();

    UFUNCTION(BlueprintPure, Category="Combat|Counter")
    bool CanCounter() const;

    /** Consumes the counter window so one dodge cannot trigger multiple counterattacks. */
    UFUNCTION(BlueprintCallable, Category="Combat|Counter")
    bool ConsumeCounterWindow();

    UFUNCTION(BlueprintCallable, Category="Combat|Web")
    void ApplyWebSnare(AActor* Target);

    UFUNCTION(BlueprintCallable, Category="Combat|Web")
    void ApplyStun(AActor* Target, float DurationSeconds);

    UFUNCTION(BlueprintPure, Category="Combat|Web")
    bool CanWebTakedown(AActor* Target) const;

    UFUNCTION(BlueprintPure, Category="Combat|Web")
    bool IsTargetSnared(AActor* Target) const;

    UFUNCTION(BlueprintPure, Category="Combat|Web")
    bool IsTargetStunned(AActor* Target) const;

    UFUNCTION(BlueprintCallable, Category="Combat|Combo")
    void ResetCombo();

    UPROPERTY(BlueprintAssignable, Category="Combat|Events")
    FOnHeroComboChanged OnComboChanged;

    UPROPERTY(BlueprintAssignable, Category="Combat|Events")
    FOnHeroCounterWindowOpened OnCounterWindowOpened;

    UPROPERTY(BlueprintAssignable, Category="Combat|Events")
    FOnHeroTargetControlApplied OnWebSnareApplied;

    UPROPERTY(BlueprintAssignable, Category="Combat|Events")
    FOnHeroTargetControlApplied OnStunApplied;

private:
    TUniquePtr<FHeroCombatRuntimeImpl> Runtime;
};
