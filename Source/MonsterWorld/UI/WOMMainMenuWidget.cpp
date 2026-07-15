// Fill out your copyright notice in the Description page of Project Settings.


#include "UI/WOMMainMenuWidget.h"

#include "AudioMixerDevice.h"
#include "EnhancedInputSubsystems.h"
#include "Components/Button.h"
#include "Components/WidgetSwitcher.h"
#include "Components/ScrollBox.h"
#include "WOMKeyMappingWidget.h"
#include "WOMSaveGame.h"
#include "Kismet/GameplayStatics.h"
#include "Kismet/KismetSystemLibrary.h"
#include "InputMappingContext.h"
#include "WOMVolumeSettingWidget.h"
#include "Components/TextBlock.h"
#include "Game/WOMGameInstance.h"
#include "Sound/SoundClass.h"

namespace
{
	constexpr const TCHAR* KeySettingsSlotName = TEXT("KeySettings");
	constexpr int32 KeySettingsUserIndex = 0;

	UWOMSaveGame* LoadOrCreateKeySettingsSave()
	{
		if (UGameplayStatics::DoesSaveGameExist(KeySettingsSlotName, KeySettingsUserIndex))
		{
			if (UWOMSaveGame* LoadedSave = Cast<UWOMSaveGame>(UGameplayStatics::LoadGameFromSlot(KeySettingsSlotName, KeySettingsUserIndex)))
			{
				return LoadedSave;
			}
		}

		return Cast<UWOMSaveGame>(UGameplayStatics::CreateSaveGameObject(UWOMSaveGame::StaticClass()));
	}
}

UWOMMainMenuWidget::UWOMMainMenuWidget(const FObjectInitializer& ObjectInitializer)
	: Super(ObjectInitializer)
{
	static ConstructorHelpers::FObjectFinder<UInputMappingContext> BaseIMCRef(
		TEXT("/Game/Player/Input/InputMappingContext/IMC_WOMCharacterBase.IMC_WOMCharacterBase")
	);

	if (BaseIMCRef.Succeeded())
	{
		BaseIMC = BaseIMCRef.Object;
	}
	
	static ConstructorHelpers::FObjectFinder<UInputMappingContext> BowIMCRef(
		TEXT("/Game/Player/Input/InputMappingContext/IMC_WOMCharacterBow.IMC_WOMCharacterBow")
	);

	if (BowIMCRef.Succeeded())
	{
		BowIMC = BowIMCRef.Object;
	}
	
	static ConstructorHelpers::FObjectFinder<UInputMappingContext> SSIMCRef(
		TEXT("/Game/Player/Input/InputMappingContext/IMC_WOMCharacterSS.IMC_WOMCharacterSS")
	);

	if (SSIMCRef.Succeeded())
	{
		SSIMC = SSIMCRef.Object;
	}
	
	static ConstructorHelpers::FObjectFinder<UInputMappingContext> DefaultBaseIMCRef(
		TEXT("/Game/Player/Input/InputMappingContext/IMC_WOMDefaultBase.IMC_WOMDefaultBase")
	);

	if (DefaultBaseIMCRef.Succeeded())
	{
		DefaultBaseIMC = DefaultBaseIMCRef.Object;
	}
	
	static ConstructorHelpers::FObjectFinder<UInputMappingContext> DefaultBowIMCRef(
		TEXT("/Game/Player/Input/InputMappingContext/IMC_WOMDefaultBow.IMC_WOMDefaultBow")
	);

	if (DefaultBowIMCRef.Succeeded())
	{
		DefaultBowIMC = DefaultBowIMCRef.Object;
	}
	
	static ConstructorHelpers::FObjectFinder<UInputMappingContext> DefaultSSIMCRef(
		TEXT("/Game/Player/Input/InputMappingContext/IMC_WOMDefaultSS.IMC_WOMDefaultSS")
	);

	if (DefaultSSIMCRef.Succeeded())
	{
		DefaultSSIMC = DefaultSSIMCRef.Object;
	}
}

