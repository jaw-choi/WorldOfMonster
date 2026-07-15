// Fill out your copyright notice in the Description page of Project Settings.

#pragma once

#include "CoreMinimal.h"
#include "Components/ActorComponent.h"
#include "Player/GameData/WOMCharacterStat.h"
#include "Player/GameData/WOMCharacterUtil.h"
#include "Player/Item/WOMItemData.h"
#include "Player/GameData/WOMCharacterSaveData.h"
#include "WOMCharacterStatComponent.generated.h"

// 델리게이트 선언
DECLARE_MULTICAST_DELEGATE(FOnHPZeroDelegate);
DECLARE_MULTICAST_DELEGATE_OneParam(FOnHPChanged, float /*CurrentHP*/);
DECLARE_MULTICAST_DELEGATE_OneParam(FOnStaminaChanged, float /*CurrentStamina*/);
DECLARE_MULTICAST_DELEGATE_OneParam(FOnMaxHPChanged, float /*MaxHP*/);
DECLARE_MULTICAST_DELEGATE_OneParam(FOnMaxStaminaChanged, float /*MaxStamina*/);

UCLASS(ClassGroup=(Custom), meta=(BlueprintSpawnableComponent))
class MONSTERWORLD_API UWOMCharacterStatComponent : public UActorComponent
{
	GENERATED_BODY()

public:
	// Sets default values for this component's properties
	UWOMCharacterStatComponent();

protected:
	// 컴포넌트가 초기화될 때 호출되는 함수
	virtual void InitializeComponent() override;

public:
	// Getter
	FORCEINLINE FWOMCharacterStat GetCharacterStat() const { return Stat; }
	FORCEINLINE float GetCurrentHP() const { return CurrentHP; }
	FORCEINLINE float GetCurrentStamina() const { return CurrentStamina; }
	FORCEINLINE float GetMaxStamina() const { return Stat.MaxStamina; }
	FORCEINLINE float GetAttackDamage() const { return Stat.Attack; }
	FORCEINLINE float GetDefense() const { return Stat.Defense; }
	FORCEINLINE float GetAttackSpeed() const { return Stat.AttackSpeed; }
	FORCEINLINE const TMap<EItemEffectType, FActiveBuffInfo>& GetActiveBuffs() const { return ActiveBuffs; } 
	
	void SetBaseStat(const EWOMCharacterType& CharacterType);
	
	void SetLoadedStat(const FCharacterSaveData& SaveData);
	
	// Setter
	void SetHP(float NewHP);
	void SetStamina(float NewStamina);

	// SS Character
	FORCEINLINE void AddDefense(const float InDefense) { Stat.Defense *= InDefense; }
	FORCEINLINE void SubDefense(const float InDefense) { Stat.Defense /= InDefense; }

	void ApplyDamage(float InDamage);
	
	void PlayVFX(TSoftObjectPtr<class UNiagaraSystem> InVFX);

public:
	// 체력을 모두 소진했을 때 발행할 델리게이트
	FOnHPZeroDelegate OnHPZero;

	// Hp가 변동될 때마다 발행할 델리게이트
	FOnHPChanged OnHPChanged;

	// Stamina가 변동될 때마다 발행할 델리게이트
	FOnStaminaChanged OnStaminaChanged;

	// 최대 체력이 변동될 때마다 발행할 델리게이트
	FOnMaxHPChanged OnMaxHPChanged;

	// 최대 스태미나가 변동될 때마다 발행할 델리게이트
	FOnMaxStaminaChanged OnMaxStaminaChanged;

protected:
	void SetCharacterTypeStat(EWOMCharacterType InCharacterType);

	// 스탯 관련
protected:
	UPROPERTY(VisibleAnywhere, BlueprintReadOnly, Category = "Stat")
	float CurrentHP;

	UPROPERTY(VisibleAnywhere, BlueprintReadOnly, Category = "Stat")
	float CurrentStamina;

	// 플레이어 스탯 데이터
	UPROPERTY(VisibleAnywhere, BlueprintReadOnly, Category = "Stat")
	FWOMCharacterStat Stat;

	// 지속 아이템 사용 관련
public:
	// 인벤토리에서 호출할 버프 적용 함수 (중복이면 false 반환)
	bool ApplyStatBuff(FWOMItemData ItemData);

	void RemoveAllBuffs();
	
protected:
	// 타이머 종료 시 호출될 콜백 함수
	void RemoveStatBuff(EItemEffectType BuffType);

protected:
	// 현재 활성화된 버프들을 관리하는 맵
	UPROPERTY()
	TMap<EItemEffectType, FActiveBuffInfo> ActiveBuffs;
};
