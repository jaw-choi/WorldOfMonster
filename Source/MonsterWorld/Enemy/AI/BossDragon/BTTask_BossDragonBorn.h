// Fill out your copyright notice in the Description page of Project Settings.

#pragma once

#include "CoreMinimal.h"
#include "BehaviorTree/BTTaskNode.h"
#include "BTTask_BossDragonBorn.generated.h"

/**
 * 
 */
UCLASS()
class MONSTERWORLD_API UBTTask_BossDragonBorn : public UBTTaskNode
{
	GENERATED_BODY()
protected:
	virtual EBTNodeResult::Type ExecuteTask(UBehaviorTreeComponent& OwnerComp, uint8* NodeMemory) override;
	
	UFUNCTION()
	void OnBornMontageEnd(UAnimMontage* Montage, bool bInterrupted);
private:
	TWeakObjectPtr<UBehaviorTreeComponent> CachedBTC;
};