void UWOMMainMenuWidget::NativeConstruct()
{
	Super::NativeConstruct();

	// 메인 메뉴 버튼 바인딩
	if (Btn_Start)
	{
		Btn_Start->OnClicked.AddDynamic(this, &UWOMMainMenuWidget::OnStartClicked);
	}
	if (Btn_Continue)
	{
		Btn_Continue->SetIsEnabled(false);
		//Btn_Continue->OnClicked.AddDynamic(this, &UWOMMainMenuWidget::OnContinueClicked);
	}
	if (Btn_Settings)
	{
		Btn_Settings->OnClicked.AddDynamic(this, &UWOMMainMenuWidget::OnSettingsClicked);
	}
	if (Btn_Exit)
	{
		Btn_Exit->OnClicked.AddDynamic(this, &UWOMMainMenuWidget::OnExitClicked);
	}
	if (Btn_Back1)
	{
		Btn_Back1->OnClicked.AddDynamic(this, &UWOMMainMenuWidget::OnBackClicked);
	}
	if (Btn_Back2)
	{
		Btn_Back2->OnClicked.AddDynamic(this, &UWOMMainMenuWidget::OnBackClicked);
	}
	if (Btn_ReturnMenu)
	{
		Btn_ReturnMenu->OnClicked.AddDynamic(this, &UWOMMainMenuWidget::ReturnMainMenu);
	}

	// 설정 탭 버튼 바인딩
	if (Btn_Audio)
	{
		Btn_Audio->OnClicked.AddDynamic(this, &UWOMMainMenuWidget::OnAudioClicked);
	}
	if (Btn_Game)
	{
		Btn_Game->OnClicked.AddDynamic(this, &UWOMMainMenuWidget::OnGameClicked);
	}
	if (Btn_Apply2)
	{
		Btn_Apply2->OnClicked.AddDynamic(this, &UWOMMainMenuWidget::OnApplyClicked);
	}
	
	if (Btn_Back1)
	{
		Btn_Back1->OnClicked.AddDynamic(this, &UWOMMainMenuWidget::OnAudioCancelClicked);
	}
	if (Btn_Apply1)
	{
		Btn_Apply1->OnClicked.AddDynamic(this, &UWOMMainMenuWidget::OnAudioApplyClicked);
	}
	if (WarningText)
	{
		WarningText->SetRenderOpacity(0.0f);
	}
	
	//if (Btn_Reset)
	//{
	//	Btn_Reset->OnClicked.AddDynamic(this, &UWOMMainMenuWidget::ResetToDefaultKeyBindings);
	//}
	
	// 자식 위젯의 델리게이트에 메인 메뉴의 함수를 연결
	if (BGMVolumeWidget)
	{
		BGMVolumeWidget->OnVolumeChanged.AddDynamic(this, &UWOMMainMenuWidget::OnVolumeChangedSignature);
	}

	if (SFXVolumeWidget)
	{
		SFXVolumeWidget->OnVolumeChanged.AddDynamic(this, &UWOMMainMenuWidget::OnVolumeChangedSignature);
	}
	
	// 초기 인덱스 설정
	if (MenuSwitcher)
	{		
		MenuSwitcher->SetActiveWidgetIndex(0);
	}
	if (SettingsSwitcher)
	{
		SettingsSwitcher->SetActiveWidgetIndex(0);
	}
	
	ApplySavedKeyBindings();
	RefreshKeyMappingRows();
	LoadAudioSettings();
	
	UWOMGameInstance* GI = Cast<UWOMGameInstance>(GetGameInstance());
	if (GI)
	{
		GI->SetMainMenuWidget(this);
	}
}

