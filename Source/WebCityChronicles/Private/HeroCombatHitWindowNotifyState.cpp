#include "HeroCombatHitWindowNotifyState.h"
#include "HeroCombatComponent.h"
#include "Animation/AnimSequenceBase.h"
#include "Components/SkeletalMeshComponent.h"
#include "GameFramework/Actor.h"

void UHeroCombatHitWindowNotifyState::NotifyBegin(USkeletalMeshComponent* MeshComp,
    UAnimSequenceBase* Animation, float TotalDuration, const FAnimNotifyEventReference& EventReference) {
    Super::NotifyBegin(MeshComp, Animation, TotalDuration, EventReference);
    if (!IsValid(MeshComp) || !IsValid(MeshComp->GetOwner())) return;
    UHeroCombatComponent* Combat = MeshComp->GetOwner()->FindComponentByClass<UHeroCombatComponent>();
    if (!Combat) return;
    for (auto It = ActiveWindows.CreateIterator(); It; ++It) {
        if (!It.Key().IsValid()) It.RemoveCurrent();
    }
    const TWeakObjectPtr<USkeletalMeshComponent> Key(MeshComp);
    int32 PreviousId = 0;
    if (ActiveWindows.RemoveAndCopyValue(Key, PreviousId)) Combat->EndAttackHitWindow(PreviousId);
    const int32 WindowId = Combat->BeginAttackHitWindow(AttackType, BaseDamage, DamageMultiplier, MaxTargets);
    if (WindowId > 0) ActiveWindows.Add(Key, WindowId);
}

void UHeroCombatHitWindowNotifyState::NotifyEnd(USkeletalMeshComponent* MeshComp,
    UAnimSequenceBase* Animation, const FAnimNotifyEventReference& EventReference) {
    if (IsValid(MeshComp)) {
        int32 WindowId = 0;
        if (ActiveWindows.RemoveAndCopyValue(TWeakObjectPtr<USkeletalMeshComponent>(MeshComp), WindowId)) {
            if (IsValid(MeshComp->GetOwner())) {
                if (UHeroCombatComponent* Combat = MeshComp->GetOwner()->FindComponentByClass<UHeroCombatComponent>())
                    Combat->EndAttackHitWindow(WindowId);
            }
        }
    }
    Super::NotifyEnd(MeshComp, Animation, EventReference);
}

FString UHeroCombatHitWindowNotifyState::GetNotifyName_Implementation() const {
    return TEXT("Hero Combat Hit Window");
}
