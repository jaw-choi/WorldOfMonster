#pragma once

#include "CoreMinimal.h"
#include "Engine/DataTable.h"
#include "Enemy/Enum/MonsterEnums.h"
#include "WOMQuestData.generated.h"

USTRUCT(BlueprintType)
struct FWOMQuestData : public FTableRowBase
{
	GENERATED_BODY()
	
	//퀘스트 정보
	UPROPERTY(EditAnywhere, BlueprintReadWrite)
	int32 QuestIndex;
	
	UPROPERTY(EditAnywhere, BlueprintReadWrite)
	FString QuestName;

	UPROPERTY(EditAnywhere, BlueprintReadWrite)
	FString QuestTarget;
	
	UPROPERTY(EditAnywhere, BlueprintReadWrite)
	FString QuestDescription;
	
	//대화정보
	UPROPERTY(EditAnywhere, BlueprintReadWrite)
	TArray<FText> DialogLines;
	
	UPROPERTY(EditAnywhere, BlueprintReadWrite)
	TArray<TSoftObjectPtr<class USoundBase>> DialogSound;
	
	UPROPERTY(EditAnywhere, BlueprintReadWrite)
	TArray<TSoftObjectPtr<UTexture2D>> DialogNPCImage;
	
	UPROPERTY(EditAnywhere, BlueprintReadWrite)
	FString NPCName;
	
	//목표 정보
	UPROPERTY(EditAnywhere, BlueprintReadWrite)
	EMonsterType TargetMonsterType;
	
	UPROPERTY(EditAnywhere, BlueprintReadWrite)
	int32 TargetNumber;
	
	//보상 정보
	UPROPERTY(EditAnywhere, BlueprintReadWrite)
	FName ItemIndex;
	
	UPROPERTY(EditAnywhere, BlueprintReadWrite)
	int32 ItemCount;
	
	/**
	 * @Brief: 길안내 정보 \n
	 * @note: 1. 언리얼 엔진 에디터의 데이터 테이블에 태그를 입력합니다. \n 
	 * 2. 레벨에 원하는 위치에 TargetActor를 배치한 후, Details 패널에서 Actor|Tag 항목에 데이터 테이블과 일치하는 태그를 입력합니다.
	 */ 
	UPROPERTY(EditAnywhere, BlueprintReadWrite, Category="Navigation")
	FName GuideTargetTag;

	/** 액터가 로드되지 않았을 때를 대비한 목표 좌표 */
	UPROPERTY(EditAnywhere, BlueprintReadWrite, Category="Navigation")
	FVector GuideTargetLocation;
};