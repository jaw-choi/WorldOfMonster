// Fill out your copyright notice in the Description page of Project Settings.

#pragma once

#include "CoreMinimal.h"
#include "BehaviorTree/BTTaskNode.h"
#include "BTTask_PlayBeaten.generated.h"

UCLASS()
class MONSTERWORLD_API UBTTask_PlayBeaten : public UBTTaskNode
{
	GENERATED_BODY()
public:
	UBTTask_PlayBeaten();

	// true = 강한 피격(HeavyFall), false = 가벼운 피격(Beaten1/2/3 랜덤)
	UPROPERTY(EditAnywhere, Category = "AI")
	bool bHeavyHit = false;

protected:
	virtual EBTNodeResult::Type ExecuteTask(
		UBehaviorTreeComponent& OwnerComp, uint8* NodeMemory) override;
};
