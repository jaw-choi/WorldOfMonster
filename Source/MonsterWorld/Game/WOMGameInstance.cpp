// Fill out your copyright notice in the Description page of Project Settings.


#include "Game/WOMGameInstance.h"
#include "NiagaraSystem.h"
#include "Player/Character/WOMCharacterBase.h"
#include "Player/Inventory/InventoryComponent.h"
#include "Sound/SoundClass.h"
#include "Sound/SoundMix.h"
#include "Player/Item/WOMItemType.h"
#include "Kismet/GameplayStatics.h"
#include "Components/AudioComponent.h"
#include "GameData/WOMGameSingleton.h"
#include "Sound/SoundBase.h"

UWOMGameInstance::UWOMGameInstance()
{
	TutorialFlags.Init(false, 4);
	
	static ConstructorHelpers::FClassFinder<AActor> TimelineManagerRef(
		TEXT("/Game/Game/BP_InGameBPManager.BP_InGameBPManager_C"));
	
	if (TimelineManagerRef.Succeeded())
	{
		InGameBPManager = TimelineManagerRef.Class;
	}
	
	static ConstructorHelpers::FObjectFinder<USoundMix> MasterSoundMixRef(
		TEXT("/Game/WorldOfMonster/Sounds/SM_Master.SM_Master"));
	
	if (MasterSoundMixRef.Succeeded())
	{
		MasterSoundMix = MasterSoundMixRef.Object;
	}
	
	static ConstructorHelpers::FObjectFinder<USoundClass> BGMSoundClassRef(
		TEXT("/Game/WorldOfMonster/Sounds/SC_BGM.SC_BGM"));
	
	if (BGMSoundClassRef.Succeeded())
	{
		BGMSoundClass = BGMSoundClassRef.Object;
	}
	
	static ConstructorHelpers::FObjectFinder<USoundClass> SFXSoundClassRef(
		TEXT("/Game/WorldOfMonster/Sounds/SC_SFX.SC_SFX"));
	
	if (SFXSoundClassRef.Succeeded())
	{
		SFXSoundClass = SFXSoundClassRef.Object;
	}
}

void UWOMGameInstance::Init()
{
	Super::Init();

	PreloadedHammerImpact = LoadObject<UNiagaraSystem>(nullptr,
		TEXT("/Game/Monster/NormalMonster/MonsterToad/VFX/NS_Big_Hammer_Impact_Toad.NS_Big_Hammer_Impact_Toad"));

	PreloadedSludgeBomb = LoadObject<UNiagaraSystem>(nullptr,
		TEXT("/Game/Monster/NormalMonster/MonsterToad/VFX/NS_SludgeBomb.NS_SludgeBomb"));

	PreloadedScorpionHammerImpact = LoadObject<UNiagaraSystem>(nullptr,
		TEXT("/Game/Monster/BossMonster/MonsterScorpion/VFX/NS_Big_Hammer_Impact.NS_Big_Hammer_Impact"));

	PreloadedDarkMist = LoadObject<UNiagaraSystem>(nullptr,
		TEXT("/Game/Monster/BossMonster/MonsterScorpion/VFX/NS_Dark_Mist.NS_Dark_Mist"));
}

