// Fill out your copyright notice in the Description page of Project Settings.

#pragma once

#include "CoreMinimal.h"
#include "BehaviorTree/BTService.h"
#include "BTService_BossDragon_UpdateState.generated.h"

/**
 * 
 */
UCLASS()
class MONSTERWORLD_API UBTService_BossDragon_UpdateState : public UBTService
{
	GENERATED_BODY()
public:
	UBTService_BossDragon_UpdateState();
	
protected:
	virtual void TickNode(UBehaviorTreeComponent& OwnerComp, uint8* NodeMemory, float DeltaSeconds) override;
protected:
	UPROPERTY(EditDefaultsOnly, Category = "State")
	float CommenceAttackDistance = 1500.f;
};
