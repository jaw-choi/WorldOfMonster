// Fill out your copyright notice in the Description page of Project Settings.


#include "Player/Character/WOMPlayerController.h"

#include "NiagaraValidationRule.h"
#include "WOMCharacterBase.h"
#include "Game/WOMGameInstance.h"
#include "Game/WOMGameMode.h"
#include "Player/UI/WOMHUDWidget.h"
#include "Player/UI/WOMWeaponUpgradeWidget.h"
#include "Player/UI/WOMQuestDialogWidget.h"
#include "Player/UI/WOMQuestWidget.h"
#include "Player/UI/WOMQuestClearrWidget.h"
#include "Player/UI/WOMDeadWidget.h"
#include "Player/UI/WOMTutorialWidget.h"
#include "GameFramework/GameModeBase.h"
#include "Kismet/GameplayStatics.h"
#include "UI/WOMSaveGame.h"
#include "Player/CharacterStat/WOMCharacterStatComponent.h"
#include "UI/WOMEndingWidget.h"

AWOMPlayerController::AWOMPlayerController()
{
	// 프로젝트에서 클래스 정보 가져오기
	static ConstructorHelpers::FClassFinder<UWOMHUDWidget> WOMHUDWidgetRef(
		TEXT("/Game/Player/UI/WBP_WOMHUD.WBP_WOMHUD_C")
	);

	if (WOMHUDWidgetRef.Succeeded())
	{
		WOMHUDWidgetClass = WOMHUDWidgetRef.Class;
	}

	static ConstructorHelpers::FClassFinder<UWOMWeaponUpgradeWidget> WOMWeaponUpgradeWidgetRef(
		TEXT("/Game/Player/UI/WBP_WeaponUpgrade.WBP_WeaponUpgrade_C")
	);

	if (WOMWeaponUpgradeWidgetRef.Succeeded())
	{
		WOMWeaponUpgradeWidgetClass = WOMWeaponUpgradeWidgetRef.Class;
	}

	static ConstructorHelpers::FClassFinder<UWOMQuestDialogWidget> WOMQuestDialogWidgetRef(
		TEXT("/Game/Player/UI/WBP_QuestDialog.WBP_QuestDialog_C")
	);

	if (WOMQuestDialogWidgetRef.Succeeded())
	{
		WOMQuestDialogWidgetClass = WOMQuestDialogWidgetRef.Class;
	}

	static ConstructorHelpers::FClassFinder<UWOMQuestWidget> WOMQuestWidgetRef(
		TEXT("/Game/Player/UI/WBP_Quest.WBP_Quest_C")
	);

	if (WOMQuestWidgetRef.Succeeded())
	{
		WOMQuestWidgetClass = WOMQuestWidgetRef.Class;
	}

	static ConstructorHelpers::FClassFinder<UWOMQuestClearrWidget> WOMQuestCompleteWidgetRef(
		TEXT("/Game/Player/UI/WBP_QuestComplete.WBP_QuestComplete_C")
	);

	if (WOMQuestCompleteWidgetRef.Succeeded())
	{
		WOMQuestCompleteWidgetClass = WOMQuestCompleteWidgetRef.Class;
	}

	static ConstructorHelpers::FClassFinder<UWOMDeadWidget> WOMDeadWidgetClassRef(
		TEXT("/Game/Player/UI/WBP_Dead.WBP_Dead_C")
	);

	if (WOMDeadWidgetClassRef.Succeeded())
	{
		WOMDeadWidgetClass = WOMDeadWidgetClassRef.Class;
	}

	static ConstructorHelpers::FClassFinder<UUserWidget> WOMTutorialWidgetRef(
		TEXT("/Game/Player/UI/WBP_Tutorial.WBP_Tutorial_C")
	);

	if (WOMTutorialWidgetRef.Succeeded())
	{
		WOMTutorialWidgetClass = WOMTutorialWidgetRef.Class;
	}
	
	static ConstructorHelpers::FClassFinder<UWOMEndingWidget> EndingWidgetClassRef(
		TEXT("/Game/WorldOfMonster/UI/WBP_WOMEnding.WBP_WOMEnding_C")
	);
	
	if (EndingWidgetClassRef.Succeeded())
	{
		EndingWidgetClass = EndingWidgetClassRef.Class;
	}
}