void UWOMMainMenuWidget::ResetToDefaultKeyBindings()
{
	// 1. 유효성 검사
	if (!BaseIMC || !BowIMC || !SSIMC || !DefaultBaseIMC || !DefaultBowIMC || !DefaultSSIMC)
	{
		UE_LOG(LogTemp, Warning, TEXT("IMC 또는 Default IMC 중 NULL이 있습니다."));
		return;
	}

	// 2. 구조적인 매칭을 위해 복사 쌍(Pair)을 만들어 둡니다.
	// TPair<원본 기본값 IMC, 현재 수정할 활성 IMC>
	TArray<TPair<UInputMappingContext*, UInputMappingContext*>> ResetPairs = {
		{ DefaultBaseIMC, BaseIMC },
		{ DefaultBowIMC, BowIMC },
		{ DefaultSSIMC, SSIMC }
	};

	// 3. 각 IMC 세트를 순회하며 매핑을 초기화합니다.
	for (const auto& Pair : ResetPairs)
	{
		UInputMappingContext* SourceDefaultIMC = Pair.Key;
		UInputMappingContext* TargetActiveIMC = Pair.Value;

		// 현재 활성 IMC의 기존 매핑을 일단 싹 비웁니다.
		TargetActiveIMC->UnmapAll();

		// 원본 기본값 IMC에 들어있는 모든 매핑을 하나씩 꺼내어 다시 등록합니다.
		for (const FEnhancedActionKeyMapping& DefaultMapping : SourceDefaultIMC->GetMappings())
		{
			if (DefaultMapping.Action)
			{
				// 🌟 1. 키를 맵핑함과 동시에, 새로 생성된 매핑 데이터의 레퍼런스를 받아옵니다.
				FEnhancedActionKeyMapping& NewMapping = 
					TargetActiveIMC->MapKey(DefaultMapping.Action, DefaultMapping.Key);

				// 🌟 2. 원본(Default)에 설정되어 있던 모디파이어와 트리거 배열을 통째로 복사합니다.
				NewMapping.Modifiers = DefaultMapping.Modifiers;
				NewMapping.Triggers = DefaultMapping.Triggers;
			}
		}
	}

	// 4. 복구된 최신 기본값 상태를 세이브 파일에 덮어쓰고 시스템을 재빌드합니다.
	BindToInputSubSystem();
    
	// 추가 작업: 현재 화면에 떠 있는 키 바인딩 UI(ScrollBox) 목록도 
	RefreshKeyMappingRows();

	UE_LOG(LogTemp, Log, TEXT("모든 입력 설정이 기본값으로 초기화되었습니다!"));
}

void UWOMMainMenuWidget::SaveAudioSettings()
{
	// 1. 기존 파일이 있다면 로드하고, 없다면 새로 세이브 객체를 생성합니다.
	UWOMSaveGame* SaveGameInstance = nullptr;
    
	if (UGameplayStatics::DoesSaveGameExist(AudioSettingsSlotName, AudioSettingsUserIndex))
	{
		SaveGameInstance = Cast<UWOMSaveGame>(UGameplayStatics::LoadGameFromSlot(AudioSettingsSlotName, AudioSettingsUserIndex));
	}
    
	if (!SaveGameInstance)
	{
		SaveGameInstance = Cast<UWOMSaveGame>(UGameplayStatics::CreateSaveGameObject(UWOMSaveGame::StaticClass()));
	}

	// 2. 현재 오디오 시스템(믹서)의 볼륨 값을 세이브 객체에 기록해야 합니다.
	// 슬라이더 컴포넌트에서 직접 값을 긁어오는 것이 가장 확실합니다.
	if (SaveGameInstance && BGMVolumeWidget && SFXVolumeWidget) // 슬라이더 변수 이름에 맞게 수정
	{
		SaveGameInstance->SavedBGMVolume = BGMVolumeWidget->GetValue();
		SaveGameInstance->SavedSFXVolume = SFXVolumeWidget->GetValue();

		// 3. 디스크에 물리적 파일로 저장
		bool bSuccess = UGameplayStatics::SaveGameToSlot(SaveGameInstance, AudioSettingsSlotName, AudioSettingsUserIndex);
		if (bSuccess)
		{
			UE_LOG(LogTemp, Log, TEXT("오디오 설정이 성공적으로 저장되었습니다!"));
		}
	}
}

