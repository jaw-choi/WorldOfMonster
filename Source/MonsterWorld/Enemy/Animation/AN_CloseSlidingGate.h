// Fill out your copyright notice in the Description page of Project Settings.

#pragma once

#include "CoreMinimal.h"
#include "Animation/AnimNotifies/AnimNotify.h"
#include "AN_CloseSlidingGate.generated.h"

/**
 * 
 */
UCLASS()
class MONSTERWORLD_API UAN_CloseSlidingGate : public UAnimNotify
{
public:
	virtual void Notify(USkeletalMeshComponent* MeshComp, UAnimSequenceBase* Animation,
		const FAnimNotifyEventReference& EventReference) override;

private:
	GENERATED_BODY()
};