void UWOMGameInstance::LoadComplete(const float LoadTime, const FString& MapName)
{
	Super::LoadComplete(LoadTime, MapName);
	
	// 클래스가 가비지 컬렉션 등으로 인해 nullptr가 되었는지 검증
	if (InGameBPManager == nullptr)
	{
		UE_LOG(LogTemp, Error, TEXT("WOMGameInstance: InGameBPManager 클래스가 유효하지 않습니다! (UPROPERTY 누락 의심)"));
		return;
	}

	// 현재 월드 컨텍스트를 안전하게 가져오기
	UWorld* CurrentWorld = GetWorld();
	if (CurrentWorld == nullptr)
	{
		UE_LOG(LogTemp, Error, TEXT("WOMGameInstance: 현재 월드(World)를 가져올 수 없습니다."));
		return;
	}

	// 충돌이나 위치 문제로 스폰이 무시되는 것을 방지하기 위한 세팅
	FActorSpawnParameters SpawnParams;
	SpawnParams.SpawnCollisionHandlingOverride = ESpawnActorCollisionHandlingMethod::AlwaysSpawn;

	// 스폰 시도 및 결과 확인
	AActor* SpawnedManager = CurrentWorld->SpawnActor<AActor>(
		InGameBPManager, FVector::ZeroVector, FRotator::ZeroRotator, SpawnParams);
    
	if (SpawnedManager)
	{
		UE_LOG(LogTemp, Log, TEXT("WOMGameInstance: InGameBPManager 스폰 성공! 레벨: %s"), *MapName);
	}
	else
	{
		UE_LOG(LogTemp, Error, TEXT("WOMGameInstance: SpawnActor는 호출되었으나 스폰에 실패했습니다."));
	}

	if (MapName.Contains(TEXT("BossTestLevel1")))
	{
		PlayBossAreaBGM();
	}
	else if (MapName == TEXT("LV_WorldOfMonster_Main"))
	{
		PlayTownBGM();
	}
}

void UWOMGameInstance::RegisterKilledMonster(FName MonsterName)
{
	KilledMonsterNames.Add(MonsterName);
}

bool UWOMGameInstance::IsMonsterKilled(FName MonsterName) const
{
	return KilledMonsterNames.Contains(MonsterName);
}

void UWOMGameInstance::PlayBossAreaBGM()
{
	static const FString BossAreaBGMPath = TEXT("/Game/Monster/Audio/battleSound0.battleSound0");
	
	USoundBase* BossAreaBGM = UWOMGameSingleton::Get().GetOrLoadObject<USoundBase>(FName(BossAreaBGMPath)); 
	if (BossAreaBGM)
	{
		PlayBGM(BossAreaBGM);
	}
}

void UWOMGameInstance::PlayEndingBGM()
{
	static const FString EndingBGMPath = TEXT("/Game/WorldOfMonster/Sounds/Ending.Ending");
	
	USoundBase* EndingBGM = UWOMGameSingleton::Get().GetOrLoadObject<USoundBase>(FName(EndingBGMPath)); 
	if (EndingBGM)
	{
		PlayBGM(EndingBGM);
	}
}

void UWOMGameInstance::PlayBGM(USoundBase* BGMSound)
{
	if (!BGMSound) return;

	StopBGM();

	UWorld* World = GetWorld();
	if (!World) return;

	CurrentBGMAudioComponent = UGameplayStatics::SpawnSound2D(World, BGMSound);
}

void UWOMGameInstance::StopBGM()
{
	if (CurrentBGMAudioComponent && CurrentBGMAudioComponent->IsPlaying())
	{
		CurrentBGMAudioComponent->Stop();
	}
	CurrentBGMAudioComponent = nullptr;
}

void UWOMGameInstance::PlayTownBGM()
{
	static const FString TownBGMPath = TEXT("/Game/Monster/Audio/TownBGM.TownBGM");
	
	USoundBase* TownBGM = UWOMGameSingleton::Get().GetOrLoadObject<USoundBase>(FName(TownBGMPath)); 
	if (TownBGM)
	{
		PlayBGM(TownBGM);
	}
}

