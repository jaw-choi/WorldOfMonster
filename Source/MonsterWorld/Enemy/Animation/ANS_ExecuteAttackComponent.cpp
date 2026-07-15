// Fill out your copyright notice in the Description page of Project Settings.


#include "Enemy/Animation/ANS_ExecuteAttackComponent.h"

#include "Enemy/Component/AC_BossDragonAttack.h"
#include "Enemy/Data/BossDragonAttackData.h"
#include "GameFramework/Character.h"

void UANS_ExecuteAttackComponent::NotifyBegin(USkeletalMeshComponent* MeshComp, UAnimSequenceBase* Animation,
	float TotalDuration, const FAnimNotifyEventReference& EventReference)
{
	Super::NotifyBegin(MeshComp, Animation, TotalDuration, EventReference);
	if (!MeshComp || !AttackDataTable || AttackRowName.IsNone()) return;
	
	ACharacter* BossDragon = Cast<ACharacter>(MeshComp->GetOwner());
	if (!BossDragon) return;
	
	//get attack info from the attack data table
	FString ContextStr = TEXT("Boss Attack ANS Context");
	FBossAttackData* RowData = AttackDataTable->FindRow<FBossAttackData>(AttackRowName, ContextStr);
	
	if (RowData && RowData->AttackComponentClass)
	{
		AttackComponent = NewObject<UAC_BossDragonAttack>(BossDragon, RowData->AttackComponentClass);
		if (AttackComponent)
		{
			AttackComponent->RegisterComponent();
			AttackComponent->StartAttack();
		}
	}
}

void UANS_ExecuteAttackComponent::NotifyTick(USkeletalMeshComponent* MeshComp, UAnimSequenceBase* Animation,
                                             float FrameDeltaTime, const FAnimNotifyEventReference& EventReference)
{
	Super::NotifyTick(MeshComp, Animation, FrameDeltaTime, EventReference);
}

void UANS_ExecuteAttackComponent::NotifyEnd(USkeletalMeshComponent* MeshComp, UAnimSequenceBase* Animation,
	const FAnimNotifyEventReference& EventReference)
{
	Super::NotifyEnd(MeshComp, Animation, EventReference);
	if (AttackComponent)
	{
		//AttackComponent->EndAttack();
		//AttackComponent->DestroyComponent();
		AttackComponent = nullptr;
	}
}
