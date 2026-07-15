// Fill out your copyright notice in the Description page of Project Settings.

#pragma once

#include "CoreMinimal.h"
#include "Animation/AnimNotifies/AnimNotify.h"
#include "AN_ScorpionPoisonAttack.generated.h"

UCLASS()
class MONSTERWORLD_API UAN_ScorpionPoisonAttack : public UAnimNotify
{
	GENERATED_BODY()

public:
	virtual void Notify(USkeletalMeshComponent* MeshComp, UAnimSequenceBase* Animation,
		const FAnimNotifyEventReference& EventReference) override;

protected:
	UPROPERTY(EditAnywhere, Category = "Poison")
	FName SocketName;

	UPROPERTY(EditAnywhere, Category = "Poison")
	float Radius = 200.f;

	UPROPERTY(EditAnywhere, Category = "Poison")
	float DamagePerTick = 5.f;

	UPROPERTY(EditAnywhere, Category = "Poison")
	float TickInterval = 1.f;

	UPROPERTY(EditAnywhere, Category = "Poison")
	float Lifetime = 5.f;
};
