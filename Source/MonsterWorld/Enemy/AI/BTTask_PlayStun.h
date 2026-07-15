// Fill out your copyright notice in the Description page of Project Settings.

#pragma once

#include "CoreMinimal.h"
#include "BehaviorTree/BTTaskNode.h"
#include "BTTask_PlayStun.generated.h"

UCLASS()
class MONSTERWORLD_API UBTTask_PlayStun : public UBTTaskNode
{
	GENERATED_BODY()
public:
	UBTTask_PlayStun();

protected:
	virtual EBTNodeResult::Type ExecuteTask(
		UBehaviorTreeComponent& OwnerComp, uint8* NodeMemory) override;
};