// Fill out your copyright notice in the Description page of Project Settings.

#pragma once

#include "CoreMinimal.h"
#include "Animation/AnimNotifies/AnimNotifyState.h"
#include "ANS_ChangeAnimSpeed.generated.h"

/**
 * 
 */
UCLASS()
class MONSTERWORLD_API UANS_ChangeAnimSpeed : public UAnimNotifyState
{
private:
	GENERATED_BODY()
public:
	virtual void NotifyBegin(USkeletalMeshComponent* MeshComp, UAnimSequenceBase* Animation,
		float TotalDuration) override;
	virtual void NotifyEnd(USkeletalMeshComponent* MeshComp, UAnimSequenceBase* Animation) override;
protected:
	UPROPERTY(EditAnywhere, BlueprintReadWrite, Category="Animation")
	float AnimSpeed = 1.f;
};
