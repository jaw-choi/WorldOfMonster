// Fill out your copyright notice in the Description page of Project Settings.


#include "Enemy/AI/WOMToadAIController.h"
#include "BehaviorTree/BehaviorTreeComponent.h"
#include "BehaviorTree/BlackboardComponent.h"
#include "BehaviorTree/BlackboardData.h"
#include "BehaviorTree/BehaviorTree.h"
#include "BrainComponent.h"
#include "WOMAI.h"
#include "Enemy/Character/WOMToadMonster.h"
#include "Player/Character/WOMCharacterBase.h"
#include "Game/WOMGameInstance.h"
#include "Kismet/GameplayStatics.h"
#include "Sound/SoundBase.h"

AWOMToadAIController::AWOMToadAIController()
{
	// 사용할 블랙보드 애셋 로드.
	static ConstructorHelpers::FObjectFinder<UBlackboardData> BBAssetRef(
		TEXT("/Game/Monster/NormalMonster/MonsterToad/AI/BB_Enemy.BB_Enemy")
	);

	if (BBAssetRef.Succeeded())
	{
		BBAsset = BBAssetRef.Object;
	}

	static ConstructorHelpers::FObjectFinder<UBehaviorTree> BTAssetRef(
		TEXT("/Game/Monster/NormalMonster/MonsterToad/AI/BT_Enemy.BT_Enemy")
	);

	if (BTAssetRef.Succeeded())
	{
		BTAsset = BTAssetRef.Object;
	}
}

void AWOMToadAIController::RunAI()
{
	UBlackboardComponent* BlackboardPtr = Blackboard.Get();

	if (UseBlackboard(BBAsset, BlackboardPtr))
	{
		Blackboard->SetValueAsVector(BBKEY_HOMEPOS, GetPawn()->GetActorLocation());

		bool Result = RunBehaviorTree(BTAsset);
		ensureAlways(Result);

		FBlackboard::FKey TargetKeyID = Blackboard->GetKeyID(BBKEY_TARGET);
		Blackboard->RegisterObserver(TargetKeyID, this,
			FOnBlackboardChangeNotification::CreateUObject(this, &AWOMToadAIController::OnTargetChanged));
	}
}

EBlackboardNotificationResult AWOMToadAIController::OnTargetChanged(const UBlackboardComponent& BB, FBlackboard::FKey Key)
{
	if (bCombatStarted) return EBlackboardNotificationResult::RemoveObserver;

	AActor* Target = Cast<AActor>(BB.GetValueAsObject(BBKEY_TARGET));
	if (!Target) return EBlackboardNotificationResult::ContinueObserving;

	bCombatStarted = true;

	AWOMCharacterBase* PlayerChar = Cast<AWOMCharacterBase>(Target);
	if (PlayerChar)
	{
		PlayerChar->SetCombatMode(true);
	}

	AWOMToadMonster* Toad = Cast<AWOMToadMonster>(GetPawn());
	if (Toad)
	{
		const FVector Direction = (Target->GetActorLocation() - Toad->GetActorLocation()).GetSafeNormal2D();
		Toad->SetActorRotation(Direction.Rotation());

		if (BrainComponent) BrainComponent->PauseLogic(TEXT("CombatRoar"));
		Toad->PlayCombatRoar(FSimpleDelegate::CreateUObject(this, &AWOMToadAIController::OnCombatRoarComplete));
	}

	return EBlackboardNotificationResult::RemoveObserver;
}

void AWOMToadAIController::OnCombatRoarComplete()
{
	if (BrainComponent) BrainComponent->ResumeLogic(TEXT("CombatRoar"));

	USoundBase* BattleBGM = LoadObject<USoundBase>(nullptr, TEXT("/Game/Monster/Audio/Battele01.Battele01"));
	if (UWOMGameInstance* GI = Cast<UWOMGameInstance>(GetGameInstance()))
	{
		GI->PlayBGM(BattleBGM);
	}
}

void AWOMToadAIController::StopAI()
{
	UBehaviorTreeComponent* BTComponent
		= Cast<UBehaviorTreeComponent>(BrainComponent);

	if (BTComponent)
	{
		BTComponent->StopTree();
	}
}

void AWOMToadAIController::OnPossess(APawn* InPawn)
{
	Super::OnPossess(InPawn);

	AWOMToadMonster* Toad = Cast<AWOMToadMonster>(InPawn);
	if (Toad)
	{
		// 등장 애니메이션 완료 후 BT 시작
		Toad->PlaySpawnAnim(
			FSimpleDelegate::CreateUObject(this, &AWOMToadAIController::RunAI));
	}
	else
	{
		RunAI();
	}
}