// Fill out your copyright notice in the Description page of Project Settings.

#pragma once

#include "CoreMinimal.h"
#include "Animation/AnimNotifies/AnimNotify.h"
#include "NiagaraSystem.h"
#include "AN_SpawnFireProjectile.generated.h"

UCLASS()
class MONSTERWORLD_API UAN_SpawnFireProjectile : public UAnimNotify
{
	GENERATED_BODY()

public:
	virtual void Notify(USkeletalMeshComponent* MeshComp, UAnimSequenceBase* Animation,
		const FAnimNotifyEventReference& EventReference) override;

protected:
	UPROPERTY(EditAnywhere, Category = "Fire")
	FName MouthSocketName = TEXT("MouthSocket");

	UPROPERTY(EditAnywhere, Category = "Fire")
	float Radius = 300.f;

	UPROPERTY(EditAnywhere, Category = "Fire")
	float Damage = 30.f;

	UPROPERTY(EditAnywhere, Category = "Fire")
	TObjectPtr<UNiagaraSystem> FireEffect;
};
