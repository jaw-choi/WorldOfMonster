// Fill out your copyright notice in the Description page of Project Settings.


#include "WOMGameSingleton.h"

#include "Player/UI/WOMHUDWidget.h"

UWOMGameSingleton::UWOMGameSingleton()
{
	// 데이터 테이블 애셋 로드
	static ConstructorHelpers::FObjectFinder<UDataTable> StatTableRef(
		TEXT("/Game/Player/GameData/WOMCharacterStatTable.WOMCharacterStatTable")
	);

	// 애셋 로드 성공시 설정
	if (StatTableRef.Succeeded())
	{
		// UDataTable 변수 저장
		const UDataTable* DataTable = StatTableRef.Object;
		// 유효성 검사
		ensureAlways(DataTable->GetRowMap().Num() > 0);

		// Value 값만 배열에 저장하기 위한 배열
		TArray<uint8*> ValueArray;

		// Value 값만 배열에 저장
		DataTable->GetRowMap().GenerateValueArray(ValueArray);

		// 알고리즘을 활용해 원하는 타입으로 변환
		Algo::Transform(ValueArray, CharacterStatTable,
		                [](uint8* Value)
		                {
			                return *reinterpret_cast<FWOMCharacterStat*>(Value);
		                }
		);
	}

	static ConstructorHelpers::FObjectFinder<UDataTable> ItemTableRef(
		TEXT("/Game/Player/GameData/WOMItemDataTable.WOMItemDataTable")
	);

	if (ItemTableRef.Succeeded())
	{
		const UDataTable* DataTable = ItemTableRef.Object;
		ensureAlways(DataTable->GetRowMap().Num() > 0);

		// RowMap(TMap<FName, uint8*>)을 순회하며 ItemDataTable에 복사
		for (auto& Pair : DataTable->GetRowMap())
		{
			FName RowName = Pair.Key;
			FWOMItemData* Data = reinterpret_cast<FWOMItemData*>(Pair.Value);
			if (Data)
			{
				ItemDataTable.Add(RowName, *Data);
			}
		}
	}
	
	static ConstructorHelpers::FObjectFinder<UDataTable> WeaponUpgradeDataTableRef(
		TEXT("/Game/Player/GameData/WOMWeaponUpgradeDataTable.WOMWeaponUpgradeDataTable")
	);

	if (WeaponUpgradeDataTableRef.Succeeded())
	{
		const UDataTable* DataTable = WeaponUpgradeDataTableRef.Object;
		const int32 TotalRows = DataTable->GetRowMap().Num();

		if (ensureAlways(TotalRows > 0))
		{
			// 데이터 테이블 개수만큼 TArray 크기를 미리 확보하고 빈 데이터로 채우기
			WeaponUpgradeDataTable.SetNum(TotalRows);

			// 데이터 테이블을 순회하며 레벨에 맞는 인덱스에 직접 할당
			for (const auto& Pair : DataTable->GetRowMap())
			{
				FWOMWeaponUpgradeData* Data = reinterpret_cast<FWOMWeaponUpgradeData*>(Pair.Value);
				if (Data)
				{
					int32 TargetIndex = Data->UpgradeLevel;

					// 인덱스 오버플로우 방지를 위한 안전성 검사 후 데이터 복사
					if (WeaponUpgradeDataTable.IsValidIndex(TargetIndex))
					{
						WeaponUpgradeDataTable[TargetIndex] = *Data;
					}
					else
					{
						UE_LOG(LogTemp, Error, TEXT("강화 레벨 인덱스(%d)가 배열 범위를 벗어났습니다!"), TargetIndex);
					}
				}
			}
		}
	}
	
	static ConstructorHelpers::FObjectFinder<UDataTable> QuestDataTableRef(
		TEXT("/Game/Player/GameData/WOMQuestDataTable.WOMQuestDataTable")
	);
	
	if (QuestDataTableRef.Succeeded())
	{
		const UDataTable* DataTable = QuestDataTableRef.Object;
		const int32 TotalRows = DataTable->GetRowMap().Num();
		
		if (ensureAlways(TotalRows > 0))
		{
			// 데이터 테이블의 RowMap을 순회
			for (const auto& Pair : DataTable->GetRowMap())
			{
				// 데이터를 우리가 만든 구조체 타입으로 형변환
				FWOMQuestData* Data = reinterpret_cast<FWOMQuestData*>(Pair.Value);
             
				if (Data)
				{
					// 데이터 안에 적힌 QuestIndex를 Key로 하여 Map에 저장
					// 이렇게 하면 QuestIndex가 10번인 데이터를 QuestDataTable[10]으로 바로 찾을 수 있습니다.
					QuestDataTable.Add(Data->QuestIndex, *Data);
				}
			}
          
			//UE_LOG(LogTemp, Log, TEXT("총 %d개의 퀘스트 데이터를 성공적으로 로드했습니다."), QuestDataTable.Num());
		}
		
	}
	
	static ConstructorHelpers::FObjectFinder<UDataTable> TutorialDataTableRef(
		TEXT("/Game/Player/GameData/WOMTutorialDataTable.WOMTutorialDataTable")
	);
	
	if (TutorialDataTableRef.Succeeded())
	{
		const UDataTable* DataTable = TutorialDataTableRef.Object;
		const int32 TotalRows = DataTable->GetRowMap().Num();
		
		if (ensureAlways(TotalRows > 0))
		{
			for (const auto& Pair : DataTable->GetRowMap())
			{
				FWOMTutorialData* Data = reinterpret_cast<FWOMTutorialData*>(Pair.Value);
				if (Data)
				{
					TutorialDataTable.Add(Data->TutorialIndex, *Data);
				}
			}
		}
	}
	
}

