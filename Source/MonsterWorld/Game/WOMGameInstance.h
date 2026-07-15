// Fill out your copyright notice in the Description page of Project Settings.

#pragma once

#include "CoreMinimal.h"
#include "Engine/GameInstance.h"
#include "Player/GameData/WOMCharacterSaveData.h"
#include "WOMGameInstance.generated.h"

/**
 * 
 */
UCLASS()
class MONSTERWORLD_API UWOMGameInstance : public UGameInstance
{
	GENERATED_BODY()

public:
	UWOMGameInstance();

	virtual void Init() override;
	virtual void LoadComplete(const float LoadTime, const FString& MapName) override;

	void SaveCurrentPlayerData(class AWOMCharacterBase* CurrentCharacter);

	FORCEINLINE FCharacterSaveData GetCharacterSaveData() const { return CharacterSaveData; }

	FORCEINLINE class USoundMix* GetSoundMix() const {return MasterSoundMix;}
	FORCEINLINE class USoundClass* GetBGMSoundClass() const {return BGMSoundClass;}
	FORCEINLINE class USoundClass* GetSFXSoundClass() const {return SFXSoundClass;}
	FORCEINLINE void SetRestoreState(EWOMCharacterRestoreState NewState) { RestoreState = NewState; }
	FORCEINLINE EWOMCharacterRestoreState GetRestoreState() const { return RestoreState; }
	
	FORCEINLINE void SetMainMenuWidget(class UWOMMainMenuWidget* InMenuWidget) { MainMenuWidget = InMenuWidget; }
	FORCEINLINE class UWOMMainMenuWidget* GetMainMenuWidget() const { return MainMenuWidget; }
	
	FORCEINLINE void SetTutorialFlags(int InQuestIndex) { TutorialFlags[InQuestIndex-1] = true; }
	
	FORCEINLINE bool GetTutorialFlags(int InQuestIndex) { return TutorialFlags[InQuestIndex-1]; }
	
	void PlayBGM(class USoundBase* BGMSound);
	void StopBGM();
	void PlayTownBGM();
	void PlayBossAreaBGM();
	void PlayEndingBGM();

	void RegisterKilledMonster(FName MonsterName);
	bool IsMonsterKilled(FName MonsterName) const;
	
protected:
	// 사운드 세팅
	UPROPERTY(VisibleAnywhere, Category = "Audio")
	TObjectPtr<class USoundMix> MasterSoundMix;

	UPROPERTY(VisibleAnywhere, Category = "Audio")
	TObjectPtr<class USoundClass> BGMSoundClass;

	UPROPERTY(VisibleAnywhere, Category = "Audio")
	TObjectPtr<class USoundClass> SFXSoundClass;
	
	// 게임 내의 BP를 사용하기 위한 액터
	UPROPERTY(VisibleAnywhere, BlueprintReadOnly, Category = "Manager")
	TSubclassOf<AActor> InGameBPManager;

	// 현재 재생 중인 BGM 컴포넌트
	UPROPERTY()
	TObjectPtr<class UAudioComponent> CurrentBGMAudioComponent;

	UPROPERTY()
	TObjectPtr<class UNiagaraSystem> PreloadedHammerImpact;

	UPROPERTY()
	TObjectPtr<class UNiagaraSystem> PreloadedSludgeBomb;

	UPROPERTY()
	TObjectPtr<class UNiagaraSystem> PreloadedScorpionHammerImpact;

	UPROPERTY()
	TObjectPtr<class UNiagaraSystem> PreloadedDarkMist;

	// 한 번 처치된 몬스터 이름 목록 (리스폰 방지용)
	UPROPERTY()
	TSet<FName> KilledMonsterNames;

	// 플레이어 세이브 데이터
	UPROPERTY(VisibleAnywhere, BlueprintReadOnly, Category = "Save")
	FCharacterSaveData CharacterSaveData;
	
	UPROPERTY(VisibleAnywhere, BlueprintReadOnly, Category = "Save")
	EWOMCharacterRestoreState RestoreState = EWOMCharacterRestoreState::None;
	
	// 튜토리얼 확인 여부를 저장할 배열
	UPROPERTY(EditAnywhere, BlueprintReadWrite, Category = "Player | Tutorial")
	TArray<bool> TutorialFlags;


protected:
	UPROPERTY(VisibleAnywhere, BlueprintReadOnly, Category = "Menu")
	TObjectPtr<class UWOMMainMenuWidget> MainMenuWidget;
	
	
};