void AWOMPlayerController::ToggleWeaponUpgrade(AWOMCharacterBase* PlayerCharacter)
{
	if (!WOMWeaponUpgradeWidget)
	{
		if (!WOMWeaponUpgradeWidgetClass)
		{
			UE_LOG(LogTemp, Warning, TEXT("Weapon Widget Ref is Null"));
			return;
		}
		// 인스턴스가 없다면 1회 생성		
		WOMWeaponUpgradeWidget = CreateWidget<UWOMWeaponUpgradeWidget>(this, WOMWeaponUpgradeWidgetClass);
	}

	// 현재 뷰포트에서 보이면 메뉴 끄기
	if (WOMWeaponUpgradeWidget->IsInViewport())
	{
		WOMWeaponUpgradeWidget->MenuClose();
	}
	// 현재 뷰포트에 없다면 메뉴 키기
	else
	{
		WOMWeaponUpgradeWidget->MenuOpen(PlayerCharacter);
	}
}

void AWOMPlayerController::QuestDialogStart(AWOMCharacterBase* PlayerCharacter)
{
	if (!WOMQuestDialogWidget)
	{
		if (!WOMQuestDialogWidgetClass)
		{
			UE_LOG(LogTemp, Warning, TEXT("QuestDialog Widget Ref is Null"));
			return;
		}
		// 인스턴스가 없다면 1회 생성		
		WOMQuestDialogWidget = CreateWidget<UWOMQuestDialogWidget>(this, WOMQuestDialogWidgetClass);
	}

	WOMQuestDialogWidget->MenuOpen(PlayerCharacter);
}

void AWOMPlayerController::QuestStart(AWOMCharacterBase* PlayerCharacter)
{
	if (!WOMQuestWidget)
	{
		if (!WOMQuestWidgetClass)
		{
			UE_LOG(LogTemp, Warning, TEXT("Quest Widget Ref is Null"));
			return;
		}
		WOMQuestWidget = CreateWidget<UWOMQuestWidget>(this, WOMQuestWidgetClass);
	}
	WOMQuestWidget->QuestOpen(PlayerCharacter);
}


void AWOMPlayerController::QuestComplete(AWOMCharacterBase* PlayerCharacter)
{
	if (!WOMQuestCompleteWidget)
	{
		if (!WOMQuestCompleteWidgetClass)
		{
			UE_LOG(LogTemp, Warning, TEXT("Quest Widget Ref is Null"));
			return;
		}
		WOMQuestCompleteWidget = CreateWidget<UWOMQuestClearrWidget>(this, WOMQuestCompleteWidgetClass);
	}
	//UE_LOG(LogTemp, Warning, TEXT("Quest Complete play"));
	WOMQuestCompleteWidget->QuestOpen(PlayerCharacter);
}

void AWOMPlayerController::UpdateQuestProcess()
{
	WOMHUDWidget->UpdateQuestProcess();
}

void AWOMPlayerController::UpdateQuestSuccess()
{
	WOMHUDWidget->UpdateQuestSuccess();
}

void AWOMPlayerController::QuestProcessOn(AWOMCharacterBase* PlayerCharacter)
{
	WOMHUDWidget->QuestProcessingOn(PlayerCharacter);
}

void AWOMPlayerController::QuestProcessOff()
{
	WOMHUDWidget->QuestProcessingOff();
}

void AWOMPlayerController::SetEnding()
{
	UUserWidget* Widget = CreateWidget<UWOMEndingWidget>(this, EndingWidgetClass);
	if (Widget)
	{
		Widget->AddToViewport();
	}
}

void AWOMPlayerController::PlayerDeadUIProcess()
{
	// 캐릭터에 대한 모든 입력을 차단
	DisableInput(this);

	// 사운드 재생
	// HUD 끄기
	WOMHUDWidget->RemoveFromParent();

	// UI 키기
	WOMDeadWidget = CreateWidget<UWOMDeadWidget>(this, WOMDeadWidgetClass);
	if (!WOMDeadWidget)
	{
		UE_LOG(LogTemp, Warning, TEXT("WOMDeadWidget is NULL"));
		return;
	}
	WOMDeadWidget->AddToViewport();

	// UI 입력모드 전환
	FInputModeUIOnly InputMode;

	// 포커스를 줄 위젯을 지정합니다. (this를 주면 현재 위젯에 포커스)
	//InputMode.SetWidgetToFocus(WOMDeadWidget);

	// 마우스 캡처 방식을 설정합니다. (화면 밖으로 나가지 않게 등)
	InputMode.SetLockMouseToViewportBehavior(EMouseLockMode::DoNotLock);

	SetInputMode(InputMode);

	// 2초(2.0f) 뒤에 ShowMouseCursorDelayed 함수를 실행하도록 타이머 설정
	GetWorld()->GetTimerManager().SetTimer(
		MouseCursorTimerHandle,
		this,
		&AWOMPlayerController::ShowMouseCursorDelayed,
		2.0f,
		false
	);
}

