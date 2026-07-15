// Fill out your copyright notice in the Description page of Project Settings.

#include "Enemy/AI/BTService_CheckHomeRange.h"
#include "BehaviorTree/BlackboardComponent.h"
#include "Enemy/AI/WOMAI.h"
#include "AIController.h"

UBTService_CheckHomeRange::UBTService_CheckHomeRange()
{
	NodeName = TEXT("CheckHomeRange");
	Interval = 0.5f;
	RandomDeviation = 0.1f;
}

void UBTService_CheckHomeRange::TickNode(
	UBehaviorTreeComponent& OwnerComp,
	uint8* NodeMemory,
	float DeltaSeconds)
{
	Super::TickNode(OwnerComp, NodeMemory, DeltaSeconds);

	UBlackboardComponent* BB = OwnerComp.GetBlackboardComponent();
	APawn* Pawn = OwnerComp.GetAIOwner()->GetPawn();
	if (!BB || !Pawn) return;

	// 타겟이 없으면 IS_IN_ATTACK_RANGE 정리 후 귀환 — Detect 서비스가 재감지 담당
	if (!BB->GetValueAsObject(BBKEY_TARGET))
	{
		BB->SetValueAsBool(BBKEY_IS_IN_ATTACK_RANGE, false);
		return;
	}

	// 타겟이 있지만 유효한 플레이어가 아닌 경우 (스테일 타겟 강제 초기화)
	APawn* TargetPawn = Cast<APawn>(BB->GetValueAsObject(BBKEY_TARGET));
	if (!TargetPawn || !TargetPawn->GetController() || !TargetPawn->GetController()->IsPlayerController())
	{
		BB->ClearValue(BBKEY_TARGET);
		BB->ClearValue(BBKEY_TARGETPOS);
		BB->SetValueAsBool(BBKEY_IS_IN_ATTACK_RANGE, false);
		return;
	}

	const FVector HomePos = BB->GetValueAsVector(BBKEY_HOMEPOS);
	const float DistToHome = FVector::Dist(Pawn->GetActorLocation(), HomePos);

	// Chase 중 HomeRange 벗어나면 target 초기화 → Patrol 브랜치로 귀환
	if (DistToHome > MaxChaseRange)
	{
		BB->ClearValue(BBKEY_TARGET);
		BB->ClearValue(BBKEY_TARGETPOS);
	}
}
