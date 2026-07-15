// Fill out your copyright notice in the Description page of Project Settings.


#include "Enemy/AI/BTTask_Attack.h"
#include "Enemy/Interface/WOMEnemyAIInterface.h"
#include "AIController.h"
#include "BehaviorTree/BlackboardComponent.h"
#include "Enemy/AI/WOMAI.h"

UBTTask_Attack::UBTTask_Attack()
{
	// 노드 이름 설정.
	NodeName = TEXT("Attack");
}

EBTNodeResult::Type UBTTask_Attack::ExecuteTask(
	UBehaviorTreeComponent& OwnerComp,
	uint8* NodeMemory)
{
	EBTNodeResult::Type Result 
		= Super::ExecuteTask(OwnerComp, NodeMemory);

	// 구현하고 싶은 기능: 
	// Task에서 AI폰에 접근해서 공격하라고 명령 전달.
	APawn* ControllingPawn = OwnerComp.GetAIOwner()->GetPawn();
	if (!ControllingPawn)
	{
		return EBTNodeResult::Failed;
	}

	// 인터페이스로 형변환(다운 캐스팅..).
	IWOMEnemyAIInterface* AIPawn
		= Cast<IWOMEnemyAIInterface>(ControllingPawn);
	if (!AIPawn)
	{
		return EBTNodeResult::Failed;
	}
	
	OwnerComp.GetBlackboardComponent()->SetValueAsBool(BBKEY_IS_ATTACKING, true);
	//UE_LOG(LogTemp, Log, TEXT("[BTTask_Attack] 공격 시작: %s"), *ControllingPawn->GetName());

	// 캐릭터가 공격을 종료할 때 실행될 델리게이트.
	FAICharacterAttackFinished OnAttackFinished;

	UBehaviorTreeComponent* OwnerCompPtr = &OwnerComp;

	// 람다 함수를 델리게이트에 바인딩.
	OnAttackFinished.BindLambda(
		[this, OwnerCompPtr, ControllingPawn]()
		{
			GetWorld()->GetTimerManager().ClearTimer(AttackSafetyTimerHandle);
			OwnerCompPtr->GetBlackboardComponent()->SetValueAsBool(BBKEY_IS_ATTACKING, false);
			//UE_LOG(LogTemp, Log, TEXT("[BTTask_Attack] 공격 완료: %s"), *ControllingPawn->GetName());
			FinishLatentTask(*OwnerCompPtr, EBTNodeResult::Succeeded);
		}
	);

	// 캐릭터에 델리게이트 전달.
	AIPawn->SetAIAttackDelegate(OnAttackFinished);

	// AIPawn에 공격 명령 전달.
	AIPawn->AttackByAI();

	// 안전 타임아웃: 8초 내 완료 안 되면 강제 종료
	GetWorld()->GetTimerManager().SetTimer(
		AttackSafetyTimerHandle,
		[this, OwnerCompPtr]()
		{
			//UE_LOG(LogTemp, Warning, TEXT("[BTTask_Attack] 공격 타임아웃 → 강제 완료"));
			OwnerCompPtr->GetBlackboardComponent()->SetValueAsBool(BBKEY_IS_ATTACKING, false);
			FinishLatentTask(*OwnerCompPtr, EBTNodeResult::Succeeded);
		},
		8.0f,
		false
	);

	//!공격 명령 전달 후 곧바로 결과를 알 수 없음.
	//따라서 진행중 상태를 전달.
	return EBTNodeResult::InProgress;
}

EBTNodeResult::Type UBTTask_Attack::AbortTask(
	UBehaviorTreeComponent& OwnerComp,
	uint8* NodeMemory)
{
	GetWorld()->GetTimerManager().ClearTimer(AttackSafetyTimerHandle);

	OwnerComp.GetBlackboardComponent()->SetValueAsBool(BBKEY_IS_ATTACKING, false);

	IWOMEnemyAIInterface* AIPawn
		= Cast<IWOMEnemyAIInterface>(OwnerComp.GetAIOwner()->GetPawn());
	if (AIPawn)
	{
		AIPawn->SetAIAttackDelegate(FAICharacterAttackFinished());
	}
	return Super::AbortTask(OwnerComp, NodeMemory);
}