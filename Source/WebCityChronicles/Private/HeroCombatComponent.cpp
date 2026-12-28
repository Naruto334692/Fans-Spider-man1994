#include "HeroCombatComponent.h"
#include "HeroCombatPolicy.h"
#include "CombatHitPolicy.h"
#include "AerialComboPolicy.h"
#include "HAL/PlatformTime.h"
#include "GameFramework/Actor.h"
#include "GameFramework/Character.h"
#include "GameFramework/CharacterMovementComponent.h"
#include "Kismet/GameplayStatics.h"
#include "GameFramework/DamageType.h"
#include <algorithm>
#include <cmath>
#include <unordered_map>
#include <utility>

struct FHeroCombatRuntimeImpl {
    webcity::HeroCombatPolicy Policy;
    webcity::CombatState HeroState;
    webcity::AerialComboState AerialCombo;
    TMap<TWeakObjectPtr<AActor>, webcity::CombatState> Targets;
    std::unordered_map<int32, webcity::AttackWindow> HitWindows;
    TArray<int32> WindowOrder;
    int32 NextWindowId{1};

    static uint64 NowMs() {
        const double Milliseconds = FPlatformTime::Seconds() * 1000.0;
        return Milliseconds > 0.0 ? static_cast<uint64>(Milliseconds) : 0;
    }
    webcity::CombatState* FindTarget(AActor* Target) {
        if (!IsValid(Target)) return nullptr;
        for (auto It = Targets.CreateIterator(); It; ++It) if (!It.Key().IsValid()) It.RemoveCurrent();
        return &Targets.FindOrAdd(TWeakObjectPtr<AActor>(Target));
    }
    const webcity::CombatState* FindTarget(const AActor* Target) const {
        if (!IsValid(Target)) return nullptr;
        return Targets.Find(TWeakObjectPtr<AActor>(const_cast<AActor*>(Target)));
    }
    int32 BeginWindow(EHeroAttackType Type, float BaseDamage, float Multiplier, int32 MaxTargets) {
        // One active damage window per hero avoids ambiguous attribution when two Montage traces overlap.
        for (auto& Entry : HitWindows) webcity::CombatHitPolicy::end_window(Entry.second);
        HitWindows.clear();
        WindowOrder.Reset();

        webcity::AttackType CoreType = webcity::AttackType::Light;
        switch (Type) {
            case EHeroAttackType::Light: CoreType = webcity::AttackType::Light; break;
            case EHeroAttackType::Heavy: CoreType = webcity::AttackType::Heavy; break;
            case EHeroAttackType::Aerial: CoreType = webcity::AttackType::Aerial; break;
            case EHeroAttackType::Web: CoreType = webcity::AttackType::Web; break;
            default: return 0;
        }
        int32 Candidate = 0;
        for (int32 Attempts = 0; Attempts < 1024; ++Attempts) {
            Candidate = NextWindowId;
            NextWindowId = (NextWindowId >= MAX_int32) ? 1 : NextWindowId + 1;
            if (Candidate > 0 && HitWindows.find(Candidate) == HitWindows.end()) break;
            Candidate = 0;
        }
        if (Candidate <= 0) return 0;
        webcity::AttackWindow Window;
        if (!webcity::CombatHitPolicy::begin_window(Window, static_cast<uint64>(Candidate), CoreType,
                BaseDamage, Multiplier, static_cast<uint32>(FMath::Max(MaxTargets, 0)))) return 0;
        HitWindows.emplace(Candidate, std::move(Window));
        WindowOrder.Add(Candidate);
        return Candidate;
    }
    void EndWindow(int32 Id) {
        auto It = HitWindows.find(Id);
        if (It != HitWindows.end()) {
            webcity::CombatHitPolicy::end_window(It->second);
            HitWindows.erase(It);
        }
        WindowOrder.Remove(Id);
    }
    int32 ActiveWindowId() const { return WindowOrder.Num() == 0 ? 0 : WindowOrder.Last(); }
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
int32 UHeroCombatComponent::BeginAttackHitWindow(EHeroAttackType AttackType, float BaseDamage,
                                                 float DamageMultiplier, int32 MaxTargets) {
    if (!Runtime || !GetOwner() || !GetOwner()->HasAuthority()) return 0;
    if (!FMath::IsFinite(BaseDamage) || !FMath::IsFinite(DamageMultiplier) ||
        BaseDamage <= 0.0f || BaseDamage > 10000.0f ||
        DamageMultiplier <= 0.0f || DamageMultiplier > 10.0f ||
        MaxTargets < 1 || MaxTargets > 32) return 0;
    return Runtime->BeginWindow(AttackType, BaseDamage, DamageMultiplier, MaxTargets);
}
void UHeroCombatComponent::EndAttackHitWindow(int32 WindowId) {
    if (Runtime && WindowId > 0) Runtime->EndWindow(WindowId);
}
int32 UHeroCombatComponent::GetActiveAttackHitWindowId() const {
    return Runtime ? Runtime->ActiveWindowId() : 0;
}
bool UHeroCombatComponent::TryApplyHitInWindow(AActor* Target, int32 WindowId, float& OutAppliedDamage) {
    OutAppliedDamage = 0.0f;
    if (!Runtime || !IsValid(Target) || Target == GetOwner() || !GetOwner() ||
        !GetOwner()->HasAuthority() || !Target->HasAuthority()) return false;
    auto It = Runtime->HitWindows.find(WindowId);
    if (WindowId <= 0 || It == Runtime->HitWindows.end()) return false;
    const auto Registration = webcity::CombatHitPolicy::register_target(It->second, Target->GetUniqueID());
    if (Registration != webcity::HitRegistration::Registered) return false;
    const float Damage = webcity::CombatHitPolicy::damage_for_window(It->second);
    if (Damage <= 0.0f) return false;
    const bool bAerialAttack = It->second.type == webcity::AttackType::Aerial;
    OutAppliedDamage = UGameplayStatics::ApplyDamage(Target, Damage, GetOwner()->GetInstigatorController(),
                                                      GetOwner(), UDamageType::StaticClass());
    if (OutAppliedDamage > 0.0f) {
        RegisterHeroHitAgainst(Target);
        if (bAerialAttack) {
            const ACharacter* Character = Cast<ACharacter>(GetOwner());
            const UCharacterMovementComponent* Movement = Character ? Character->GetCharacterMovement() : nullptr;
            const bool bAirborne = Movement && Movement->IsFalling();
            const webcity::AerialComboResult ComboResult = webcity::AerialComboPolicy::register_hit(
                Runtime->AerialCombo, FHeroCombatRuntimeImpl::NowMs(), bAirborne);
            EHeroAerialComboResult OutComboResult = EHeroAerialComboResult::Ignored;
            switch (ComboResult) {
                case webcity::AerialComboResult::Started: OutComboResult = EHeroAerialComboResult::Started; break;
                case webcity::AerialComboResult::Continued: OutComboResult = EHeroAerialComboResult::Continued; break;
                case webcity::AerialComboResult::Finisher: OutComboResult = EHeroAerialComboResult::Finisher; break;
                default: break;
            }
            if (OutComboResult != EHeroAerialComboResult::Ignored) {
                OnAerialComboChanged.Broadcast(static_cast<int32>(Runtime->AerialCombo.step), OutComboResult);
            }
        }
        OnHeroDamageApplied.Broadcast(Target, OutAppliedDamage);
        return true;
    }
    return false;
}
bool UHeroCombatComponent::TryApplyHitInActiveWindow(AActor* Target, float& OutAppliedDamage) {
    return TryApplyHitInWindow(Target, GetActiveAttackHitWindowId(), OutAppliedDamage);
}


bool UHeroCombatComponent::BeginAerialCombo(int32 MaxSteps, int32 ComboTimeoutMs, int32 MinIntervalMs) {
    if (!Runtime || !GetOwner() || !GetOwner()->HasAuthority() ||
        MaxSteps < 2 || MaxSteps > 8 || ComboTimeoutMs < 250 || ComboTimeoutMs > 5000 ||
        MinIntervalMs < 0 || MinIntervalMs > 1000 || MinIntervalMs >= ComboTimeoutMs) return false;
    const bool bStarted = webcity::AerialComboPolicy::begin(Runtime->AerialCombo,
        FHeroCombatRuntimeImpl::NowMs(), static_cast<uint32>(MaxSteps),
        static_cast<uint32>(ComboTimeoutMs), static_cast<uint32>(MinIntervalMs));
    if (bStarted) OnAerialComboChanged.Broadcast(0, EHeroAerialComboResult::Ignored);
    return bStarted;
}

void UHeroCombatComponent::EndAerialCombo() {
    if (!Runtime || (GetOwner() && !GetOwner()->HasAuthority())) return;
    webcity::AerialComboPolicy::end(Runtime->AerialCombo);
    OnAerialComboChanged.Broadcast(0, EHeroAerialComboResult::Ignored);
}

int32 UHeroCombatComponent::GetAerialComboStep() const {
    return Runtime ? static_cast<int32>(webcity::AerialComboPolicy::current_step(
        Runtime->AerialCombo, FHeroCombatRuntimeImpl::NowMs())) : 0;
}

bool UHeroCombatComponent::IsAerialComboActive() const {
    return Runtime && webcity::AerialComboPolicy::is_active(
        Runtime->AerialCombo, FHeroCombatRuntimeImpl::NowMs());
}