void UWOMMainMenuWidget::LoadAudioSettings()
{
	// 1. 세이브 파일이 존재하는지 먼저 확인
	if (UGameplayStatics::DoesSaveGameExist(AudioSettingsSlotName, AudioSettingsUserIndex))
	{
		// 2. 파일이 있다면 읽어와서 캐스팅
		UWOMSaveGame* LoadGameInstance = Cast<UWOMSaveGame>(UGameplayStatics::LoadGameFromSlot(AudioSettingsSlotName, AudioSettingsUserIndex));
        
		UWOMGameInstance* WOMGameInstance = Cast<UWOMGameInstance>(GetGameInstance());
		if (!WOMGameInstance)
		{
			UE_LOG(LogTemp, Warning, TEXT("GameInstance is NULL"));
			return;
		}
		
		USoundMix* MasterSoundMix = WOMGameInstance->GetSoundMix();
		USoundClass* BGMSoundClass = WOMGameInstance->GetBGMSoundClass();
		USoundClass* SFXSoundClass = WOMGameInstance->GetSFXSoundClass();
		
		if (!MasterSoundMix || !BGMSoundClass || !SFXSoundClass)
		{
			UE_LOG(LogTemp, Warning, TEXT("MasterSoundMix/BGMSoundClass/SFXSoundClass is NULL"));
			return;
		}
		
		if (LoadGameInstance)
		{
			// 3. 파일에 저장되어 있던 볼륨 값을 실제 사운드 클래스에 적용
			if (MasterSoundMix)
			{
				if (BGMSoundClass)
				{
					UGameplayStatics::SetSoundMixClassOverride(GetWorld(), MasterSoundMix, BGMSoundClass, LoadGameInstance->SavedBGMVolume, 1.0f, 0.0f);
				}
				if (SFXSoundClass)
				{
					UGameplayStatics::SetSoundMixClassOverride(GetWorld(), MasterSoundMix, SFXSoundClass, LoadGameInstance->SavedSFXVolume, 1.0f, 0.0f);
				}
                
				// 변경된 믹서 활성화
				UGameplayStatics::PushSoundMixModifier(GetWorld(), MasterSoundMix);
			}

			// 4. 🌟 [중요] 화면에 보이는 슬라이더 UI의 위치도 세이브 값에 맞게 동기화해 주어야 합니다.
			BGMVolumeWidget->OnSliderValueChanged(LoadGameInstance->SavedBGMVolume);
			SFXVolumeWidget->OnSliderValueChanged(LoadGameInstance->SavedSFXVolume);
            
			UE_LOG(LogTemp, Log, TEXT("오디오 설정 로드 완료!"));
			return;
		}
	}

	// 세이브 파일이 없다면 최초 실행이므로 기본값(1.0)으로 가도록 내버려 둡니다.
	UE_LOG(LogTemp, Log, TEXT("세이브 파일이 없어 기본 오디오 값으로 시작합니다."));
}

void UWOMMainMenuWidget::BindToInputSubSystem()
{
	APlayerController* PC = GetOwningPlayer();
	
	if (PC)
	{
	UEnhancedInputLocalPlayerSubsystem* Subsystem = 
		ULocalPlayer::GetSubsystem<UEnhancedInputLocalPlayerSubsystem>(PC->GetLocalPlayer());
		
		if (Subsystem)
		{
			Subsystem->RequestRebuildControlMappings(FModifyContextOptions());
		}
	}	
}

void UWOMMainMenuWidget::OnStartClicked()
{
	if (MenuSwitcher)
	{
		int32 Index = static_cast<int32>(EMainMenuSwitch::GameStartMenu);
		MenuSwitcher->SetActiveWidgetIndex(Index);
	}
}

void UWOMMainMenuWidget::OnContinueClicked()
{
	// @TODO: 기존 게임 이어하기 로직 (세이브 데이터 로드)
	UE_LOG(LogTemp, Log, TEXT("UWOMMainMenuWidget::OnContinueClicked - Continue Game"));
}

void UWOMMainMenuWidget::OnSettingsClicked()
{
	if (MenuSwitcher)
	{
		LoadAudioSettings();
		int32 Index = static_cast<int32>(EMainMenuSwitch::Settings);
		MenuSwitcher->SetActiveWidgetIndex(Index);
	}
}

void UWOMMainMenuWidget::OnExitClicked()
{
	UKismetSystemLibrary::QuitGame(GetWorld(), GetOwningPlayer(), EQuitPreference::Quit, false);
}

void UWOMMainMenuWidget::OnBackClicked()
{
	CancelPendingKeyBindings();
	
	ReturnMainMenu();
}

void UWOMMainMenuWidget::ReturnMainMenu()
{
	if (!MenuSwitcher)
	{
		UE_LOG(LogTemp, Warning, TEXT("Menu Switcher is Null"));
		return;
	}
	
	int32 Index = static_cast<int32>(EMainMenuSwitch::MainMenu);
	MenuSwitcher->SetActiveWidgetIndex(Index);
}

void UWOMMainMenuWidget::OnAudioClicked()
{
	if (SettingsSwitcher)
	{
		int32 Index = static_cast<int32>(ESettingSwitch::SoundSetting);
		SettingsSwitcher->SetActiveWidgetIndex(Index);
	}
}

