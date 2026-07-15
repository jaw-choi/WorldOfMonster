// Fill out your copyright notice in the Description page of Project Settings.


#include "Enemy/AI/BossDragon/BTService_BossDragon_UpdateState.h"

#include "AIController.h"
#include "BehaviorTree/BlackboardComponent.h"
#include "Enemy/AI/BossDragon/WOMBossDragonAI.h"
#include "Enemy/Animation/WOMEnemyAnimInstance.h"
#include "Enemy/Character/WOMBossDragon.h"

UBTService_BossDragon_UpdateState::UBTService_BossDragon_UpdateState()
{
}

void UBTService_BossDragon_UpdateState::TickNode(UBehaviorTreeComponent& OwnerComp, uint8* NodeMemory,
                                                 float DeltaSeconds)
{
	Super::TickNode(OwnerComp, NodeMemory, DeltaSeconds);
	
	AAIController* AIController = OwnerComp.GetAIOwner();
	if (!AIController)
	{
		OwnerComp.StopTree(EBTStopMode::Forced);
		return;
	}
	
	APawn* BossPawn = AIController->GetPawn();
	if (!BossPawn) return;
	
	AWOMBossDragon* BossDragon = Cast<AWOMBossDragon>(BossPawn);
	if (!BossDragon) return;
	
	EBossDragonState CurrentState = BossDragon->GetBossDragonState();

	if (CurrentState == EBossDragonState::Death)
	{
		AIController->StopMovement();
		OwnerComp.StopTree(EBTStopMode::Forced);
		return;
	}

	if (CurrentState == EBossDragonState::Combat)
		return;
	
	UBlackboardComponent* BBComp = OwnerComp.GetBlackboardComponent();
	if (!BBComp) return;
	
	AActor* TargetPlayer = Cast<AActor>(BBComp->GetValueAsObject(BBKEY_TARGETPLAYER));
	if (!TargetPlayer) return;
	
	float fDist = FVector::Dist(BossPawn->GetActorLocation(), TargetPlayer->GetActorLocation());
	BBComp->SetValueAsFloat(BBKEY_DISTTOTARGET, fDist);
	BBComp->SetValueAsVector(BBKEY_TARGETPOSITION, TargetPlayer->GetActorLocation());
	
	ACharacter* Character = Cast<ACharacter>(BossPawn);
	if (Character && Character->GetMesh())
	{
		UWOMEnemyAnimInstance* AnimInst = Cast<UWOMEnemyAnimInstance>(Character->GetMesh()->GetAnimInstance());
    
		// Check if the AnimInstance's target is ALREADY the TargetPlayer.
		// If it's the same address, don't do anything.
		if (AnimInst && AnimInst->GetTargetActor() != TargetPlayer)
		{
			AnimInst->SetTargetActor(TargetPlayer);
		}
	}
	
	EBossDragonState NewState = (fDist > CommenceAttackDistance) ? EBossDragonState::Chase : EBossDragonState::Combat;
	if (CurrentState != NewState)
	{
		BossDragon->SetBossDragonState(NewState);
	}
}
