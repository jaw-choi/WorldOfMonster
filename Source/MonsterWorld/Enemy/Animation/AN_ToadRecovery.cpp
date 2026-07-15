// Fill out your copyright notice in the Description page of Project Settings.

#include "Enemy/Animation/AN_ToadRecovery.h"
#include "Enemy/Character/WOMToadMonster.h"

void UAN_ToadRecovery::Notify(USkeletalMeshComponent* MeshComp, UAnimSequenceBase* Animation,
	const FAnimNotifyEventReference& EventReference)
{
	Super::Notify(MeshComp, Animation, EventReference);

	AWOMToadMonster* Toad = Cast<AWOMToadMonster>(MeshComp->GetOwner());
	if (Toad)
	{
		Toad->SetIsOnGround(false);
		UE_LOG(LogTemp, Log, TEXT("[Parry] AN_ToadRecovery 발동 → bIsOnGround = false"));
	}
}
