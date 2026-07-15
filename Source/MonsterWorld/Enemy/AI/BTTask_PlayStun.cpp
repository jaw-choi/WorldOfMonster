// Fill out your copyright notice in the Description page of Project Settings.

#include "Enemy/AI/BTTask_PlayStun.h"
#include "Enemy/Interface/WOMEnemyAIInterface.h"
#include "BehaviorTree/BlackboardComponent.h"
#include "Enemy/AI/WOMAI.h"
#include "AIController.h"

UBTTask_PlayStun::UBTTask_PlayStun()
{
	NodeName = TEXT("PlayStun");
}

EBTNodeResult::Type UBTTask_PlayStun::ExecuteTask(
	UBehaviorTreeComponent& OwnerComp, uint8* NodeMemory)
{
	Super::ExecuteTask(OwnerComp, NodeMemory);

	IWOMEnemyAIInterface* AIPawn = Cast<IWOMEnemyAIInterface>(OwnerComp.GetAIOwner()->GetPawn());
	if (!AIPawn) return EBTNodeResult::Failed;

	FAICharacterAttackFinished OnFinished;
	OnFinished.BindLambda([this, &OwnerComp]()
	{
		// IS_PARRIED=false: 스턴 애니 완료 → 패리 플래그 해제, BT 정상 복귀
		OwnerComp.GetBlackboardComponent()->SetValueAsBool(BBKEY_IS_PARRIED, false);
		//UE_LOG(LogTemp, Log, TEXT("[Parry] IS_PARRIED = false (BTTask_PlayStun 완료)"));
		FinishLatentTask(OwnerComp, EBTNodeResult::Succeeded);
	});

	AIPawn->PlayStunByAI(OnFinished);
	return EBTNodeResult::InProgress;
}