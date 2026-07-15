// Fill out your copyright notice in the Description page of Project Settings.


#include "Enemy/AI/BossDragon/WOMBossDragonAIController.h"

#include "WOMBossDragonAI.h"
#include "BehaviorTree/BehaviorTreeComponent.h"
#include "BehaviorTree/BlackboardComponent.h"
#include "BehaviorTree/BlackboardData.h"
#include "BehaviorTree/BehaviorTree.h"
#include "Enemy/AI/BossDragon/WOMBossDragonAI.h"
#include "Enemy/Enum/MonsterEnums.h"

AWOMBossDragonAIController::AWOMBossDragonAIController()
{
	static ConstructorHelpers::FObjectFinder<UBlackboardData> BBAssetRef(
		TEXT("/Game/Monster/BossMonster/BossDragon/AI/BB_BossDragon.BB_BossDragon")
		);
	
	if (BBAssetRef.Succeeded())
	{
		BlackboardData = BBAssetRef.Object;
	}
	
	static ConstructorHelpers::FObjectFinder<UBehaviorTree> BTAssetRef(
		TEXT("/Game/Monster/BossMonster/BossDragon/AI/BT_BossDragon.BT_BossDragon")
		);
	
	if (BTAssetRef.Succeeded())
	{
		BehaviorTree = BTAssetRef.Object;
	}
}

void AWOMBossDragonAIController::RunAI()
{
	UBlackboardComponent* BlackboardComponent = Blackboard.Get();
	
	if (UseBlackboard(BlackboardData, BlackboardComponent))
	{
		Blackboard->SetValueAsEnum(BBKEY_BOSSDRAGONSTATE, static_cast<uint8>(EBossDragonState::Born));
	}
	
	bool bResult = RunBehaviorTree(BehaviorTree);
	
	ensureAlways(bResult);
}

void AWOMBossDragonAIController::StopAI()
{
	// 1. 브레인 컴포넌트(비헤이비어 트리)를 강제로 즉시 정지시킵니다.
    if (BrainComponent)
    {
        BrainComponent->Deactivate();
    }

    // 2. 만약 위 방법으로도 불안하다면 트리 컴포넌트에 강제 모드(Forced)를 날립니다.
    UBehaviorTreeComponent* BTComponent = Cast<UBehaviorTreeComponent>(BrainComponent);
    if (BTComponent)
    {
        // EBTStopMode::Forced를 주면 하위 태스크의 성공/실패 여부와 상관없이 즉시 트리를 파괴합니다.
        BTComponent->StopTree(EBTStopMode::Forced); 
    }

    // 3. AI의 현재 포커스(타겟 바라보기) 및 경로 이동 능력을 완전히 상실시킵니다.
    ClearFocus(EAIFocusPriority::Gameplay);
    StopMovement();
}

void AWOMBossDragonAIController::OnPossess(APawn* InPawn)
{
	Super::OnPossess(InPawn);
	RunAI();
}
