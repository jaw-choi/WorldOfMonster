// Fill out your copyright notice in the Description page of Project Settings.

#pragma once

#include "CoreMinimal.h"
#include "BehaviorTree/BTTaskNode.h"
#include "BTTask_BossDragonAttack.generated.h"

class UAC_BossDragonAttack;
/**
 * 
 */
UCLASS()
class MONSTERWORLD_API UBTTask_BossDragonAttack : public UBTTaskNode
{
	GENERATED_BODY()
public:
	UBTTask_BossDragonAttack();
protected:
	virtual EBTNodeResult::Type ExecuteTask(UBehaviorTreeComponent& OwnerComp, uint8* NodeMemory) override;
	virtual void TickTask(UBehaviorTreeComponent& OwnerComp, uint8* NodeMemory, float DeltaSeconds) override;
protected:
	UFUNCTION()
	void OnAttackFinished(UAnimMontage* Montage, bool bInterrupted);
	void OnChargeComplete();
private:
	TWeakObjectPtr<UBehaviorTreeComponent> CachedBTC;
	FTimerHandle ChargeTimerHandle;
	
	UPROPERTY()
	UAC_BossDragonAttack* CurrentAttackComponent;
};