void AWOMPlayerController::RespawnPlayer()
{
	bIsCharacterSaved = true;

	if (AGameModeBase* GameMode = GetWorld()->GetAuthGameMode())
	{
		// 2. 기존 캐릭터가 아직 살아있다면 파괴 (선택 사항)
		if (APawn* ExPawn = GetPawn())
		{
			ExPawn->Destroy();
		}

		// 3. 게임모드에게 '나(this = PlayerController)'를 재시작해달라고 요청
		GameMode->RestartPlayer(this);

		//UE_LOG(LogTemp, Log, TEXT("게임모드를 통해 플레이어를 성공적으로 리스폰했습니다."));
	}
}

void AWOMPlayerController::SetRestoreState(const EWOMCharacterRestoreState& InState)
{
	UWOMGameInstance* GameInstance = Cast<UWOMGameInstance>(GetGameInstance());

	if (GameInstance)
	{
		GameInstance->SetRestoreState(InState);
	}
}

UInputAction* AWOMPlayerController::GetInteractInputAction()
{
	AWOMCharacterBase* PlayerCharacter = Cast<AWOMCharacterBase>(GetPawn());
	
	if (!PlayerCharacter)
	{
		UE_LOG(LogTemp, Warning, TEXT("PlayerCharacter is NULL"));
		return nullptr;
	}
		
	return PlayerCharacter->GetInteractInputAction(); 
}

void AWOMPlayerController::BeginPlay()
{
	Super::BeginPlay();
}

void AWOMPlayerController::OnPossess(APawn* InPawn)
{
	Super::OnPossess(InPawn);

	UE_LOG(LogTemp, Warning, TEXT("OnPossess"));

	// 입력 모드 설정.
	// 게임 시작되면 뷰포트로 바로 입력 되도록.
	FInputModeGameOnly GameOnlyInputMode;
	SetInputMode(GameOnlyInputMode);
	bShowMouseCursor = false;

	// 위젯 생성
	WOMHUDWidget = CreateWidget<UWOMHUDWidget>(this, WOMHUDWidgetClass);

	// 위젯 객체가 잘 생성됐으면, 화면에 추가
	if (WOMHUDWidget != nullptr)
	{
		// 화면에 추가해 UI가 보일 수 있도록 설정
		WOMHUDWidget->AddToViewport();
	}

	AWOMCharacterBase* WOMCharacter = Cast<AWOMCharacterBase>(InPawn);
	if (!WOMCharacter)
	{
		UE_LOG(LogTemp, Warning, TEXT("Character is Null"));
		return;
	}
	
	UWOMGameInstance* GameInstance = Cast<UWOMGameInstance>(GetGameInstance());

	if (!GameInstance)
	{
		UE_LOG(LogTemp, Warning, TEXT("GameInstance is Null"));
		return;
	}
	
	EWOMCharacterRestoreState RestoreState = GameInstance->GetRestoreState();

	if (RestoreState == EWOMCharacterRestoreState::None)
	{
		if (!GameInstance->GetTutorialFlags(1))
		{
			FTimerHandle TutorialDelayHandle;
			GetWorld()->GetTimerManager().SetTimer(
				TutorialDelayHandle,
				this,
				&AWOMPlayerController::TriggerFirstTutorial,
				0.3f,
				false
			);
		

			GameInstance->SetTutorialFlags(1);
		}
			// 기본 생성이면 기본 설정 세팅
			WOMCharacter->AddBaseSetting();
			UE_LOG(LogTemp, Warning, TEXT("bIsCharacterSaved is NULL"));
		
	}
	else
	{
		// 캐릭터를 로드해야하는 상황이 아니라면 스킵
		// 캐릭터 정보 로드 및 동기화
		WOMCharacter->LoadCharacterSavedData(RestoreState, GameInstance->GetCharacterSaveData());
	}
	
	// 이 위젯을 사용하는 캐릭터에 초기화 요청
	WOMCharacter->SetupHUDWidget(WOMHUDWidget);
	
	if (UWorld* World = GetWorld())
	{
		if (AWOMGameMode* GM = Cast<AWOMGameMode>(World->GetAuthGameMode()))
		{
			GM->OnPlayerSpawned.ExecuteIfBound(WOMCharacter);
		}
	}
}

void AWOMPlayerController::ShowMouseCursorDelayed()
{
	bShowMouseCursor = true;
}

