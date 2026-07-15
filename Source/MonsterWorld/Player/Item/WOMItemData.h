#pragma once

#include "CoreMinimal.h"
#include "Engine/DataTable.h"
#include "WOMItemType.h"
#include "WOMItemData.generated.h"

USTRUCT(BlueprintType)
struct FWOMItemData : public FTableRowBase
{
	GENERATED_BODY()

public:
	FWOMItemData()
		: ItemType(EItemType::None), MaxStackSize(99),
		  EffectType(EItemEffectType::None), EffectValue(0.0f), EffectDuration(0.0f)
	{
	}

	// --- 기본 정보 ---
	UPROPERTY(EditAnywhere, BlueprintReadWrite, Category = "Item|Basic")
	EItemType ItemType;

	UPROPERTY(EditAnywhere, BlueprintReadWrite, Category = "Item|Basic")
	FText ItemName;

	UPROPERTY(EditAnywhere, BlueprintReadWrite, Category = "Item|Basic")
	FText Description;

	// UI에 띄울 아이콘 (메모리 최적화를 위해 Soft 포인터 사용)
	UPROPERTY(EditAnywhere, BlueprintReadWrite, Category = "Item|Basic")
	TSoftObjectPtr<UTexture2D> ItemIcon;

	// 한 슬롯에 최대로 겹칠 수 있는 개수
	UPROPERTY(EditAnywhere, BlueprintReadWrite, Category = "Item|Basic")
	int32 MaxStackSize;

	// --- 효과 정보 ---
	UPROPERTY(EditAnywhere, BlueprintReadWrite, Category = "Item|Effect")
	EItemEffectType EffectType;

	// 회복량, 버프 증가치 (예: HP 50 회복이면 50.0, 공격력 10 증가면 10.0)
	UPROPERTY(EditAnywhere, BlueprintReadWrite, Category = "Item|Effect")
	float EffectValue;

	// 타이머 버프일 경우 유지 시간 (초)
	UPROPERTY(EditAnywhere, BlueprintReadWrite, Category = "Item|Effect")
	float EffectDuration;
	
	// 아이템 효과
	UPROPERTY(EditAnywhere, BlueprintReadWrite, Category = "Item|Effect")
	TSoftObjectPtr<class UNiagaraSystem> ItemVFX;
};
