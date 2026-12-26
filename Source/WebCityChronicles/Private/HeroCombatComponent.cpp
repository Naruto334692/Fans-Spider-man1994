#include "HeroCombatComponent.h"
#include "HeroCombatPolicy.h"
#include "HAL/PlatformTime.h"
#include "GameFramework/Actor.h"
#include <algorithm>
#include <cmath>

struct FHeroCombatRuntimeImpl {
    webcity::HeroCombatPolicy Policy;
    webcity::CombatState HeroState;
    TMap<TWeakObjectPtr<AActor>, webcity::CombatState> Targets;
    static uint64 NowMs() {
        const double Milliseconds = FPlatformTime::Seconds() * 1000.0;
        return Milliseconds > 0.0 ? static_cast<uint64>(Milliseconds) : 0;
    }
    webcity::CombatState* FindTarget(AActor* Target) {
        if (!IsValid(Target)) return nullptr;
        for (auto It = Targets.CreateIterator(); It; ++It) {
            if (!It.Key().IsValid()) It.RemoveCurrent();
        }
        return &Targets.FindOrAdd(TWeakObjectPtr<AActor>(Target));
    }
    const webcity::CombatState* FindTarget(const AActor* Target) const {
        if (!IsValid(Target)) return nullptr;
        return Targets.Find(TWeakObjectPtr<AActor>(const_cast<AActor*>(Target)));
    }
};

UHeroCombatComponent::UHeroCombatComponent() {
    PrimaryComponentTick.bCanEverTick = false;
    Runtime = MakeUnique<FHeroCombatRuntimeImpl>();
}
UHeroCombatComponent::~UHeroCombatComponent() = default;

EHeroCombatHitResult UHeroCombatComponent::RegisterHeroHit() {
    if (!Runtime) return EHeroCombatHitResult::Ignored;
    const auto Result = Runtime->Policy.register_hit(Runtime->HeroState, FHeroCombatRuntimeImpl::NowMs());
    EHeroCombatHitResult Out = EHeroCombatHitResult::Ignored;
    switch (Result) {
        case webcity::HitResult::Started: Out = EHeroCombatHitResult::Started; break;
        case webcity::HitResult::Continued: Out = EHeroCombatHitResult::Continued; break;
        case webcity::HitResult::Finisher: Out = EHeroCombatHitResult::Finisher; break;
        default: break;
    }
    OnComboChanged.Broadcast(Runtime->HeroState.combo, Out);
    return Out;
}

EHeroCombatHitResult UHeroCombatComponent::RegisterHeroHitAgainst(AActor* Target) {
    if (!IsValid(Target)) return EHeroCombatHitResult::Ignored;
    const EHeroCombatHitResult Result = RegisterHeroHit();
    if (Result != EHeroCombatHitResult::Ignored && Runtime)
        OnHeroHitConnected.Broadcast(Target, Result, Runtime->HeroState.combo);
    return Result;
}

void UHeroCombatComponent::RegisterSuccessfulDodge() {
    if (!Runtime) return;
    Runtime->Policy.register_dodge(Runtime->HeroState, FHeroCombatRuntimeImpl::NowMs());
    OnCounterWindowOpened.Broadcast();
}
bool UHeroCombatComponent::CanCounter() const {
    return Runtime && Runtime->Policy.can_counter(Runtime->HeroState, FHeroCombatRuntimeImpl::NowMs());
}
bool UHeroCombatComponent::ConsumeCounterWindow() {
    return Runtime && Runtime->Policy.consume_counter(Runtime->HeroState, FHeroCombatRuntimeImpl::NowMs());
}
bool UHeroCombatComponent::TryBeginCounterAttack(AActor* Target) {
    if (!Runtime || !IsValid(Target)) return false;
    if (!Runtime->Policy.consume_counter(Runtime->HeroState, FHeroCombatRuntimeImpl::NowMs())) return false;
    OnCounterAttackStarted.Broadcast(Target, 0.65f);
    return true;
}
void UHeroCombatComponent::ApplyWebSnare(AActor* Target) {
    if (!Runtime) return;
    auto* State = Runtime->FindTarget(Target);
    if (!State) return;
    Runtime->Policy.apply_web_snare(*State, FHeroCombatRuntimeImpl::NowMs());
    OnWebSnareApplied.Broadcast(Target, 1.8f);
}
void UHeroCombatComponent::ApplyStun(AActor* Target, float DurationSeconds) {
    if (!Runtime || !FMath::IsFinite(DurationSeconds) || DurationSeconds <= 0.0f) return;
    auto* State = Runtime->FindTarget(Target);
    if (!State) return;
    const double DurationMs = FMath::Clamp(static_cast<double>(DurationSeconds) * 1000.0, 1.0, 600000.0);
    Runtime->Policy.apply_stun(*State, FHeroCombatRuntimeImpl::NowMs(), static_cast<uint32>(DurationMs));
    OnStunApplied.Broadcast(Target, static_cast<float>(DurationMs / 1000.0));
}
bool UHeroCombatComponent::CanWebTakedown(AActor* Target) const {
    if (!Runtime) return false;
    const auto* State = Runtime->FindTarget(Target);
    return State && Runtime->Policy.can_web_takedown(*State, FHeroCombatRuntimeImpl::NowMs());
}
bool UHeroCombatComponent::TryBeginWebTakedown(AActor* Target) {
    if (!Runtime) return false;
    auto* State = Runtime->FindTarget(Target);
    if (!State || !Runtime->Policy.begin_web_takedown(*State, FHeroCombatRuntimeImpl::NowMs())) return false;
    OnWebTakedownStarted.Broadcast(Target, 1.2f);
    return true;
}
bool UHeroCombatComponent::IsWebTakedownActive(AActor* Target) const {
    if (!Runtime) return false;
    const auto* State = Runtime->FindTarget(Target);
    return State && Runtime->Policy.is_takedown_active(*State, FHeroCombatRuntimeImpl::NowMs());
}
bool UHeroCombatComponent::IsTargetSnared(AActor* Target) const {
    if (!Runtime) return false;
    const auto* State = Runtime->FindTarget(Target);
    return State && Runtime->Policy.is_snared(*State, FHeroCombatRuntimeImpl::NowMs());
}
bool UHeroCombatComponent::IsTargetStunned(AActor* Target) const {
    if (!Runtime) return false;
    const auto* State = Runtime->FindTarget(Target);
    return State && Runtime->Policy.is_stunned(*State, FHeroCombatRuntimeImpl::NowMs());
}
void UHeroCombatComponent::ResetCombo() {
    if (!Runtime) return;
    Runtime->HeroState.combo = 0;
    Runtime->HeroState.last_hit_ms = 0;
    OnComboChanged.Broadcast(0, EHeroCombatHitResult::Ignored);
}