void AWOMPlayerController::TriggerFirstTutorial()
{

	if (!WOMTutorialWidgetClass) return;

	
	
	// 1. 튜토리얼 위젯이 아직 생성되지 않았다면 동적 생성
	if (!WOMTutorialWidget)
	{
		WOMTutorialWidget = CreateWidget<UUserWidget>(this, WOMTutorialWidgetClass);
	}

	if (WOMTutorialWidget)
	{
		// 2. 💡 일반 UUserWidget을 우리가 만든 구체적인 클래스(UWOMTutorialWidget)로 캐스팅합니다.
		UWOMTutorialWidget* TutorialWidget = Cast<UWOMTutorialWidget>(WOMTutorialWidget);

		if (TutorialWidget)
		{

			// 3. 💡 원하는 튜토리얼 데이터의 인덱스 번호(예: 0번 또는 1번)를 넣어서 오픈 함수를 호출합니다.
			// 이 함수가 실행되면서 내부에서 자동으로 데이터 세팅, AddToViewport, 마우스 활성화가 다 처리됩니다.
			int32 FirstTutorialIndex = 1;
			TutorialWidget->TutorialOpen(FirstTutorialIndex);

			UE_LOG(LogTemp, Log, TEXT("독립형 튜토리얼 위젯 오픈 및 데이터 로드 성공."));
		}
		else
		{
			UE_LOG(LogTemp, Error, TEXT("WOMTutorialWidget 캐스팅에 실패했습니다! 클래스 타입을 확인하세요."));
		}
	}
}


// void AWOMPlayerController::SavePersistent()
// {
// 	AWOMCharacterBase* WOMCharacter = Cast<AWOMCharacterBase>(GetPawn());
// 	if (!WOMCharacter) return;
// 
// 	// 1. 세이브 객체 생성
// 	UWOMSaveGame* SaveGameObject = Cast<UWOMSaveGame>(UGameplayStatics::CreateSaveGameObject(UWOMSaveGame::StaticClass()));
// 	
// 	// 2. 캐릭터 데이터를 구조체에 담기
// 	FCharacterSaveData& Data = SaveGameObject->CharacterData;
// 	Data.PlayerLocation = WOMCharacter->GetActorLocation();
// 	Data.PlayerRotation = WOMCharacter->GetActorRotation();
// 	
// 	if (WOMCharacter->GetStat())
// 	{
// 		Data.CurrentHP = WOMCharacter->GetStat()->GetCurrentHP();
// 	}
// 
// 	Data.SavedWeaponLevel = WOMCharacter->GetWeaponLevel();
// 	Data.CurrentCompletedQuestNumber = WOMCharacter->GetCurrentCompletedQuestNumber();
// 	Data.CurrentQuestState = WOMCharacter->GetQuestState();
// 	Data.CurrentKillCount = WOMCharacter->GetCurrentKillCount();
// 
// 	// 3. 하드디스크에 쓰기 (슬롯 이름은 "TestSlot")
// 	if (UGameplayStatics::SaveGameToSlot(SaveGameObject, TEXT("TestSlot"), 0))
// 	{
// 		if (GEngine) GEngine->AddOnScreenDebugMessage(-1, 5.f, FColor::Green, TEXT("Persistent Save Success!"));
// 	}
// }
// 
// void AWOMPlayerController::LoadPersistent()
// {
// 	AWOMCharacterBase* WOMCharacter = Cast<AWOMCharacterBase>(GetPawn());
// 	if (!WOMCharacter) return;
// 
// 	// 1. 슬롯에서 데이터 읽어오기
// 	UWOMSaveGame* LoadGameObject = Cast<UWOMSaveGame>(UGameplayStatics::LoadGameFromSlot(TEXT("TestSlot"), 0));
// 	if (!LoadGameObject)
// 	{
// 		if (GEngine) GEngine->AddOnScreenDebugMessage(-1, 5.f, FColor::Red, TEXT("No Save Data Found!"));
// 		return;
// 	}
// 
// 	// 2. 읽어온 데이터로 캐릭터 상태 복구
// 	FCharacterSaveData& Data = LoadGameObject->CharacterData;
// 	
// 	WOMCharacter->SetActorLocation(Data.PlayerLocation);
// 	WOMCharacter->SetActorRotation(Data.PlayerRotation);
// 	
// 	if (WOMCharacter->GetStat())
// 	{
// 		WOMCharacter->GetStat()->SetHP(Data.CurrentHP);
// 	}
// 
// 	WOMCharacter->SetWeaponLevel(Data.SavedWeaponLevel);
// 	WOMCharacter->SetCurrentCompletedQuestNumber(Data.CurrentCompletedQuestNumber);
// 	WOMCharacter->SetQuestState(Data.CurrentQuestState);
// 
// 	if (GEngine) GEngine->AddOnScreenDebugMessage(-1, 5.f, FColor::Cyan, TEXT("Persistent Load Success!"));
// }
