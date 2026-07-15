// Fill out your copyright notice in the Description page of Project Settings.

#pragma once

#include "CoreMinimal.h"
#include "UObject/NoExportTypes.h"
#include "Player/GameData/WOMCharacterStat.h"
#include "Player/GameData/WOMCharacterUtil.h"
#include "Player/Item/WOMItemData.h"
#include "Player/GameData/WOMWeaponUpgradeData.h"
#include "Player/GameData/WOMQuestData.h"
#include "Player/GameData/WOMTutorialData.h"
#include "Player/GameData/WOMCharacterUtil.h"
#include "WOMGameSingleton.generated.h"

struct FWOMQuestData;
/**
 * 
 */
UCLASS()
class MONSTERWORLD_API UWOMGameSingleton : public UObject
{
	GENERATED_BODY()

public:
	UWOMGameSingleton();

	// 레벨을 인덱스로 사용해 스텟을 가져오는 Getter
	FWOMCharacterStat GetCharacterStat(EWOMCharacterType InCharacterType) const;

	// 아이템 데이터를 가져오는 Getter
	FWOMItemData GetItemData(FName ItemID) const;

	// 현재 무기 레벨에 맞는 무기 업그레이드 정보를 가져오는 Getter
	bool GetWeaponUpgradeData(int32 CurrentWeaponLevel, FWOMWeaponUpgradeData& OutData) const;

	//퀘스트 데이터를 받아오는 Getter
	bool GetQuestData(int32 QuestID, FWOMQuestData& OutData) const;
	
	bool GetTutorialData(int32 TutorialID, FWOMTutorialData& OutData) const;

	// 싱글톤 Getter
	static UWOMGameSingleton& Get();

	void RegisterHUD(class UWOMHUDWidget* InHUDWidget);

	void AddLogOnHUD(const FString& LogMessage, const FLinearColor LogColor = FLinearColor::White);

	FString MakePath(const FString& ResourcePath, const FString& ResourceName);

	FORCEINLINE EWOMCharacterType GetCharacterType() const { return CharacterType; }

	// Setter
	FORCEINLINE void SetCharacterType(EWOMCharacterType InCharacterType) { CharacterType = InCharacterType; }

	void ClearComboUIOnHUD();
	
	void AddComboUIOnHUD(TSoftObjectPtr<UTexture2D> KeyIcon, const FString& AttackName);
	
public:
	bool MarkTutorialAsViewed(int32 TutorialID);
	
private:
	// 스탯을 배열로 관리
	TArray<FWOMCharacterStat> CharacterStatTable;

	// 아이템 데이터를 관리하는 Map
	TMap<FName, FWOMItemData> ItemDataTable;

	// 무기 업그레이드용 정보 관리 배열 
	TArray<FWOMWeaponUpgradeData> WeaponUpgradeDataTable;

	// 플레이어의 HUD
	TWeakObjectPtr<class UWOMHUDWidget> HUDWidget;

	// 플레이할 캐릭터 타입
	EWOMCharacterType CharacterType = EWOMCharacterType::Max;

	// 데이터를 캐싱할 맵
	UPROPERTY()
	TMap<FName, UObject*> ResourceMap;

	UPROPERTY()
	TMap<int32, FWOMQuestData> QuestDataTable;
	
	UPROPERTY()
	TMap<int32, FWOMTutorialData> TutorialDataTable;
	
	TSet<int32>ViewedTutorials;

public:
	// 다양한 타입(T)을 로드하기 위한 템플릿 함수
	// 템플릿 함수의 구현부(Body)는 반드시 헤더 파일(.h) 안에 작성해야 컴파일 에러가 나지 않습니다.
	template <typename T>
	T* GetOrLoadObject(const FName& ResourcePath)
	{
		// 1. TMap에 이미 데이터가 있는지 (캐시 히트) 검색합니다.
		if (UObject** FoundObj = ResourceMap.Find(ResourcePath))
		{
			// 찾았다면, 우리가 원하는 타입(T)으로 안전하게 캐스팅하여 반환합니다.
			if (T* TypedObj = Cast<T>(*FoundObj))
			{
				// UE_LOG(LogTemp, Log, TEXT("캐시에서 에셋을 불러왔습니다: %s"), *ResourcePath.ToString());
				return TypedObj;
			}
		}

		// 2. TMap에 없다면 (캐시 미스), 새로 로드합니다.
		// LoadObject는 동기 방식 로드 함수입니다.
		T* LoadedObj = LoadObject<T>(nullptr, *ResourcePath.ToString());

		// 3. 로드에 성공했다면 Map에 저장(캐싱)하고 반환합니다.
		if (LoadedObj)
		{
			ResourceMap.Add(ResourcePath, LoadedObj);
			// UE_LOG(LogTemp, Log, TEXT("새 에셋을 로드하고 캐시에 저장했습니다: %s"), *ResourcePath.ToString());
			return LoadedObj;
		}

		// 경로가 틀렸거나 로드에 실패한 경우
		UE_LOG(LogTemp, Error, TEXT("에셋 로드 실패! 경로를 확인하세요: %s"), *ResourcePath.ToString());
		return nullptr;
	}

	template <typename T>
	TSubclassOf<T> GetOrLoadClass(const FName& ResourcePath)
	{
		// 캐시 검색 (기존 ResourceMap이 UObject*를 저장한다면 호환 가능)
		if (UObject** FoundObj = ResourceMap.Find(ResourcePath))
		{
			if (UClass* FoundClass = Cast<UClass>(*FoundObj))
			{
				return FoundClass; // TSubclassOf로 자동 변환됨
			}
		}

		// 핵심: LoadObject가 아니라 LoadClass를 사용합니다!
		UClass* LoadedClass = LoadClass<T>(nullptr, *ResourcePath.ToString());

		if (LoadedClass)
		{
			ResourceMap.Add(ResourcePath, LoadedClass);
			return LoadedClass;
		}

		UE_LOG(LogTemp, Error, TEXT("클래스 로드 실패! %s"), *ResourcePath.ToString());
		return nullptr;
	}
};
