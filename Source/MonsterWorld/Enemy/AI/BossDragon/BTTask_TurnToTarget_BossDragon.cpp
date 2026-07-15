// Fill out your copyright notice in the Description page of Project Settings.


#include "Enemy/AI/BossDragon/BTTask_TurnToTarget_BossDragon.h"

#include "AIController.h"
#include "EditorReimportHandler.h"
#include "WOMBossDragonAI.h"
#include "BehaviorTree/BlackboardComponent.h"
#include "GameFramework/Character.h"
#include "GameFramework/CharacterMovementComponent.h"

UBTTask_TurnToTarget_BossDragon::UBTTask_TurnToTarget_BossDragon()
{
	bNotifyTick = true;
}

EBTNodeResult::Type UBTTask_TurnToTarget_BossDragon::ExecuteTask(UBehaviorTreeComponent& OwnerComp, uint8* NodeMemory)
{
	AAIController* AIController = OwnerComp.GetAIOwner();
	if (AIController)
	{
		//stop ai from auto-forcing rotation
		AIController->ClearFocus(EAIFocusPriority::Gameplay);
		if (ACharacter* Character = Cast<ACharacter>(AIController->GetPawn()))
		{
			Character->GetCharacterMovement()->bOrientRotationToMovement = false;
			Character->GetCharacterMovement()->bUseControllerDesiredRotation = false;
		}
		return EBTNodeResult::InProgress;
	}
	return EBTNodeResult::Failed;
}

void UBTTask_TurnToTarget_BossDragon::TickTask(UBehaviorTreeComponent& OwnerComp, uint8* NodeMemory, float DeltaSeconds)
{
	Super::TickTask(OwnerComp, NodeMemory, DeltaSeconds);
	
	AAIController* AIController = OwnerComp.GetAIOwner();
	APawn* ControllingPawn= AIController->GetPawn();
	if (!ControllingPawn) {
		FinishLatentTask(OwnerComp, EBTNodeResult::Failed);
		return;
	}

	APawn* TargetPawn = Cast<APawn>(OwnerComp.GetBlackboardComponent()->GetValueAsObject(BBKEY_TARGETPLAYER));
	if (!TargetPawn) {
		FinishLatentTask(OwnerComp, EBTNodeResult::Failed);
		return;
	}
	
	FVector LookVector = TargetPawn->GetActorLocation()	- ControllingPawn->GetActorLocation();
	LookVector.Z = 0.0f;

	if (LookVector.IsNearlyZero())
	{
		FinishLatentTask(OwnerComp, EBTNodeResult::Succeeded);
		return;
	}

	FRotator CurrentRot = ControllingPawn->GetActorRotation();
	// FRotator TargetRot = FRotationMatrix::MakeFromX(LookVector).Rotator();
	FRotator TargetRot = LookVector.Rotation();

	// Interpolate the Actor Rotation directly
	FRotator NewRot = FMath::RInterpTo(CurrentRot, TargetRot, DeltaSeconds, TurnSpeed);
	ControllingPawn->SetActorRotation(NewRot);

	// Calculate difference based on actual Actor Yaw
	float AngleDifference = FMath::Abs(FMath::FindDeltaAngleDegrees(CurrentRot.Yaw, TargetRot.Yaw));
	if (AngleDifference <= 10.f)
	{
		FinishLatentTask(OwnerComp, EBTNodeResult::Succeeded);
	}
}

void UBTTask_TurnToTarget_BossDragon::OnTaskFinished(UBehaviorTreeComponent& OwnerComp, uint8* NodeMemory,
	EBTNodeResult::Type TaskResult)
{
	//restore the dragon's normal movement behavior
	AAIController* AIController = OwnerComp.GetAIOwner();
	if (AIController)
	{
		if (ACharacter* Character = Cast<ACharacter>(AIController->GetPawn()))
		{
			//restore normal chase behavior
			Character->GetCharacterMovement()->bOrientRotationToMovement = true;
		}
	}
	Super::OnTaskFinished(OwnerComp, NodeMemory, TaskResult);
}
