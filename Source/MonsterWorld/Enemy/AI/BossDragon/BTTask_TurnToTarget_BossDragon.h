// Fill out your copyright notice in the Description page of Project Settings.

#pragma once

#include "CoreMinimal.h"
#include "BehaviorTree/BTTaskNode.h"
#include "BTTask_TurnToTarget_BossDragon.generated.h"

/**
 * 
 */
UCLASS()
class MONSTERWORLD_API UBTTask_TurnToTarget_BossDragon : public UBTTaskNode
{
	GENERATED_BODY()
public:
	UBTTask_TurnToTarget_BossDragon();
protected:
	virtual EBTNodeResult::Type ExecuteTask(UBehaviorTreeComponent& OwnerComp, uint8* NodeMemory) override;
	virtual void TickTask(UBehaviorTreeComponent& OwnerComp, uint8* NodeMemory, float DeltaSeconds) override;
	virtual void OnTaskFinished(UBehaviorTreeComponent& OwnerComp, uint8* NodeMemory, EBTNodeResult::Type TaskResult) override;
protected:
	UPROPERTY(EditAnywhere, Category="AI")
	float TurnSpeed = 5.f;
};
