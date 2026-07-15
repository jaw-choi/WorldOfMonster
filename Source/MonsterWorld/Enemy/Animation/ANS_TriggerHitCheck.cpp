// Fill out your copyright notice in the Description page of Project Settings.


#include "Enemy/Animation/ANS_TriggerHitCheck.h"

#include "Component/AC_CombatSystem.h"

void UANS_TriggerHitCheck::NotifyBegin(USkeletalMeshComponent* MeshComp, UAnimSequenceBase* Animation,
	float TotalDuration, const FAnimNotifyEventReference& EventReference)
{
	Super::NotifyBegin(MeshComp, Animation, TotalDuration, EventReference);

	AActor* Owner = MeshComp ? MeshComp->GetOwner() : nullptr;
	if (!Owner) return;

	if (UAC_CombatSystem* CombatSystem = Owner->FindComponentByClass<UAC_CombatSystem>())
	{
		CombatSystem->ClearHitActors();
	}
}

void UANS_TriggerHitCheck::NotifyTick(USkeletalMeshComponent* MeshComp, UAnimSequenceBase* Animation,
	float FrameDeltaTime, const FAnimNotifyEventReference& EventReference)
{
	Super::NotifyTick(MeshComp, Animation, FrameDeltaTime, EventReference);

	// 1. MeshComp가 유효한지 확인
	if (!MeshComp) return;

	// 2. Owner가 유효한지 확인 (에디터 프리뷰 환경 등에서 nullptr일 수 있음)
	AActor* Owner = MeshComp->GetOwner();
	if (!Owner) return;
	
	UAC_CombatSystem* CombatSystem = Owner->FindComponentByClass<UAC_CombatSystem>();
	if (CombatSystem)
	{
		CombatSystem->TriggerHitCheck(AttackProfile);
	}
}