FWOMCharacterStat UWOMGameSingleton::GetCharacterStat(EWOMCharacterType InCharacterType) const
{
	// 열거형 값을 int32 인덱스 값으로 형변환 (0, 1, 2 ...)
	int32 TargetIndex = static_cast<int32>(InCharacterType);

	// 인덱스 유효성 검사
	bool Valid = CharacterStatTable.IsValidIndex(TargetIndex);
	return Valid ? CharacterStatTable[TargetIndex] : FWOMCharacterStat();
}

FWOMItemData UWOMGameSingleton::GetItemData(FName ItemID) const
{
	const FWOMItemData* ItemData = ItemDataTable.Find(ItemID);	
	return ItemData ? ItemDataTable[ItemID] : FWOMItemData();
}

bool UWOMGameSingleton::GetWeaponUpgradeData(int32 CurrentWeaponLevel, FWOMWeaponUpgradeData& OutData) const
{
	// 대괄호[] 접근 전에 반드시 인덱스 유효성을 검사
	if (WeaponUpgradeDataTable.IsValidIndex(CurrentWeaponLevel))
	{
		// 참조로 넘어온 변수에 데이터를 복사
		OutData = WeaponUpgradeDataTable[CurrentWeaponLevel];
		return true;
	}

	UE_LOG(LogTemp, Warning, TEXT("요청한 강화 레벨 데이터가 배열에 없습니다: %d 레벨"), CurrentWeaponLevel);
	return false;
}

bool UWOMGameSingleton::GetQuestData(int32 QuestID,FWOMQuestData& OutData) const
{
	const FWOMQuestData* QuestData = QuestDataTable.Find(QuestID);
	if (QuestData)
	{
		OutData = *QuestData;
		return true;
	}
	
	return false;
}

bool UWOMGameSingleton::GetTutorialData(int32 TutorialID, FWOMTutorialData& OutData) const
{
	const FWOMTutorialData* TutorialData = TutorialDataTable.Find(TutorialID);
	if (TutorialData)
	{
		OutData = *TutorialData;
		return true;
	}
	
	return false;
}

UWOMGameSingleton& UWOMGameSingleton::Get()
{
	// 프로젝트 세팅에서 싱글톤으로 지정하면, 엔진 실행 시 GameSingleton 변수에 생성해줌
	UWOMGameSingleton* Singleton = CastChecked<UWOMGameSingleton>(GEngine->GameSingleton);

	if (Singleton)
	{
		return *Singleton;
	}

	// 오류 상황
	UE_LOG(LogTemp, Error, TEXT("Invalid Game Singleton"));

	// 함수 구현을 위해 반환이 필요함
	return *NewObject<UWOMGameSingleton>();
}

void UWOMGameSingleton::RegisterHUD(class UWOMHUDWidget* InHUDWidget)
{
	HUDWidget = InHUDWidget;
}

void UWOMGameSingleton::AddLogOnHUD(const FString& LogMessage, const FLinearColor LogColor)
{
	if (!HUDWidget.IsValid())
	{
		UE_LOG(LogTemp, Error, TEXT("Invalid HUDWidget"));
		return;
	}
	
	HUDWidget->AddLog(LogMessage, LogColor);
}

FString UWOMGameSingleton::MakePath(const FString& ResourcePath, const FString& ResourceName)
{
	return ResourcePath + ResourceName + TEXT(".") + ResourceName;
}

void UWOMGameSingleton::ClearComboUIOnHUD()
{
	if (!HUDWidget.IsValid())
	{
		UE_LOG(LogTemp, Error, TEXT("Invalid HUDWidget"));
		return;
	}
	
	HUDWidget->ClearComboUIList();
	
}

void UWOMGameSingleton::AddComboUIOnHUD(TSoftObjectPtr<UTexture2D> KeyIcon, const FString& AttackName)
{
	if (!HUDWidget.IsValid())
	{
		UE_LOG(LogTemp, Error, TEXT("Invalid HUDWidget"));
		return;
	}
	
	HUDWidget->AddComboUINode(KeyIcon,AttackName);
}

bool UWOMGameSingleton::MarkTutorialAsViewed(int32 TutorialID)
{
	if (ViewedTutorials.Contains(TutorialID))
	{
		return false;
	}
	ViewedTutorials.Add(TutorialID);
	return true;
}
