#pragma once
#include "CoreMinimal.h"
#include "Components/ActorComponent.h"
#include "HeroCombatComponent.h"
#include "HeroCombatAnimationComponent.generated.h"

class AActor;
class UAnimMontage;
class UHeroCombatComponent;

UENUM(BlueprintType)
enum class ECombatPresentationCue : uint8 {
    ComboStep, ComboFinisher, CounterReady, CounterAttack,
    TargetHitReact, WebSnare, Stun, WebTakedown
};

DECLARE_DYNAMIC_MULTICAST_DELEGATE_FiveParams(
    FOnCombatPresentationCue,
    ECombatPresentationCue, Cue,
    int32, ComboCount,
    AActor*, Target,
    float, DurationSeconds,
    int32, Priority);

UCLASS(ClassGroup=(Gameplay), meta=(BlueprintSpawnableComponent))
class WEBCITYCHRONICLES_API UHeroCombatAnimationComponent : public UActorComponent {
    GENERATED_BODY()
public:
    UHeroCombatAnimationComponent();
    virtual void BeginPlay() override;
    virtual void EndPlay(const EEndPlayReason::Type EndPlayReason) override;

    UPROPERTY(EditDefaultsOnly, BlueprintReadOnly, Category="Combat|Animation")
    TArray<TObjectPtr<UAnimMontage>> ComboStepMontages;
    UPROPERTY(EditDefaultsOnly, BlueprintReadOnly, Category="Combat|Animation")
    TObjectPtr<UAnimMontage> FinisherMontage;
    UPROPERTY(EditDefaultsOnly, BlueprintReadOnly, Category="Combat|Animation")
    TObjectPtr<UAnimMontage> CounterReadyMontage;
    UPROPERTY(EditDefaultsOnly, BlueprintReadOnly, Category="Combat|Animation")
    TObjectPtr<UAnimMontage> CounterAttackMontage;
    UPROPERTY(EditDefaultsOnly, BlueprintReadOnly, Category="Combat|Animation")
    TObjectPtr<UAnimMontage> CounterVictimReactMontage;
    UPROPERTY(EditDefaultsOnly, BlueprintReadOnly, Category="Combat|Animation")
    TObjectPtr<UAnimMontage> HitReactMontage;
    UPROPERTY(EditDefaultsOnly, BlueprintReadOnly, Category="Combat|Animation")
    TObjectPtr<UAnimMontage> WebSnareMontage;
    UPROPERTY(EditDefaultsOnly, BlueprintReadOnly, Category="Combat|Animation")
    TObjectPtr<UAnimMontage> StunMontage;
    UPROPERTY(EditDefaultsOnly, BlueprintReadOnly, Category="Combat|Animation")
    TObjectPtr<UAnimMontage> WebTakedownMontage;
    UPROPERTY(EditDefaultsOnly, BlueprintReadOnly, Category="Combat|Animation")
    TObjectPtr<UAnimMontage> WebTakedownVictimMontage;

    UPROPERTY(EditAnywhere, BlueprintReadWrite, Category="Combat|Animation")
    bool bStopCurrentMontageBeforePlay = false;
    UPROPERTY(BlueprintAssignable, Category="Combat|Presentation")
    FOnCombatPresentationCue OnCombatPresentationCue;

private:
    TWeakObjectPtr<UHeroCombatComponent> BoundCombatComponent;
    void BindCombatEvents();
    void UnbindCombatEvents();
    void DispatchPresentation(uint8 Event, uint8 ComboCount, AActor* Target, float DurationSeconds);
    UAnimMontage* SelectMontage(uint8 Cue, int32 ComboCount) const;
    bool PlayMontageOnActor(AActor* Actor, UAnimMontage* Montage) const;
    void EmitCue(ECombatPresentationCue Cue, int32 ComboCount, AActor* Target, float DurationSeconds, int32 Priority);

    UFUNCTION() void HandleComboChanged(int32 ComboCount, EHeroCombatHitResult Result);
    UFUNCTION() void HandleHeroHitConnected(AActor* Target, EHeroCombatHitResult Result, int32 ComboCount);
    UFUNCTION() void HandleCounterWindowOpened();
    UFUNCTION() void HandleCounterAttackStarted(AActor* Target, float DurationSeconds);
    UFUNCTION() void HandleWebTakedownStarted(AActor* Target, float DurationSeconds);
    UFUNCTION() void HandleWebSnareApplied(AActor* Target, float DurationSeconds);
    UFUNCTION() void HandleStunApplied(AActor* Target, float DurationSeconds);
};
