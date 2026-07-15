// Fill out your copyright notice in the Description page of Project Settings.

#pragma once

#include "CoreMinimal.h"
#include "AIController.h"
#include "BehaviorTree/Blackboard/BlackboardKeyType.h"
#include "WOMScorpionAIController.generated.h"

/**
 * 
 */
UCLASS()
class MONSTERWORLD_API AWOMScorpionAIController : public AAIController
{
	GENERATED_BODY()
public:
	AWOMScorpionAIController();

	// AI 실행 함수.
	void RunAI();

	// AI 중단 함수.
	void StopAI();

protected:

	// 컨트롤러가 폰에 빙의했을 때 호출되는 함수.
	// BT/BB 애셋 설정 및 실행 처리.
	virtual void OnPossess(APawn* InPawn) override;
	
private:
	// 블랙보드 애셋.
	UPROPERTY()
	TObjectPtr<class UBlackboardData> BBAsset;

	// 비헤이비어 트리 애셋
	UPROPERTY()
	TObjectPtr<class UBehaviorTree> BTAsset;

	bool bCombatStarted = false;

	EBlackboardNotificationResult OnTargetChanged(const UBlackboardComponent& BB, FBlackboard::FKey Key);
	void OnCombatRoarComplete();
};