void UWOMMainMenuWidget::OnGameClicked()
{
	UpdateBoundKey();
	
	if (SettingsSwitcher)
	{
		int32 Index = static_cast<int32>(ESettingSwitch::KeySetting);
		SettingsSwitcher->SetActiveWidgetIndex(Index);
	}
}

void UWOMMainMenuWidget::OnApplyClicked()
{
	ApplyKeyBindings();
	// @Todo: 세이브 데이터 저장 로직
}

void UWOMMainMenuWidget::OnCancelClicked()
{
	CancelPendingKeyBindings();

	ReturnMainMenu();
}

void UWOMMainMenuWidget::OnAudioCancelClicked()
{
	LoadAudioSettings();
	ReturnMainMenu();
}

void UWOMMainMenuWidget::OnAudioApplyClicked()
{
	SaveAudioSettings();
	ReturnMainMenu();
}

void UWOMMainMenuWidget::ApplyKeyBindings()
{
	if (!BaseIMC || !GameSettingsScrollBox || !BowIMC || !SSIMC)
	{
		UE_LOG(LogTemp, Warning, TEXT("Any IMC is NULL"));
		return;
	}
	
	// 세이브 객체 생성
	UWOMSaveGame* SaveGameInstance = LoadOrCreateKeySettingsSave();
	if (!SaveGameInstance)
	{
		return;
	}

	SaveGameInstance->SavedKeyMappings.Reset();
	
	// 2. 스크롤 박스의 모든 자식 위젯을 순회하며 키 정보를 가져옴
	for (int32 ChildIndex = 0; ChildIndex < GameSettingsScrollBox->GetChildrenCount(); ++ChildIndex)
	{
		UWidget* Child = GameSettingsScrollBox->GetChildAt(ChildIndex);
		if (!Child)
		{
			UE_LOG(LogTemp, Warning, TEXT("GameSettingScrollBox's Child is NULL"));
			return;
		}
				
		UWOMKeyMappingWidget* KeyRow = Cast<UWOMKeyMappingWidget>(Child);
		if (KeyRow && KeyRow->TargetAction)
		{
			EWOMCharacterType CharacterType = KeyRow->GetCharacterTypeOfCurrentKey();
			
			// 기존 매핑 제거 후 새로운 키로 매핑 (심플한 버전)
			if (CharacterType == EWOMCharacterType::Bow)
			{
				BowIMC->UnmapAllKeysFromAction(KeyRow->TargetAction);
				BowIMC->MapKey(KeyRow->TargetAction, KeyRow->CurrentKey);
			}
			else if (CharacterType == EWOMCharacterType::SwordShield)
			{
				SSIMC->UnmapAllKeysFromAction(KeyRow->TargetAction);
				SSIMC->MapKey(KeyRow->TargetAction, KeyRow->CurrentKey);
			}
			else
			{
				BaseIMC->UnmapAllKeysFromAction(KeyRow->TargetAction);
				BaseIMC->MapKey(KeyRow->TargetAction, KeyRow->CurrentKey);
			}
			
			// 세이브 데이터에 기록 (액션 이름 기반)
			SaveGameInstance->SavedKeyMappings.Add(KeyRow->TargetAction->GetFName(), KeyRow->CurrentKey);
		}
	}
	
	// 3. 파일로 영구 저장 (슬롯 이름: KeySettings)
	UGameplayStatics::SaveGameToSlot(SaveGameInstance, KeySettingsSlotName, KeySettingsUserIndex);
	
	// 4. 시스템 재빌드
	BindToInputSubSystem();
	UE_LOG(LogTemp, Log, TEXT("Settings Saved to File!"));
}

void UWOMMainMenuWidget::CancelPendingKeyBindings()
{
	ApplySavedKeyBindings();
	RefreshKeyMappingRows();

	UE_LOG(LogTemp, Log, TEXT("Pending key bindings canceled."));
}

