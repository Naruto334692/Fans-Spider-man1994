#include "HeroCombatAnimationComponent.h"
#include "CombatPresentationPolicy.h"
#include "Animation/AnimInstance.h"
#include "Animation/AnimMontage.h"
#include "Components/SkeletalMeshComponent.h"
#include "GameFramework/Actor.h"

UHeroCombatAnimationComponent::UHeroCombatAnimationComponent() {
    PrimaryComponentTick.bCanEverTick = false;
}
void UHeroCombatAnimationComponent::BeginPlay() {
    Super::BeginPlay();
    BindCombatEvents();
}
void UHeroCombatAnimationComponent::EndPlay(const EEndPlayReason::Type EndPlayReason) {
    UnbindCombatEvents();
    Super::EndPlay(EndPlayReason);
}
void UHeroCombatAnimationComponent::BindCombatEvents() {
    if (BoundCombatComponent.IsValid() || !GetOwner()) return;
    UHeroCombatComponent* Combat = GetOwner()->FindComponentByClass<UHeroCombatComponent>();
    if (!Combat) return;
    BoundCombatComponent = Combat;
    Combat->OnComboChanged.AddUniqueDynamic(this, &UHeroCombatAnimationComponent::HandleComboChanged);
    Combat->OnHeroHitConnected.AddUniqueDynamic(this, &UHeroCombatAnimationComponent::HandleHeroHitConnected);
    Combat->OnCounterWindowOpened.AddUniqueDynamic(this, &UHeroCombatAnimationComponent::HandleCounterWindowOpened);
    Combat->OnCounterAttackStarted.AddUniqueDynamic(this, &UHeroCombatAnimationComponent::HandleCounterAttackStarted);
    Combat->OnWebTakedownStarted.AddUniqueDynamic(this, &UHeroCombatAnimationComponent::HandleWebTakedownStarted);
    Combat->OnWebSnareApplied.AddUniqueDynamic(this, &UHeroCombatAnimationComponent::HandleWebSnareApplied);
    Combat->OnStunApplied.AddUniqueDynamic(this, &UHeroCombatAnimationComponent::HandleStunApplied);
}
void UHeroCombatAnimationComponent::UnbindCombatEvents() {
    UHeroCombatComponent* Combat = BoundCombatComponent.Get();
    if (!Combat) return;
    Combat->OnComboChanged.RemoveDynamic(this, &UHeroCombatAnimationComponent::HandleComboChanged);
    Combat->OnHeroHitConnected.RemoveDynamic(this, &UHeroCombatAnimationComponent::HandleHeroHitConnected);
    Combat->OnCounterWindowOpened.RemoveDynamic(this, &UHeroCombatAnimationComponent::HandleCounterWindowOpened);
    Combat->OnCounterAttackStarted.RemoveDynamic(this, &UHeroCombatAnimationComponent::HandleCounterAttackStarted);
    Combat->OnWebTakedownStarted.RemoveDynamic(this, &UHeroCombatAnimationComponent::HandleWebTakedownStarted);
    Combat->OnWebSnareApplied.RemoveDynamic(this, &UHeroCombatAnimationComponent::HandleWebSnareApplied);
    Combat->OnStunApplied.RemoveDynamic(this, &UHeroCombatAnimationComponent::HandleStunApplied);
    BoundCombatComponent.Reset();
}
UAnimMontage* UHeroCombatAnimationComponent::SelectMontage(uint8 Cue, int32 ComboCount) const {
    using webcity::MontageCue;
    switch (static_cast<MontageCue>(Cue)) {
    case MontageCue::ComboStep:
        return ComboStepMontages.IsValidIndex(ComboCount - 1) ? ComboStepMontages[ComboCount - 1].Get() : nullptr;
    case MontageCue::ComboFinisher: return FinisherMontage.Get();
    case MontageCue::CounterReady: return CounterReadyMontage.Get();
    case MontageCue::CounterAttack: return CounterAttackMontage.Get();
    case MontageCue::HitReact: return HitReactMontage.Get();
    case MontageCue::CounterReact: return CounterVictimReactMontage.Get();
    case MontageCue::WebSnareReact: return WebSnareMontage.Get();
    case MontageCue::StunReact: return StunMontage.Get();
    case MontageCue::WebTakedownHero: return WebTakedownMontage.Get();
    case MontageCue::WebTakedownVictim: return WebTakedownVictimMontage.Get();
    default: return nullptr;
    }
}
bool UHeroCombatAnimationComponent::PlayMontageOnActor(AActor* Actor, UAnimMontage* Montage) const {
    if (!IsValid(Actor) || !IsValid(Montage)) return false;
    USkeletalMeshComponent* Mesh = Actor->FindComponentByClass<USkeletalMeshComponent>();
    UAnimInstance* AnimInstance = Mesh ? Mesh->GetAnimInstance() : nullptr;
    if (!AnimInstance) return false;
    if (bStopCurrentMontageBeforePlay) AnimInstance->Montage_Stop(0.12f);
    return AnimInstance->Montage_Play(Montage, 1.0f) > 0.0f;
}
void UHeroCombatAnimationComponent::EmitCue(ECombatPresentationCue Cue, int32 ComboCount,
                                             AActor* Target, float DurationSeconds, int32 Priority) {
    OnCombatPresentationCue.Broadcast(Cue, ComboCount, Target, DurationSeconds, Priority);
}
void UHeroCombatAnimationComponent::DispatchPresentation(uint8 Event, uint8 ComboCount,
                                                          AActor* Target, float DurationSeconds) {
    webcity::PresentationPlan Plan;
    if (!webcity::CombatPresentationPolicy::make_plan(
            static_cast<webcity::PresentationEvent>(Event), ComboCount, Plan)) return;
    if (Plan.hero_cue != webcity::MontageCue::None)
        PlayMontageOnActor(GetOwner(), SelectMontage(static_cast<uint8>(Plan.hero_cue), ComboCount));
    if (Plan.target_cue != webcity::MontageCue::None)
        PlayMontageOnActor(Target, SelectMontage(static_cast<uint8>(Plan.target_cue), ComboCount));

    ECombatPresentationCue PublicCue = ECombatPresentationCue::ComboStep;
    switch (static_cast<webcity::PresentationEvent>(Event)) {
    case webcity::PresentationEvent::ComboStep: PublicCue = ECombatPresentationCue::ComboStep; break;
    case webcity::PresentationEvent::ComboFinisher: PublicCue = ECombatPresentationCue::ComboFinisher; break;
    case webcity::PresentationEvent::CounterWindowOpened: PublicCue = ECombatPresentationCue::CounterReady; break;
    case webcity::PresentationEvent::CounterAttackStarted: PublicCue = ECombatPresentationCue::CounterAttack; break;
    case webcity::PresentationEvent::HeroHitConnected: PublicCue = ECombatPresentationCue::TargetHitReact; break;
    case webcity::PresentationEvent::WebSnareApplied: PublicCue = ECombatPresentationCue::WebSnare; break;
    case webcity::PresentationEvent::StunApplied: PublicCue = ECombatPresentationCue::Stun; break;
    case webcity::PresentationEvent::WebTakedownStarted: PublicCue = ECombatPresentationCue::WebTakedown; break;
    }
    EmitCue(PublicCue, ComboCount, Target, DurationSeconds, Plan.priority);
}
void UHeroCombatAnimationComponent::HandleComboChanged(int32 ComboCount, EHeroCombatHitResult Result) {
    if (Result == EHeroCombatHitResult::Ignored) return;
    const auto Event = Result == EHeroCombatHitResult::Finisher
        ? webcity::PresentationEvent::ComboFinisher : webcity::PresentationEvent::ComboStep;
    DispatchPresentation(static_cast<uint8>(Event), static_cast<uint8>(FMath::Clamp(ComboCount, 0, 255)), nullptr, 0.0f);
}
void UHeroCombatAnimationComponent::HandleHeroHitConnected(AActor* Target, EHeroCombatHitResult, int32 ComboCount) {
    DispatchPresentation(static_cast<uint8>(webcity::PresentationEvent::HeroHitConnected),
                         static_cast<uint8>(FMath::Clamp(ComboCount, 0, 255)), Target, 0.25f);
}
void UHeroCombatAnimationComponent::HandleCounterWindowOpened() {
    DispatchPresentation(static_cast<uint8>(webcity::PresentationEvent::CounterWindowOpened), 0, nullptr, 0.65f);
}
void UHeroCombatAnimationComponent::HandleCounterAttackStarted(AActor* Target, float DurationSeconds) {
    DispatchPresentation(static_cast<uint8>(webcity::PresentationEvent::CounterAttackStarted), 0, Target, DurationSeconds);
}
void UHeroCombatAnimationComponent::HandleWebTakedownStarted(AActor* Target, float DurationSeconds) {
    DispatchPresentation(static_cast<uint8>(webcity::PresentationEvent::WebTakedownStarted), 0, Target, DurationSeconds);
}
void UHeroCombatAnimationComponent::HandleWebSnareApplied(AActor* Target, float DurationSeconds) {
    DispatchPresentation(static_cast<uint8>(webcity::PresentationEvent::WebSnareApplied), 0, Target, DurationSeconds);
}
void UHeroCombatAnimationComponent::HandleStunApplied(AActor* Target, float DurationSeconds) {
    DispatchPresentation(static_cast<uint8>(webcity::PresentationEvent::StunApplied), 0, Target, DurationSeconds);
}
