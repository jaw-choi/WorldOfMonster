#pragma once

#include "CoreMinimal.h"
#include "WOMTutorialData.generated.h"

USTRUCT(BlueprintType)
struct FWOMTutorialData : public FTableRowBase
{
	GENERATED_BODY()
	
	//퀘스트 정보
	UPROPERTY(EditAnywhere, BlueprintReadWrite)
	int32 TutorialIndex;
	
	UPROPERTY(EditAnywhere, BlueprintReadWrite)
	FString TutorialName;

	UPROPERTY(EditAnywhere, BlueprintReadWrite)
	TSoftObjectPtr<UTexture2D> TutorialImage;
	
	UPROPERTY(EditAnywhere, BlueprintReadWrite)
	FString TutorialContent;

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