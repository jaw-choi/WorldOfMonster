// Fill out your copyright notice in the Description page of Project Settings.

#pragma once

#include "CoreMinimal.h"
#include "Animation/AnimNotifies/AnimNotifyState.h"
#include "NiagaraSystem.h"
#include "ANS_SpawnFireProjectile.generated.h"

class UNiagaraComponent;

UCLASS()
class MONSTERWORLD_API UANS_SpawnFireProjectile : public UAnimNotifyState
{
	GENERATED_BODY()

public:
	virtual void NotifyBegin(USkeletalMeshComponent* MeshComp, UAnimSequenceBase* Animation,
		float TotalDuration, const FAnimNotifyEventReference& EventReference) override;
	virtual void NotifyTick(USkeletalMeshComponent* MeshComp, UAnimSequenceBase* Animation,
		float FrameDeltaTime, const FAnimNotifyEventReference& EventReference) override;
	virtual void NotifyEnd(USkeletalMeshComponent* MeshComp, UAnimSequenceBase* Animation,
		const FAnimNotifyEventReference& EventReference) override;

protected:
	UPROPERTY(EditAnywhere, Category = "Fire")
	FName StartSocketName = TEXT("MouthSocket");

	UPROPERTY(EditAnywhere, Category = "Fire")
	FName EndSocketName = TEXT("FireEndSocket");

	UPROPERTY(EditAnywhere, Category = "Fire")
	float Damage = 30.f;

	UPROPERTY(EditAnywhere, Category = "Fire")
	float Radius = 100.f;

	UPROPERTY(EditAnywhere, Category = "Fire")
	TObjectPtr<UNiagaraSystem> FireEffect;

private:
	// 여러 캐릭터가 동시에 사용할 경우를 대비해 MeshComp 기준으로 상태 관리
	TMap<USkeletalMeshComponent*, TWeakObjectPtr<UNiagaraComponent>> ActiveEffects;
	TMap<USkeletalMeshComponent*, TSet<AActor*>> HitActorsMap;
	TMap<USkeletalMeshComponent*, float> ElapsedMap;
	TMap<USkeletalMeshComponent*, float> DurationMap;
};
