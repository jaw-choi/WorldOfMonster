// Fill out your copyright notice in the Description page of Project Settings.


#include "Enemy/AI/WOMChubbyDragonAIController.h"

#include "WOMAI.h"
#include "BehaviorTree/BlackboardData.h"
#include "BehaviorTree/BehaviorTree.h"
#include "BehaviorTree/BehaviorTreeComponent.h"
#include "BehaviorTree/BlackboardComponent.h"


AWOMChubbyDragonAIController::AWOMChubbyDragonAIController()
{
	static ConstructorHelpers::FObjectFinder<UBlackboardData> BBAssetRef(
		TEXT("/Game/Monster/Blueprint/ChubbyDragon/AI/BB_ChubbyDragon.BB_ChubbyDragon")
		);
	
	if (BBAssetRef.Succeeded())
	{
		BlackboardData = BBAssetRef.Object;
	}
	
	static ConstructorHelpers::FObjectFinder<UBehaviorTree> BTAssetRef(
		TEXT("/Game/Monster/Blueprint/ChubbyDragon/AI/BT_ChubbyDragon.BT_ChubbyDragon")
		);
	
	if (BTAssetRef.Succeeded())
	{
		BehaviorTree = BTAssetRef.Object;
	}
}

void AWOMChubbyDragonAIController::RunAI()
{
	UBlackboardComponent* BlackboardComponent = Blackboard.Get();
	
	if (UseBlackboard(BlackboardData, BlackboardComponent))
	{
		Blackboard->SetValueAsVector(BBKEY_HOMEPOS, GetPawn()->GetActorLocation());
	}
	
	bool bResult = RunBehaviorTree(BehaviorTree);
	
	ensureAlways(bResult);
}

void AWOMChubbyDragonAIController::StopAI()
{
	UBehaviorTreeComponent* BTComponent = Cast<UBehaviorTreeComponent>(BrainComponent);
	if (BTComponent)
	{
		BTComponent->StopTree();
	}
}

void AWOMChubbyDragonAIController::OnPossess(APawn* InPawn)
{
	Super::OnPossess(InPawn);
	
	RunAI();
}
