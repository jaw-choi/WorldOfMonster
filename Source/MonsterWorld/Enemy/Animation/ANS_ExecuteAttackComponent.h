// Fill out your copyright notice in the Description page of Project Settings.

#pragma once

#include "CoreMinimal.h"
#include "Animation/AnimNotifies/AnimNotifyState.h"
#include "ANS_ExecuteAttackComponent.generated.h"

/**
 * 
 */
UCLASS()
class MONSTERWORLD_API UANS_ExecuteAttackComponent : public UAnimNotifyState
{
public:
	virtual void NotifyBegin(USkeletalMeshComponent* MeshComp, UAnimSequenceBase* Animation,
		float TotalDuration, const FAnimNotifyEventReference& EventReference) override;
	virtual void NotifyTick(USkeletalMeshComponent* MeshComp, UAnimSequenceBase* Animation,
		float FrameDeltaTime, const FAnimNotifyEventReference& EventReference) override;
	virtual void NotifyEnd(USkeletalMeshComponent* MeshComp, UAnimSequenceBase* Animation,
		const FAnimNotifyEventReference& EventReference) override;
private:
	GENERATED_BODY()
protected:
	UPROPERTY(EditAnywhere, BlueprintReadOnly, Category = "Attack Settings")
	UDataTable* AttackDataTable;
	UPROPERTY(EditAnywhere, BlueprintReadOnly, Category = "Attack Settings")
	FName AttackRowName;
	UPROPERTY()
	class UAC_BossDragonAttack* AttackComponent;
};
