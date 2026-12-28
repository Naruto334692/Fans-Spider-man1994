#pragma once
#include "CoreMinimal.h"
#include "Animation/AnimNotifies/AnimNotifyState.h"
#include "HeroCombatComponent.h"
#include "HeroCombatHitWindowNotifyState.generated.h"

class USkeletalMeshComponent;
class UAnimSequenceBase;

UCLASS(meta=(DisplayName="Hero Combat Hit Window"))
class WEBCITYCHRONICLES_API UHeroCombatHitWindowNotifyState : public UAnimNotifyState {
    GENERATED_BODY()
public:
    virtual void NotifyBegin(USkeletalMeshComponent* MeshComp, UAnimSequenceBase* Animation,
        float TotalDuration, const FAnimNotifyEventReference& EventReference) override;
    virtual void NotifyEnd(USkeletalMeshComponent* MeshComp, UAnimSequenceBase* Animation,
        const FAnimNotifyEventReference& EventReference) override;
    virtual FString GetNotifyName_Implementation() const override;

    UPROPERTY(EditAnywhere, BlueprintReadWrite, Category="Combat|Hit Window")
    EHeroAttackType AttackType = EHeroAttackType::Light;
    UPROPERTY(EditAnywhere, BlueprintReadWrite, Category="Combat|Hit Window", meta=(ClampMin="0.1"))
    float BaseDamage = 10.0f;
    UPROPERTY(EditAnywhere, BlueprintReadWrite, Category="Combat|Hit Window", meta=(ClampMin="0.1"))
    float DamageMultiplier = 1.0f;
    UPROPERTY(EditAnywhere, BlueprintReadWrite, Category="Combat|Hit Window", meta=(ClampMin="1", ClampMax="32"))
    int32 MaxTargets = 1;
private:
    TMap<TWeakObjectPtr<USkeletalMeshComponent>, int32> ActiveWindows;
};
