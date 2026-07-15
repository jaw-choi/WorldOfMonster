// Fill out your copyright notice in the Description page of Project Settings.

#include "Enemy/Animation/AN_ScorpionRecovery.h"
#include "Enemy/Character/WOMScorpionMonster.h"

void UAN_ScorpionRecovery::Notify(USkeletalMeshComponent* MeshComp, UAnimSequenceBase* Animation,
	const FAnimNotifyEventReference& EventReference)
{
	Super::Notify(MeshComp, Animation, EventReference);

	AWOMScorpionMonster* Scorpion = Cast<AWOMScorpionMonster>(MeshComp->GetOwner());
	if (Scorpion)
	{
		Scorpion->SetIsOnGround(false);
		UE_LOG(LogTemp, Log, TEXT("[Parry] AN_ScorpionRecovery 발동 → bIsOnGround = false"));
	}
}
