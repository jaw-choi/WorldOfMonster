// Fill out your copyright notice in the Description page of Project Settings.

#pragma once

#include "CoreMinimal.h"
#include "AIController.h"
#include "WOMChubbyDragonAIController.generated.h"

/**
 * 
 */
UCLASS()
class MONSTERWORLD_API AWOMChubbyDragonAIController : public AAIController
{
	GENERATED_BODY()
public:
	AWOMChubbyDragonAIController();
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