void UWOMMainMenuWidget::ApplySavedKeyBindings()
{
	if (!BaseIMC || !BowIMC || !SSIMC 
		|| !UGameplayStatics::DoesSaveGameExist(KeySettingsSlotName, KeySettingsUserIndex))
	{
		UE_LOG(LogTemp, Warning, TEXT("IMC is NULL or SaveGame Doesn't Exist"));
		return;
	}

	UWOMSaveGame* SaveGameInstance = Cast<UWOMSaveGame>(
		UGameplayStatics::LoadGameFromSlot(KeySettingsSlotName, KeySettingsUserIndex));
	if (!SaveGameInstance)
	{
		UE_LOG(LogTemp, Warning, TEXT("Save Game Instance is NULL"));
		return;
	}

	// 코드 중복 방지를 위해 배열로 묶기
	TArray<UInputMappingContext*> AllIMCs = { BaseIMC, BowIMC, SSIMC };
	
	for (const TPair<FName, FKey>& SavedMapping : SaveGameInstance->SavedKeyMappings)
	{
		bool bFoundAndMapped = false; // 찾아서 맵핑했는지 확인하는 플래그

		// 배열에 담긴 3개의 IMC를 순회하며 해당 액션이 어디에 속해 있는지 찾습니다.
		for (UInputMappingContext* CurrentIMC : AllIMCs)
		{
			if (!CurrentIMC)
			{
				continue;
			}

			const UInputAction* ActionToRestore = nullptr;

			// 현재 순회 중인 IMC 안에서 이름이 일치하는 액션을 찾습니다.
			for (const FEnhancedActionKeyMapping& Mapping : CurrentIMC->GetMappings())
			{
				if (Mapping.Action && Mapping.Action->GetFName() == SavedMapping.Key)
				{
					ActionToRestore = Mapping.Action;
					break; // 찾았으니 내부 루프 탈출
				}
			}

			// 액션을 찾았다면, '그 액션이 속해 있던 바로 그 IMC'에 키를 덮어씌웁니다.
			if (ActionToRestore)
			{
				CurrentIMC->UnmapAllKeysFromAction(ActionToRestore);
				if (SavedMapping.Value.IsValid())
				{
					CurrentIMC->MapKey(ActionToRestore, SavedMapping.Value);
				}
             
				bFoundAndMapped = true;
				break; // 이 액션의 맵핑을 끝냈으므로, 다음 IMC를 뒤질 필요 없이 외부 루프 탈출
			}
		}
		
		// (선택) 만약 3개의 IMC를 다 뒤졌는데도 액션을 못 찾았다면, 로그를 띄워 디버깅에 활용할 수 있습니다.
		if (!bFoundAndMapped)
		{
			UE_LOG(LogTemp, Warning, TEXT("저장된 키(%s)에 해당하는 액션을 어떤 IMC에서도 찾을 수 없습니다."),
				*SavedMapping.Key.ToString());
		}
	}

	if (APlayerController* PC = GetOwningPlayer())
	{
		if (UEnhancedInputLocalPlayerSubsystem* Subsystem = ULocalPlayer::GetSubsystem<UEnhancedInputLocalPlayerSubsystem>(PC->GetLocalPlayer()))
		{
			Subsystem->RequestRebuildControlMappings(FModifyContextOptions());
		}
	}
}

void UWOMMainMenuWidget::RefreshKeyMappingRows()
{
	if (!BaseIMC || !GameSettingsScrollBox || !BowIMC || !SSIMC)
	{
		return;
	}

	for (int32 ChildIndex = 0; ChildIndex < GameSettingsScrollBox->GetChildrenCount(); ++ChildIndex)
	{
		UWidget* Child = GameSettingsScrollBox->GetChildAt(ChildIndex);
		if (!Child)
		{
			UE_LOG(LogTemp, Warning, TEXT("GameSettingScrollBox's Child is NULL"));
			return;
		}
		
		if (UWOMKeyMappingWidget* KeyRow = Cast<UWOMKeyMappingWidget>(Child))
		{
			EWOMCharacterType CharacterType = KeyRow->GetCharacterTypeOfCurrentKey();
			
			if (CharacterType == EWOMCharacterType::Bow)
			{
				KeyRow->InitializeFromMappingContext(BowIMC);	
			}
			else if (CharacterType == EWOMCharacterType::SwordShield)
			{
				KeyRow->InitializeFromMappingContext(SSIMC);
			}
			else
			{
				KeyRow->InitializeFromMappingContext(BaseIMC);
			}
		}
	}
}

