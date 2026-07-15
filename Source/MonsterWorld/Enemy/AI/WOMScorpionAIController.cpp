// Fill out your copyright notice in the Description page of Project Settings.


#include "Enemy/AI/WOMScorpionAIController.h"
#include "BehaviorTree/BehaviorTreeComponent.h"
#include "BehaviorTree/BlackboardComponent.h"
#include "BehaviorTree/BlackboardData.h"
#include "BehaviorTree/BehaviorTree.h"
#include "WOMAI.h"
#include "Enemy/Character/WOMScorpionMonster.h"
#include "Player/Character/WOMCharacterBase.h"
#include "Game/WOMGameInstance.h"
#include "Sound/SoundBase.h"
#include "BrainComponent.h"

AWOMScorpionAIController::AWOMScorpionAIController()
{
	// 사용할 블랙보드 애셋 로드.
	static ConstructorHelpers::FObjectFinder<UBlackboardData> BBAssetRef(
		TEXT("/Game/Monster/BossMonster/MonsterScorpion/AI/BB_Enemy.BB_Enemy")
	);

	if (BBAssetRef.Succeeded())
	{
		BBAsset = BBAssetRef.Object;
	}

	static ConstructorHelpers::FObjectFinder<UBehaviorTree> BTAssetRef(
		TEXT("/Game/Monster/BossMonster/MonsterScorpion/AI/BT_Enemy.BT_Enemy")
	);

	if (BTAssetRef.Succeeded())
	{
		BTAsset = BTAssetRef.Object;
	}
}

void AWOMScorpionAIController::RunAI()
{
	UBlackboardComponent* BlackboardPtr = Blackboard.Get();

	if (UseBlackboard(BBAsset, BlackboardPtr))
	{
		Blackboard->SetValueAsVector(BBKEY_HOMEPOS, GetPawn()->GetActorLocation());

		bool Result = RunBehaviorTree(BTAsset);
		ensureAlways(Result);

		FBlackboard::FKey TargetKeyID = Blackboard->GetKeyID(BBKEY_TARGET);
		Blackboard->RegisterObserver(TargetKeyID, this,
			FOnBlackboardChangeNotification::CreateUObject(this, &AWOMScorpionAIController::OnTargetChanged));
	}
}

EBlackboardNotificationResult AWOMScorpionAIController::OnTargetChanged(const UBlackboardComponent& BB, FBlackboard::FKey Key)
{
	if (bCombatStarted) return EBlackboardNotificationResult::RemoveObserver;

	AActor* Target = Cast<AActor>(BB.GetValueAsObject(BBKEY_TARGET));
	if (!Target) return EBlackboardNotificationResult::ContinueObserving;

	bCombatStarted = true;
	//UE_LOG(LogTemp, Log, TEXT("[Scorpion] 플레이어 첫 감지 - Roar 시작"));

	// 플레이어에게 전투 모드 알림
	AWOMCharacterBase* PlayerChar = Cast<AWOMCharacterBase>(Target);
	if (PlayerChar)
	{
		PlayerChar->SetCombatMode(true);
	}

	AWOMScorpionMonster* Scorpion = Cast<AWOMScorpionMonster>(GetPawn());
	if (Scorpion)
	{
		const FVector Direction = (Target->GetActorLocation() - Scorpion->GetActorLocation()).GetSafeNormal2D();
		Scorpion->SetActorRotation(Direction.Rotation());

		if (BrainComponent) BrainComponent->PauseLogic(TEXT("CombatRoar"));
		Scorpion->PlayCombatRoar(FSimpleDelegate::CreateUObject(this, &AWOMScorpionAIController::OnCombatRoarComplete));
	}
	else
	{
		UE_LOG(LogTemp, Warning, TEXT("[Scorpion] GetPawn() Cast 실패"));
	}

	return EBlackboardNotificationResult::RemoveObserver;
}

void AWOMScorpionAIController::OnCombatRoarComplete()
{
	//UE_LOG(LogTemp, Log, TEXT("[Scorpion] Roar 완료 - BGM 재생 시도"));

	if (BrainComponent) BrainComponent->ResumeLogic(TEXT("CombatRoar"));

	USoundBase* BattleBGM = LoadObject<USoundBase>(nullptr, TEXT("/Game/Monster/Audio/BattleSound002.BattleSound002"));
	if (!BattleBGM)
	{
		UE_LOG(LogTemp, Error, TEXT("[Scorpion] BGM 로드 실패 - 경로 확인: /Game/Monster/Audio/Battele002.Battele002"));
		return;
	}

	if (UWOMGameInstance* GI = Cast<UWOMGameInstance>(GetGameInstance()))
	{
		GI->PlayBGM(BattleBGM);
		//UE_LOG(LogTemp, Log, TEXT("[Scorpion] BGM 재생 성공"));
	}
}

void AWOMScorpionAIController::StopAI()
{
	UBehaviorTreeComponent* BTComponent
		= Cast<UBehaviorTreeComponent>(BrainComponent);

	if (BTComponent)
	{
		BTComponent->StopTree();
	}
}

void AWOMScorpionAIController::OnPossess(APawn* InPawn)
{
	Super::OnPossess(InPawn);

	AWOMScorpionMonster* Scorpion = Cast<AWOMScorpionMonster>(InPawn);
	if (Scorpion)
	{
		Scorpion->PlaySpawnAnim(
			FSimpleDelegate::CreateUObject(this, &AWOMScorpionAIController::RunAI));
	}
	else
	{
		RunAI();
	}
}
