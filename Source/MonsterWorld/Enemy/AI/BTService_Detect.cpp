// Fill out your copyright notice in the Description page of Project Settings.

#include "Enemy/AI/BTService_Detect.h"
#include "AIController.h"
#include "Enemy/Interface/WOMEnemyAIInterface.h"
#include "BehaviorTree/BlackboardComponent.h"
#include "WOMAI.h"
#include "Engine/OverlapResult.h"
#include "DrawDebugHelpers.h"

#if ENABLE_DRAW_DEBUG
static bool GShowDetectDebug = false;
static FAutoConsoleCommand CmdToggleDetectDebug(
	TEXT("AI.ToggleDetectDebug"),
	TEXT("Toggle AI detect debug sphere"),
	FConsoleCommandDelegate::CreateLambda([]() { GShowDetectDebug = !GShowDetectDebug; })
);

static bool GShowPatrolDebug = false;
static FAutoConsoleCommand CmdTogglePatrolDebug(
	TEXT("AI.TogglePatrolDebug"),
	TEXT("Toggle AI patrol range debug sphere"),
	FConsoleCommandDelegate::CreateLambda([]() { GShowPatrolDebug = !GShowPatrolDebug; })
);

static bool GShowAttackDebug = false;
static FAutoConsoleCommand CmdToggleAttackDebug(
	TEXT("AI.ToggleAttackDebug"),
	TEXT("Toggle AI attack range debug sphere"),
	FConsoleCommandDelegate::CreateLambda([]() { GShowAttackDebug = !GShowAttackDebug; })
);
#endif

UBTService_Detect::UBTService_Detect()
{
	NodeName = TEXT("Detect");
	Interval = 1.0f;
}

void UBTService_Detect::TickNode(
	UBehaviorTreeComponent& OwnerComp,
	uint8* NodeMemory,
	float DeltaSeconds)
{
	Super::TickNode(OwnerComp, NodeMemory, DeltaSeconds);

	APawn* ControllingPawn = OwnerComp.GetAIOwner()->GetPawn();
	if (!ControllingPawn) return;

	UWorld* World = ControllingPawn->GetWorld();
	if (!World) return;

	IWOMEnemyAIInterface* AIPawn = Cast<IWOMEnemyAIInterface>(ControllingPawn);
	if (!AIPawn) return;

	UBlackboardComponent* BB = OwnerComp.GetBlackboardComponent();
	if (!BB) return;

	const float DetectRange = AIPawn->GetAIDetectRange();
#if ENABLE_DRAW_DEBUG
	if (GShowDetectDebug)
	{
		const bool bHasTarget = BB->GetValueAsObject(BBKEY_TARGET) != nullptr;
		//DrawDebugSphere(World, ControllingPawn->GetActorLocation(), DetectRange, 16,
		//	bHasTarget ? FColor::Green : FColor::Yellow, false, 1.1f);
	}
	if (GShowPatrolDebug)
	{
		const FVector HomePos = BB->GetValueAsVector(BBKEY_HOMEPOS);
		//DrawDebugSphere(World, HomePos, AIPawn->GetAIPatrolRadius(), 16,
		//	FColor::Cyan, false, 1.1f);
	}
	if (GShowAttackDebug)
	{
		//DrawDebugSphere(World, ControllingPawn->GetActorLocation(), AIPawn->GetAIAttackRange(), 16,
		//	FColor::Red, false, 1.1f);
	}
#endif

	FCollisionQueryParams Params(SCENE_QUERY_STAT(Detect), false, ControllingPawn);
	TArray<FOverlapResult> Results;

	bool bResult = World->OverlapMultiByChannel(
		Results,
		ControllingPawn->GetActorLocation(),
		FQuat::Identity,
		ECC_GameTraceChannel1,
		FCollisionShape::MakeSphere(DetectRange),
		Params
	);

	if (bResult)
	{
		for (const auto& OverlapResult : Results)
		{
			APawn* Pawn = Cast<APawn>(OverlapResult.GetActor());
			if (Pawn && Pawn->GetController() && Pawn->GetController()->IsPlayerController())
			{
				BB->SetValueAsObject(BBKEY_TARGET, Pawn);
				BB->SetValueAsVector(BBKEY_TARGETPOS, Pawn->GetActorLocation());
				BB->SetValueAsFloat(BBKEY_DISTANCE, ControllingPawn->GetDistanceTo(Pawn));
				return;
			}
		}
	}

	BB->SetValueAsObject(BBKEY_TARGET, nullptr);
	BB->SetValueAsVector(BBKEY_TARGETPOS, FVector::ZeroVector);
	BB->SetValueAsFloat(BBKEY_DISTANCE, 0.f);
}
