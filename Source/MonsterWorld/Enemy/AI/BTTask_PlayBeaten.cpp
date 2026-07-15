// Fill out your copyright notice in the Description page of Project Settings.

#include "Enemy/AI/BTTask_PlayBeaten.h"
#include "Enemy/Interface/WOMEnemyAIInterface.h"
#include "BehaviorTree/BlackboardComponent.h"
#include "Enemy/AI/WOMAI.h"
#include "AIController.h"

UBTTask_PlayBeaten::UBTTask_PlayBeaten()
{
	NodeName = TEXT("PlayBeaten");
}

EBTNodeResult::Type UBTTask_PlayBeaten::ExecuteTask(
	UBehaviorTreeComponent& OwnerComp, uint8* NodeMemory)
{
	Super::ExecuteTask(OwnerComp, NodeMemory);

	IWOMEnemyAIInterface* AIPawn = Cast<IWOMEnemyAIInterface>(OwnerComp.GetAIOwner()->GetPawn());
	if (!AIPawn) return EBTNodeResult::Failed;

	FAICharacterAttackFinished OnFinished;
	OnFinished.BindLambda([this, &OwnerComp]()
	{
		OwnerComp.GetBlackboardComponent()->SetValueAsBool(BBKEY_IS_STUNNED, false);
		FinishLatentTask(OwnerComp, EBTNodeResult::Succeeded);
	});

	AIPawn->PlayBeatenByAI(bHeavyHit, OnFinished);
	return EBTNodeResult::InProgress;
}
