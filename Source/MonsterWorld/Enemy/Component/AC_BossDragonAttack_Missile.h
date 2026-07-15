// Fill out your copyright notice in the Description page of Project Settings.

#pragma once

#include "CoreMinimal.h"
#include "Enemy/Component/AC_BossDragonAttack.h"
#include "AC_BossDragonAttack_Missile.generated.h"

class AWOMBossDragon_Missile;
/**
 * 
 */
UCLASS(Blueprintable, BlueprintType)
class MONSTERWORLD_API UAC_BossDragonAttack_Missile : public UAC_BossDragonAttack
{
	GENERATED_BODY()
protected:
	virtual void BeginPlay() override;
public:
	virtual void StartAttack() override;
	virtual void EndAttack() override;
	virtual void TickAttack(float DeltaTime) override;
	virtual void OnNotify(FName NotifyName) override;
	virtual void InitializeFromClassDefaults(TSubclassOf<UAC_BossDragonAttack> AttackClass) override;
protected:
	UPROPERTY(EditDefaultsOnly, BlueprintReadOnly, Category = "Missile Settings")
	TSubclassOf<AWOMBossDragon_Missile> MissileClass;

	UPROPERTY(EditDefaultsOnly, Category = "Missile Settings")
	int32 TotalMissiles = 10;
	
	UPROPERTY(EditDefaultsOnly, Category = "Missile Settings")
	float SpawnInterval = 0.5f;
private:
	UPROPERTY()
	TArray<TObjectPtr<AWOMBossDragon_Missile>> SpawnedMissiles;
	
	UPROPERTY()
	AActor* TargetPlayer = nullptr;
	
	void SpawnSingleMissile();

	FTimerHandle MissileTimerHandle;
	int32 SpawnedCount = 0;
};
