// Fill out your copyright notice in the Description page of Project Settings.


#include "Player/Animation/ANS_WOMParryCheck.h"

#include "Player/Character/WOMPlayerCombatSystem.h"

void UANS_WOMParryCheck::NotifyTick(USkeletalMeshComponent* MeshComp, UAnimSequenceBase* Animation,
                                    float FrameDeltaTime, const FAnimNotifyEventReference& EventReference)
{
	Super::NotifyTick(MeshComp, Animation, FrameDeltaTime, EventReference);

	Super::NotifyTick(MeshComp, Animation, FrameDeltaTime, EventReference);

	// MeshComp가 유효한지 확인
	if (!MeshComp) return;

	// Owner가 유효한지 확인 (에디터 프리뷰 환경 등에서 nullptr일 수 있음)
	AActor* Owner = MeshComp->GetOwner();
	if (!Owner) return;

	UWOMPlayerCombatSystem* CombatSystem = Owner->FindComponentByClass<UWOMPlayerCombatSystem>();
	if (CombatSystem)
	{
		CombatSystem->TriggerParryCheck();
	}
}