void UWOMGameInstance::SaveCurrentPlayerData(AWOMCharacterBase* CurrentCharacter)
{
	CharacterSaveData.Reset();
	
	if (!CurrentCharacter)
	{
		UE_LOG(LogTemp, Warning, TEXT("Current Character is Null"));
		return;
	}

	CharacterSaveData.SavedWeaponLevel = CurrentCharacter->GetWeaponLevel();

	CharacterSaveData.CurrentCompletedQuestNumber = CurrentCharacter->GetCurrentCompletedQuestNumber();
	CharacterSaveData.CurrentQuestState = CurrentCharacter->GetQuestState();
	CharacterSaveData.CurrentKillCount = CurrentCharacter->GetCurrentKillCount();

	UInventoryComponent* CurrentInventory = CurrentCharacter->GetInventory();

	if (CurrentInventory)
	{
		CharacterSaveData.SavedInventorySlots = CurrentInventory->GetInventorySlots();
		CharacterSaveData.SavedQuickSlots = CurrentInventory->GetQuickSlots();
	}
	
	UWOMCharacterStatComponent* Stat = CurrentCharacter->GetStat();
	
	if (Stat)
	{
		CharacterSaveData.SavedCharacterStat = Stat->GetCharacterStat();
		CharacterSaveData.CurrentHP = Stat->GetCurrentHP();
		CharacterSaveData.CurrentStamina = Stat->GetCurrentStamina();
		
		FTimerManager& TimerManagerInst = GetWorld()->GetTimerManager();
		auto& CurrentBuffs = Stat->GetActiveBuffs();
		
		// 현재 캐릭터가 가진 활성 버프 루프 순회
		for (auto& Pair : CurrentBuffs)
		{
			EItemEffectType BuffType = Pair.Key;
			FActiveBuffInfo ActiveInfo = Pair.Value;

			// 타이머 매니저에게 이 핸들의 "남은 시간"이 얼마인지 물어봅니다.
			float RemTime = TimerManagerInst.GetTimerRemaining(ActiveInfo.TimerHandle);

			// 만약 타이머가 이미 끝났거나 비정상적(이하 0)이라면 백업하지 않음
			if (RemTime > 0.0f)
			{
				FSaveBuffInfo SaveInfo;
				SaveInfo.AppliedValue = ActiveInfo.AppliedValue;
				SaveInfo.RemainingTime = RemTime; // 계산된 남은 시간 저장

				CharacterSaveData.SavedBuffs.Add(BuffType, SaveInfo);
            
				// 이적 직전이므로 기존 타이머는 안전하게 해제해 줍니다.
				TimerManagerInst.ClearTimer(ActiveInfo.TimerHandle);
			}
		}
	}
}

// void UWOMGameInstance::SaveCurrentPlayerData(AWOMCharacterBase* CurrentCharacter)
// {
// 	if (!CurrentCharacter)
// 	{
// 		UE_LOG(LogTemp, Warning, TEXT("Current Character is Null"));
// 		return;
// 	}
// 
// 	// 🌟 1. 위치 및 상태 정보 백업
// 	CharacterSaveData.PlayerLocation = CurrentCharacter->GetActorLocation();
// 	CharacterSaveData.PlayerRotation = CurrentCharacter->GetActorRotation();
// 	
// 	if (CurrentCharacter->GetStat())
// 	{
// 		CharacterSaveData.CurrentHP = CurrentCharacter->GetStat()->GetCurrentHP();
// 	}
// 	
// 	// 🌟 2. 성장 및 퀘스트 정보 백업
// 	CharacterSaveData.SavedWeaponLevel = CurrentCharacter->GetWeaponLevel();
// 	CharacterSaveData.CurrentCompletedQuestNumber = CurrentCharacter->GetCurrentCompletedQuestNumber();
// 	CharacterSaveData.CurrentQuestState = CurrentCharacter->GetQuestState();
// 	CharacterSaveData.CurrentKillCount = CurrentCharacter->GetCurrentKillCount();
// 	
// 	// 🌟 3. 인벤토리 백업
// 	UInventoryComponent* CurrentInventory = CurrentCharacter->GetInventory();
// 	if (CurrentInventory)
// 	{
// 		CharacterSaveData.SavedInventorySlots = CurrentInventory->GetInventorySlots();
// 		CharacterSaveData.SavedQuickSlots = CurrentInventory->GetQuickSlots();		
// 	}
// }
