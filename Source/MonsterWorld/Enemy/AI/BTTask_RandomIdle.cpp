// Fill out your copyright notice in the Description page of Project Settings.

#include "Enemy/AI/BTTask_RandomIdle.h"
#include "Enemy/Character/WOMToadMonster.h"
#include "AIController.h"

UBTTask_RandomIdle::UBTTask_RandomIdle()
{
	NodeName = TEXT("RandomIdle");
}

EBTNodeResult::Type UBTTask_RandomIdle::ExecuteTask(
	UBehaviorTreeComponent& OwnerComp, uint8* NodeMemory)
{
	Super::ExecuteTask(OwnerComp, NodeMemory);

	AWOMToadMonster* Toad = Cast<AWOMToadMonster>(OwnerComp.GetAIOwner()->GetPawn());
	if (!Toad) return EBTNodeResult::Failed;

	FAICharacterAttackFinished OnFinished;
	OnFinished.BindLambda([this, &OwnerComp]()
	{
		FinishLatentTask(OwnerComp, EBTNodeResult::Succeeded);
	});

	Toad->PlayRandomIdleByAI(OnFinished);
	return EBTNodeResult::InProgress;
}

EBTNodeResult::Type UBTTask_RandomIdle::AbortTask(
	UBehaviorTreeComponent& OwnerComp, uint8* NodeMemory)
{
	AWOMToadMonster* Toad = Cast<AWOMToadMonster>(OwnerComp.GetAIOwner()->GetPawn());
	if (Toad) Toad->CancelIdleByAI();
	return Super::AbortTask(OwnerComp, NodeMemory);
}