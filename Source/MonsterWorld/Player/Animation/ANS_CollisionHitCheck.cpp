// Fill out your copyright notice in the Description page of Project Settings.


#include "Player/Animation/ANS_CollisionHitCheck.h"

#include "Player/Character/WOMPlayerCombatSystem.h"
#include "Player/Character/GreatSword/WOMCharacterGS.h"

void UANS_CollisionHitCheck::NotifyTick(USkeletalMeshComponent* MeshComp, UAnimSequenceBase* Animation,
                                        float FrameDeltaTime, const FAnimNotifyEventReference& EventReference)
{
	Super::NotifyTick(MeshComp, Animation, FrameDeltaTime, EventReference);

	// MeshComp가 유효한지 확인
	if (!MeshComp) return;

	// Owner가 유효한지 확인 (에디터 프리뷰 환경 등에서 nullptr일 수 있음)
	AActor* Owner = MeshComp->GetOwner();
	if (!Owner) return;
	
	UWOMPlayerCombatSystem* CombatSystem = Owner->FindComponentByClass<UWOMPlayerCombatSystem>();
	if (CombatSystem)
	{
		AttackProfile.DamageMultiplier = this->DamageMultiplier;
		
		AWOMCharacterGS* GSCharacter = Cast<AWOMCharacterGS>(Owner);
		if (GSCharacter)
		{
			AttackProfile.DamageMultiplier *= GSCharacter->GetDamageMultiplier();
		}
		CombatSystem->TriggerHitCheck(AttackProfile);
	}
}

void UANS_CollisionHitCheck::NotifyEnd(USkeletalMeshComponent* MeshComp, UAnimSequenceBase* Animation,
	const FAnimNotifyEventReference& EventReference)
{
	Super::NotifyEnd(MeshComp, Animation, EventReference);
	
	// MeshComp가 유효한지 확인
	if (!MeshComp) return;

	// Owner가 유효한지 확인 (에디터 프리뷰 환경 등에서 nullptr일 수 있음)
	AActor* Owner = MeshComp->GetOwner();
	if (!Owner) return;
	
	UWOMPlayerCombatSystem* CombatSystem = Owner->FindComponentByClass<UWOMPlayerCombatSystem>();
	if (CombatSystem)
	{
		CombatSystem->ResetHitActors();
	}
}
