// Fill out your copyright notice in the Description page of Project Settings.


#include "Player/Animation/AN_WOMGuardHitEnd.h"

#include "Player/Character/SwordShield/WOMCharacterSS.h"

void UAN_WOMGuardHitEnd::Notify(USkeletalMeshComponent* MeshComp, UAnimSequenceBase* Animation,
                                const FAnimNotifyEventReference& EventReference)
{
	Super::Notify(MeshComp, Animation, EventReference);
	
	// MeshComp가 유효한지 확인
	if (!MeshComp) return;

	// Owner가 유효한지 확인 (에디터 프리뷰 환경 등에서 nullptr일 수 있음)
	AActor* Owner = MeshComp->GetOwner();
	if (!Owner) return;

	AWOMCharacterSS* SSCharacter = Cast<AWOMCharacterSS>(Owner);
	if (SSCharacter)
	{
		SSCharacter->GuardHitEnd();
	}
}