void UWOMMainMenuWidget::OnVolumeChangedSignature(FText TargetSettingName, float NewVolume)
{
	UWOMGameInstance* WOMGameInstance = Cast<UWOMGameInstance>(GetGameInstance());
	if (!WOMGameInstance)
	{
		UE_LOG(LogTemp, Warning, TEXT("GameInstance is NULL"));
		return;
	}
		
	USoundMix* MasterSoundMix = WOMGameInstance->GetSoundMix();
	USoundClass* BGMSoundClass = WOMGameInstance->GetBGMSoundClass();
	USoundClass* SFXSoundClass = WOMGameInstance->GetSFXSoundClass();
		
	if (!MasterSoundMix || !BGMSoundClass || !SFXSoundClass)
	{
		UE_LOG(LogTemp, Warning, TEXT("MasterSoundMix/BGMSoundClass/SFXSoundClass is NULL"));
		return;
	}
	
	if (!MasterSoundMix)
	{
		UE_LOG(LogTemp, Log, TEXT("SoundMix is not exist!"));
		return;
	}
		
	FString SettingNameStr = TargetSettingName.ToString();
	USoundClass* TargetClass = nullptr;

	// 전달받은 텍스트에 따라 조절할 대상 사운드 클래스를 판별
	if (SettingNameStr.Equals(TEXT("BGM")))
	{
		TargetClass = BGMSoundClass;
	}
	else if (SettingNameStr.Equals(TEXT("SFX")))
	{
		TargetClass = SFXSoundClass;
	}

	// 타겟이 확정되었다면 실제 오디오 믹서를 덮어씌움
	if (TargetClass)
	{
		// FadeInTime을 0.0f로 주어 슬라이더 조작 즉시 볼륨이 변하게 함
		UGameplayStatics::SetSoundMixClassOverride(GetWorld(), MasterSoundMix, TargetClass, NewVolume, 1.0f, 0.0f);
		UGameplayStatics::PushSoundMixModifier(GetWorld(), MasterSoundMix);
	}
}

bool UWOMMainMenuWidget::IsKeyAlreadyBound(FKey CheckKey, class UInputAction*& OutBoundAction)
{
	if (UInputAction** FoundAction = BoundKeysMap.Find(CheckKey))
	{
		OutBoundAction = *FoundAction;
		
		if (OnWarningText)
		{
			// 현재 이 애니메이션이 재생 중인지 확인합니다.
			if (IsAnimationPlaying(OnWarningText))
			{
				// 재생 중이라면 즉시 정지시켜 초기화합니다.
				StopAnimation(OnWarningText);
			}

			// 처음(0.0초)부터 1회 재생하도록 세팅합니다.
			PlayAnimation(OnWarningText, 0.0f, 1, EUMGSequencePlayMode::Forward, 1.0f, false);		
		}
		
		return true; // 이미 사용 중임!
	}
	
	return false; // 사용 가능함
}

void UWOMMainMenuWidget::UpdateBoundKey()
{
	BoundKeysMap.Empty();

	if (BaseIMC)
	{
		for (const FEnhancedActionKeyMapping& Mapping : BaseIMC->GetMappings())
		{
			// TMap에 <키, 액션> 쌍으로 저장
			BoundKeysMap.Add(Mapping.Key, (UInputAction*)Mapping.Action);
		}
	}
	if (BowIMC)
	{
		for (const FEnhancedActionKeyMapping& Mapping : BowIMC->GetMappings())
		{
			// TMap에 <키, 액션> 쌍으로 저장
			BoundKeysMap.Add(Mapping.Key, (UInputAction*)Mapping.Action);
		}
	}
	if (SSIMC)
	{
		for (const FEnhancedActionKeyMapping& Mapping : SSIMC->GetMappings())
		{
			// TMap에 <키, 액션> 쌍으로 저장
			BoundKeysMap.Add(Mapping.Key, (UInputAction*)Mapping.Action);
		}
	}
	if (GSIMC)
	{
		for (const FEnhancedActionKeyMapping& Mapping : GSIMC->GetMappings())
		{
			// TMap에 <키, 액션> 쌍으로 저장
			BoundKeysMap.Add(Mapping.Key, (UInputAction*)Mapping.Action);
		}
	}
}

void UWOMMainMenuWidget::UpdateBoundKey(FKey OldKey, FKey NewKey, UInputAction* Action)
{
	BoundKeysMap.Remove(OldKey);
	BoundKeysMap.Add(NewKey, Action);
}
