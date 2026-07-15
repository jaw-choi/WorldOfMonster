// Fill out your copyright notice in the Description page of Project Settings.

#include "Enemy/AI/BTTask_PlayDeath.h"
#include "Enemy/Interface/WOMEnemyAIInterface.h"
#include "BehaviorTree/BlackboardComponent.h"
#include "Enemy/AI/WOMAI.h"
#include "AIController.h"

UBTTask_PlayDeath::UBTTask_PlayDeath()
{
	NodeName = TEXT("PlayDeath");
}

EBTNodeResult::Type UBTTask_PlayDeath::ExecuteTask(
	UBehaviorTreeComponent& OwnerComp, uint8* NodeMemory)
{
	Super::ExecuteTask(OwnerComp, NodeMemory);

	IWOMEnemyAIInterface* Enemy = Cast<IWOMEnemyAIInterface>(OwnerComp.GetAIOwner()->GetPawn());
	if (!Enemy) return EBTNodeResult::Failed;

	FAICharacterAttackFinished OnFinished;
	OnFinished.BindLambda([&OwnerComp]()
	{
		OwnerComp.StopTree(EBTStopMode::Safe);
	});

	Enemy->PlayDeathByAI(OnFinished);
	return EBTNodeResult::InProgress;
}
