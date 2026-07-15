// Fill out your copyright notice in the Description page of Project Settings.


#include "Player/Animation/AN_FireArrow.h"

#include "Player/Character/Bow/WOMCharacterBow.h"

void UAN_FireArrow::Notify(
	USkeletalMeshComponent* MeshComp,
	UAnimSequenceBase* Animation,
	const FAnimNotifyEventReference& EventReference)
{
	Super::Notify(MeshComp, Animation, EventReference);
	
	
	if (!MeshComp) return;
	
	AActor* Owner = MeshComp->GetOwner();
	if (!Owner) return;
	
	AWOMCharacterBow* BowCharacter = Cast<AWOMCharacterBow>(Owner);
	if (BowCharacter)
	{
		BowCharacter->NotifyFireArrow3();
	}
}
