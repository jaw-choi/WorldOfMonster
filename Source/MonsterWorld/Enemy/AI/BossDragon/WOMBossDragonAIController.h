// Fill out your copyright notice in the Description page of Project Settings.

#pragma once

#include "CoreMinimal.h"
#include "AIController.h"
#include "WOMBossDragonAIController.generated.h"

/**
 * 
 */
UCLASS()
class MONSTERWORLD_API AWOMBossDragonAIController : public AAIController
{
	GENERATED_BODY()
public:
	AWOMBossDragonAIController();
	void RunAI();
	void StopAI();
protected:
	virtual void OnPossess(APawn* InPawn) override;
	
protected:
	UPROPERTY()
	TObjectPtr<UBehaviorTree> BehaviorTree;
	
	UPROPERTY()
	TObjectPtr<UBlackboardData> BlackboardData;
};
