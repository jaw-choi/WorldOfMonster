// Fill out your copyright notice in the Description page of Project Settings.

#pragma once

#include "CoreMinimal.h"
#include "Animation/AnimNotifies/AnimNotify.h"
#include "AN_ScorpionAreaAttack.generated.h"

UCLASS()
class MONSTERWORLD_API UAN_ScorpionAreaAttack : public UAnimNotify
{
	GENERATED_BODY()

public:
	virtual void Notify(USkeletalMeshComponent* MeshComp, UAnimSequenceBase* Animation,
		const FAnimNotifyEventReference& EventReference) override;

protected:
	UPROPERTY(EditAnywhere, Category = "Combat")
	float Radius = 300.f;

	UPROPERTY(EditAnywhere, Category = "Combat")
	float Damage = 20.f;
};
