#pragma once

#include "CoreMinimal.h"
#include "WOMCharacterStat.h"
#include "Player/Item/WOMItemType.h"
#include "Player/GameData/WOMCharacterUtil.h"
#include "WOMCharacterSaveData.generated.h"

/**
 * @Struct: FCharacterSaveData
 * @Brief: 플레이어의 상태 정보를 저장하기 위한 구조체
 */
USTRUCT(BlueprintType)
struct FCharacterSaveData
{
	GENERATED_BODY()

public:
	// // 1. 위치 및 회전 정보
	// UPROPERTY(VisibleAnywhere, BlueprintReadWrite)
	// FVector PlayerLocation = FVector::ZeroVector;
	// 
	// UPROPERTY(VisibleAnywhere, BlueprintReadWrite)
	// FRotator PlayerRotation = FRotator::ZeroRotator;
	// 
	// //  2. 현재 상태 정보
	// UPROPERTY(VisibleAnywhere, BlueprintReadWrite)
	// float CurrentHP = 0.0f;

	// 캐릭터 무기 레벨
	UPROPERTY(VisibleAnywhere, BlueprintReadWrite)
	int32 SavedWeaponLevel = 0;

	// ToDone : 퀘스트 상황
	UPROPERTY(VisibleAnywhere, BlueprintReadWrite)
	int32 CurrentCompletedQuestNumber = 0;

	UPROPERTY(VisibleAnywhere, BlueprintReadWrite)
	EQuestState CurrentQuestState = EQuestState::NotStarted;

	UPROPERTY(VisibleAnywhere, BlueprintReadWrite)
	int32 CurrentKillCount = 0;
	
	// 인벤토리 컴포넌트
	// UPROPERTY(VisibleAnywhere, BlueprintReadWrite)
	TArray<FOwnedItemInfo> SavedInventorySlots;

	// UPROPERTY(VisibleAnywhere, BlueprintReadWrite)
	TArray<FOwnedItemInfo> SavedQuickSlots;

	// 스탯 컴포넌트 -> 캐릭터가 생성되며 컴포넌트가 초기화 될때 같이 초기화하므로 필요 없을듯
	FWOMCharacterStat SavedCharacterStat;
	
	UPROPERTY(VisibleAnywhere, BlueprintReadOnly)
	float CurrentHP;

	UPROPERTY(VisibleAnywhere, BlueprintReadOnly)
	float CurrentStamina;
	
	// 레벨 간에 유지될 임시 버프 보관소
	UPROPERTY()
	TMap<EItemEffectType, FSaveBuffInfo> SavedBuffs;
	
	void Reset()
	{
		// PlayerLocation = FVector::ZeroVector;
		// PlayerRotation = FRotator::ZeroRotator;
		// CurrentHP = 0.0f;
		SavedWeaponLevel = 0;
		
		CurrentCompletedQuestNumber = 0;
		CurrentQuestState = EQuestState::NotStarted;
		CurrentKillCount = 0;
		
		SavedInventorySlots.Empty();
		SavedQuickSlots.Empty();
		
		SavedCharacterStat = FWOMCharacterStat();
		
		CurrentHP = 0.0f;
		CurrentStamina = 0.0f;
		
		SavedBuffs.Empty();
	}
};