#pragma once
#include "CoreMinimal.h"
#include "Components/ActorComponent.h"
#include "HeroCombatComponent.generated.h"

class AActor;
struct FHeroCombatRuntimeImpl;

UENUM(BlueprintType)
enum class EHeroCombatHitResult : uint8 {
    Ignored UMETA(DisplayName="Ignored"),
    Started UMETA(DisplayName="Combo Started"),
    Continued UMETA(DisplayName="Combo Continued"),
    Finisher UMETA(DisplayName="Combo Finisher")
};

UENUM(BlueprintType)
enum class EHeroAttackType : uint8 {
    Light UMETA(DisplayName="Light"),
    Heavy UMETA(DisplayName="Heavy"),
    Aerial UMETA(DisplayName="Aerial"),
    Web UMETA(DisplayName="Web")
};

UENUM(BlueprintType)
enum class EHeroAerialComboResult : uint8 {
    Ignored UMETA(DisplayName="Ignored"),
    Started UMETA(DisplayName="Started"),
    Continued UMETA(DisplayName="Continued"),
    Finisher UMETA(DisplayName="Finisher")
};

DECLARE_DYNAMIC_MULTICAST_DELEGATE_TwoParams(FOnHeroComboChanged, int32, ComboCount, EHeroCombatHitResult, Result);
DECLARE_DYNAMIC_MULTICAST_DELEGATE(FOnHeroCounterWindowOpened);
DECLARE_DYNAMIC_MULTICAST_DELEGATE_TwoParams(FOnHeroTargetControlApplied, AActor*, Target, float, DurationSeconds);
DECLARE_DYNAMIC_MULTICAST_DELEGATE_ThreeParams(FOnHeroHitConnected, AActor*, Target, EHeroCombatHitResult, Result, int32, ComboCount);
DECLARE_DYNAMIC_MULTICAST_DELEGATE_TwoParams(FOnHeroDamageApplied, AActor*, Target, float, AppliedDamage);
DECLARE_DYNAMIC_MULTICAST_DELEGATE_TwoParams(FOnHeroAerialComboChanged, int32, ComboStep, EHeroAerialComboResult, Result);

UCLASS(ClassGroup=(Gameplay), meta=(BlueprintSpawnableComponent))
class WEBCITYCHRONICLES_API UHeroCombatComponent : public UActorComponent {
    GENERATED_BODY()
public:
    UHeroCombatComponent();
    virtual ~UHeroCombatComponent() override;

    UFUNCTION(BlueprintCallable, Category="Combat|Combo")
    EHeroCombatHitResult RegisterHeroHit();
    UFUNCTION(BlueprintCallable, Category="Combat|Combo")
    EHeroCombatHitResult RegisterHeroHitAgainst(AActor* Target);
    UFUNCTION(BlueprintCallable, Category="Combat|Counter")
    void RegisterSuccessfulDodge();
    UFUNCTION(BlueprintPure, Category="Combat|Counter")
    bool CanCounter() const;
    UFUNCTION(BlueprintCallable, Category="Combat|Counter")
    bool ConsumeCounterWindow();
    UFUNCTION(BlueprintCallable, Category="Combat|Counter")
    bool TryBeginCounterAttack(AActor* Target);
    UFUNCTION(BlueprintCallable, Category="Combat|Web")
    void ApplyWebSnare(AActor* Target);
    UFUNCTION(BlueprintCallable, Category="Combat|Web")
    void ApplyStun(AActor* Target, float DurationSeconds);
    UFUNCTION(BlueprintPure, Category="Combat|Web")
    bool CanWebTakedown(AActor* Target) const;
    UFUNCTION(BlueprintCallable, Category="Combat|Web")
    bool TryBeginWebTakedown(AActor* Target);
    UFUNCTION(BlueprintPure, Category="Combat|Web")
    bool IsWebTakedownActive(AActor* Target) const;
    UFUNCTION(BlueprintPure, Category="Combat|Web")
    bool IsTargetSnared(AActor* Target) const;
    UFUNCTION(BlueprintPure, Category="Combat|Web")
    bool IsTargetStunned(AActor* Target) const;
    UFUNCTION(BlueprintCallable, Category="Combat|Combo")
    void ResetCombo();

    UFUNCTION(BlueprintCallable, Category="Combat|Hit Window")
    int32 BeginAttackHitWindow(EHeroAttackType AttackType, float BaseDamage, float DamageMultiplier, int32 MaxTargets = 1);
    UFUNCTION(BlueprintCallable, Category="Combat|Hit Window")
    void EndAttackHitWindow(int32 WindowId);
    UFUNCTION(BlueprintPure, Category="Combat|Hit Window")
    int32 GetActiveAttackHitWindowId() const;
    UFUNCTION(BlueprintCallable, Category="Combat|Hit Window")
    bool TryApplyHitInWindow(AActor* Target, int32 WindowId, float& OutAppliedDamage);
    UFUNCTION(BlueprintCallable, Category="Combat|Hit Window")
    bool TryApplyHitInActiveWindow(AActor* Target, float& OutAppliedDamage);

    UFUNCTION(BlueprintCallable, Category="Combat|Aerial Combo")
    bool BeginAerialCombo(int32 MaxSteps = 4, int32 ComboTimeoutMs = 1400, int32 MinIntervalMs = 100);
    UFUNCTION(BlueprintCallable, Category="Combat|Aerial Combo")
    void EndAerialCombo();
    UFUNCTION(BlueprintPure, Category="Combat|Aerial Combo")
    int32 GetAerialComboStep() const;
    UFUNCTION(BlueprintPure, Category="Combat|Aerial Combo")
    bool IsAerialComboActive() const;

    UPROPERTY(BlueprintAssignable, Category="Combat|Events")
    FOnHeroComboChanged OnComboChanged;
    UPROPERTY(BlueprintAssignable, Category="Combat|Events")
    FOnHeroHitConnected OnHeroHitConnected;
    UPROPERTY(BlueprintAssignable, Category="Combat|Events")
    FOnHeroCounterWindowOpened OnCounterWindowOpened;
    UPROPERTY(BlueprintAssignable, Category="Combat|Events")
    FOnHeroTargetControlApplied OnCounterAttackStarted;
    UPROPERTY(BlueprintAssignable, Category="Combat|Events")
    FOnHeroTargetControlApplied OnWebTakedownStarted;
    UPROPERTY(BlueprintAssignable, Category="Combat|Events")
    FOnHeroTargetControlApplied OnWebSnareApplied;
    UPROPERTY(BlueprintAssignable, Category="Combat|Events")
    FOnHeroTargetControlApplied OnStunApplied;
    UPROPERTY(BlueprintAssignable, Category="Combat|Events")
    FOnHeroDamageApplied OnHeroDamageApplied;
    UPROPERTY(BlueprintAssignable, Category="Combat|Events")
    FOnHeroAerialComboChanged OnAerialComboChanged;
private:
    TUniquePtr<FHeroCombatRuntimeImpl> Runtime;
};
