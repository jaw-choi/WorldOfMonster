// Fill out your copyright notice in the Description page of Project Settings.

#pragma once

#include "CoreMinimal.h"
#include "Animation/AnimNotifies/AnimNotifyState.h"
#include "Common/CombatInfo.h"
#include "ANS_CollisionHitCheck.generated.h"

/**
 * 
 */
UCLASS()
class MONSTERWORLD_API UANS_CollisionHitCheck : public UAnimNotifyState
{
	GENERATED_BODY()
	
public:
	virtual void NotifyTick(
		USkeletalMeshComponent* MeshComp,
		UAnimSequenceBase* Animation,
		float FrameDeltaTime,
		const FAnimNotifyEventReference& EventReference) override;
	
	// Anim Notify State가 끝날 때 호출되는 함수
	virtual void NotifyEnd(
		USkeletalMeshComponent* MeshComp,
		UAnimSequenceBase* Animation,
		const FAnimNotifyEventReference& EventReference) override;
	
protected:
	UPROPERTY(EditAnywhere, BlueprintReadWrite, Category= "Combat")
	FAttackProfile AttackProfile;
	
	UPROPERTY(EditAnywhere,BlueprintReadWrite,Category="Combat",meta=(AllowPrivateAccess="true"))
	float DamageMultiplier = 1.0f;
};
