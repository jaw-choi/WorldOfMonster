// Fill out your copyright notice in the Description page of Project Settings.


#include "Enemy/Animation/AN_MonsterDeath.h"

#include "Enemy/Character/WOMEnemyBase.h"

void UAN_MonsterDeath::Notify(USkeletalMeshComponent* MeshComp, UAnimSequenceBase* Animation,
                              const FAnimNotifyEventReference& EventReference)
{
	Super::Notify(MeshComp, Animation, EventReference);
	
	if (!MeshComp) return;
	
	AWOMEnemyBase* Enemy = Cast<AWOMEnemyBase>( MeshComp->GetOwner());
	if (Enemy)
	{
		Enemy->NotifyMonsterDeath();
	}
}
