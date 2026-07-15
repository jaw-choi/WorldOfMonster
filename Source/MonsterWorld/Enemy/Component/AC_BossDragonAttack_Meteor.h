// Fill out your copyright notice in the Description page of Project Settings.

#pragma once

#include "CoreMinimal.h"
#include "Enemy/Component/AC_BossDragonAttack.h"
#include "AC_BossDragonAttack_Meteor.generated.h"

class AWOMBossDragon_MeteorProjectile;
/**
 * 
 */
UCLASS(Blueprintable, BlueprintType)
class MONSTERWORLD_API UAC_BossDragonAttack_Meteor : public UAC_BossDragonAttack
{
public:

private:
	GENERATED_BODY()
public:
	virtual void StartAttack() override;
	virtual void EndAttack() override;
	virtual void TickAttack(float DeltaTime) override;
	virtual void OnNotify(FName NotifyName) override;
	virtual void InitializeFromClassDefaults(TSubclassOf<UAC_BossDragonAttack> AttackClass) override;
protected:
	
protected:
	// 에디터에서 할당할 메테오 프로젝타일 블루프린트 클래스
	UPROPERTY(EditDefaultsOnly, BlueprintReadOnly, Category = "Meteor Settings")
	TSubclassOf<AWOMBossDragon_MeteorProjectile> MeteorClass;

	// 공격 범위 및 높이 설정
	UPROPERTY(EditDefaultsOnly, Category = "Meteor Settings")
	float SpawnRadius = 1000.0f;

	UPROPERTY(EditDefaultsOnly, Category = "Meteor Settings")
	float SpawnHeight = 1500.0f;

	UPROPERTY(EditDefaultsOnly, Category = "Meteor Settings")
	int32 TotalMeteors = 100;

	UPROPERTY(EditDefaultsOnly, Category = "Meteor Settings")
	float SpawnInterval = 0.1f;

private:
	// 실제 랜덤 위치를 계산해 메테오를 1개 스폰하는 내부 함수
	void SpawnSingleMeteor();

	FTimerHandle MeteorTimerHandle;
	int32 SpawnedCount = 0;
};
