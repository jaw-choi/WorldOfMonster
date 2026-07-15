#pragma once

#include "CoreMinimal.h"
#include "Engine/DataTable.h"
#include "Engine/Texture2D.h" // UTexture2D 사용을 위해 인클루드
#include "WOMWeaponUpgradeData.generated.h"

// 개별 단계별 강화 재료 정보를 담는 구조체
USTRUCT(BlueprintType)
struct FWOMUpgradeMaterialInfo
{
    GENERATED_BODY()

    // n단계에 필요한 아이템 ID
    UPROPERTY(EditAnywhere, BlueprintReadWrite, Category = "Upgrade Material")
    FName ItemID;
    
    // 해당 재료가 몇 개 필요한지 나타내는 수량
    UPROPERTY(EditAnywhere, BlueprintReadWrite, Category = "Upgrade Material")
    int32 RequiredCount = 1;
};

// 만약 이 구조체들을 모아 '무기별 전체 강화 테이블'을 만든다면 아래와 같이 활용할 수 있습니다.
USTRUCT(BlueprintType)
struct FWOMWeaponUpgradeData : public FTableRowBase
{
    GENERATED_BODY()
    
    // 인덱스 매핑의 기준이 될 강화 레벨 (예: 0강 = 0, 1강 = 1 ...)
    UPROPERTY(EditAnywhere, BlueprintReadWrite, Category = "Upgrade")
    int32 UpgradeLevel = 0;
    
    // 각 강화 단계(예: 1강, 2강...)를 Key로 하거나, 배열 인덱스로 단계별 재료 목록을 관리합니다.
    UPROPERTY(EditAnywhere, BlueprintReadWrite, Category = "Upgrade Recipe")
    TArray<FWOMUpgradeMaterialInfo> StepMaterials;
};