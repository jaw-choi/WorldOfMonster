// Fill out your copyright notice in the Description page of Project Settings.

#pragma once

#include "CoreMinimal.h"
#include "BehaviorTree/BTService.h"
#include "BTService_CheckHomeRange.generated.h"

UCLASS()
class MONSTERWORLD_API UBTService_CheckHomeRange : public UBTService
{
	GENERATED_BODY()
public:
	UBTService_CheckHomeRange();

	// HomePos에서 이 거리 초과 시 타겟을 잃고 귀환
	UPROPERTY(EditAnywhere, Category = "AI")
	float MaxChaseRange = 2000.0f;

protected:
	virtual void TickNode(
		UBehaviorTreeComponent& OwnerComp,
		uint8* NodeMemory,
		float DeltaSeconds) override;
};
