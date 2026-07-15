// Fill out your copyright notice in the Description page of Project Settings.

#pragma once

#include "CoreMinimal.h"
#include "Engine/DataAsset.h"
#include "Player/GameData/WOMCharacterUtil.h"
#include "WOM_GS_ComboActionData.generated.h"

/**
 * 
 */

// 콤보 간선 (어떤 입력 -> 어떤 섹션)
USTRUCT(BlueprintType)
struct FComboTransitionGS
{
	GENERATED_BODY()

	// 들어온 입력
	UPROPERTY(EditAnywhere, BlueprintReadWrite)
	EAttackInputType InputType = EAttackInputType::None;

	// 다음 애니메이션 섹션이 아닌 다음 상태 ID
	UPROPERTY(EditAnywhere, BlueprintReadWrite)
	FName NextStateID = TEXT("Idle");
};

// 콤보 노드 (현재 상태 데이터)
USTRUCT(BlueprintType)
struct FComboNodeDataGS
{
	GENERATED_BODY()

	// 기존의 섹션 이름(FName) 대신, 이 상태에서 재생할 몽타주
	UPROPERTY(EditAnywhere, BlueprintReadWrite)
	TObjectPtr<UAnimMontage> ComboMontage;
	
	// 이 상태에서 가능한 다음 콤보 경로들
	// 예: 좌클릭을 하면 "Combo_L_2"로 가고, 우클릭을 하면 "Combo_R_1"로 간다.
	UPROPERTY(EditAnywhere, BlueprintReadWrite)
	TArray<FComboTransitionGS> NextTransitions;

	// 입력 유효 프레임 (이 프레임 이후부터 입력을 버퍼에 저장하거나 인정)
	UPROPERTY(EditAnywhere, BlueprintReadWrite)
	float EffectiveFrameCount;

	// (선택 사항) 콤보 입력 만료 프레임 (이 프레임이 지나면 콤보 실패/종료)
	//UPROPERTY(EditAnywhere, BlueprintReadWrite)
	//float ExpirationFrameCount;
};

UCLASS()
class MONSTERWORLD_API UWOM_GS_ComboActionData : public UPrimaryDataAsset
{
	GENERATED_BODY()

public:
	UPROPERTY(EditAnywhere, Category = "ComboData")
	float FrameRate = 30.0f;

	// TMap을 사용하여 현재 섹션 이름을 키(Key)로, 해당 노드 데이터를 값(Value)으로 저장
	// TMap을 통해 O(1)으로 다음 콤보 데이터를 즉시 찾을 수 있어 탐색 효율 극대화
	UPROPERTY(EditAnywhere, Category = "ComboData")
	TMap<FName, FComboNodeDataGS> ComboGraph;
};
