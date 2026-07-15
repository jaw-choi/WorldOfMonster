#pragma once

#include "CoreMinimal.h"
#include "WOMItemType.generated.h"

#define ITEM_HPPOTION TEXT("Potion_HP")
#define ITEM_MAXHPPOTION TEXT("Buff_MaxHP")
#define ITEM_MAXSTAMINAPOTION TEXT("Buff_Stamina")
#define ITEM_ATTACKPOTION TEXT("Buff_Attack")
#define ITEM_ATTACKSPEEDPOTION TEXT("Buff_AttackSpeed")
#define ITEM_DEFENSEPOTION TEXT("Buff_Defense")
#define INGREDIENT_TOAD TEXT("Ingredient_Toad")
#define INGREDIENT_SCORPION TEXT("Ingredient_Scorpion")
#define INGREDIENT_CHUBBYDRAGON TEXT("Ingredient_ChubbyDragon")
#define BONE_SIBLING TEXT("Bone_Sibling")

// 아이템의 사용 방식(타입)을 구분하는 열거형
UENUM(BlueprintType)
enum class EItemType : uint8
{
	None,
	Material, // 강화 소재 및 채집물 등의 재료 (사용 불가)
	ConsumableInstant, // 사용시 즉발 효과
	ConsumableTimer // 사용시 시간제 즉발 효과 
};

// 실질적으로 어떤 스탯/상태를 건드릴 것인지 구분
UENUM(BlueprintType)
enum class EItemEffectType : uint8
{
	None, // 효과 없음 (재료)
	RecoverHP, // HP 회복
	BuffMaxHP, // 최대 HP 증가
	BuffMaxStamina, // 최대 스테미나 증가
	BuffAttack, // 공격력 증가
	BuffDefense, // 방어력 증가
	BuffAttackSpeed, // 공격속도 증가
	//Antidote,        // 해독 (상태이상 해제)
	//Throwable        // 투척 (폭탄 스폰 등)
};

// 지속 효과 아이템 저장할 구조체
USTRUCT(BlueprintType)
struct FActiveBuffInfo
{
	GENERATED_BODY()

	// 돌고 있는 타이머 핸들
	FTimerHandle TimerHandle;

	// 나중에 빼주기 위해 기억해두는 버프 수치
	float AppliedValue;

	FActiveBuffInfo()
		: AppliedValue(0.0f)
	{
	}

	FActiveBuffInfo(float InValue)
		: AppliedValue(InValue)
	{
	}
};

USTRUCT(BlueprintType)
struct FSaveBuffInfo
{
	GENERATED_BODY()

	UPROPERTY()
	float AppliedValue = 0.0f;

	UPROPERTY()
	float RemainingTime = 0.0f; // 🌟 남은 시간을 초 단위로 저장
};

// 소지 아이템 정보 구조체
USTRUCT(BlueprintType)
struct FOwnedItemInfo
{
	GENERATED_BODY()

	FOwnedItemInfo()
		: ItemID(NAME_None), ItemCount(0)
	{
	}

	FOwnedItemInfo(FName InItemId, uint32 InItemCount)
		: ItemID(InItemId), ItemCount(InItemCount)
	{
	}

	// 어떤 아이템이 들어있는가? (데이터 테이블의 행 이름 또는 DataAsset 포인터)
	UPROPERTY(EditAnywhere, BlueprintReadWrite)
	FName ItemID;

	// 몇 개 들어있는가?
	UPROPERTY(EditAnywhere, BlueprintReadWrite)
	int32 ItemCount;

	// 연산자 오버로딩
	bool operator==(const FOwnedItemInfo& Other) const
	{
		return this->ItemID == Other.ItemID && this->ItemCount == Other.ItemCount;
	}
};
