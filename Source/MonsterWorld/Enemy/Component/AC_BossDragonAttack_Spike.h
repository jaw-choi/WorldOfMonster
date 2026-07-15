// Fill out your copyright notice in the Description page of Project Settings.

#pragma once

#include "CoreMinimal.h"
#include "Enemy/Component/AC_BossDragonAttack.h"
#include "AC_BossDragonAttack_Spike.generated.h"

class AWOMBossDragon_Spike;
UCLASS(Blueprintable, BlueprintType)
class MONSTERWORLD_API UAC_BossDragonAttack_Spike : public UAC_BossDragonAttack
{
	GENERATED_BODY()
protected:
	virtual void BeginPlay() override;
	virtual void EndPlay(const EEndPlayReason::Type EndPlayReason) override;
public:
	virtual void StartAttack() override;
	virtual void EndAttack() override;
	virtual void TickAttack(float DeltaTime) override;
	virtual void OnNotify(FName NotifyName) override;
	virtual void InitializeFromClassDefaults(TSubclassOf<UAC_BossDragonAttack> AttackClass) override;
protected:
	
protected:
	UPROPERTY(EditAnywhere, BlueprintReadWrite, Category = "Audio")
	TObjectPtr<USoundBase> ImpactSound;
	
	UPROPERTY(EditDefaultsOnly, BlueprintReadOnly, Category = "Spike Settings")
	TSubclassOf<AWOMBossDragon_Spike> SpikeClass;

	// 공격 범위 설정
	UPROPERTY(EditDefaultsOnly, Category="Spike Settings")
	float SpawnRadius = 1000.f;
	
	//this should be the same as AttackDelay in WOMBossDragon_Spike
	UPROPERTY(EditDefaultsOnly, Category="Spike Settings")
	float SpikeDelay = 2.f;

	UPROPERTY(EditDefaultsOnly, Category = "Spike Settings")
	int32 TotalSpikes = 30;
	
	UPROPERTY(EditDefaultsOnly, Category = "Spike Settings")
	float InitialOffsetZ = -260.f;
private:
	UPROPERTY()
	TArray<TObjectPtr<AWOMBossDragon_Spike>> SpawnedSpikes;
	
	UPROPERTY()
	AActor* TargetPlayer = nullptr;
	
	void ActivateSpikes();
	void SpawnSpikes();

	FTimerHandle SpikeTimerHandle;
	int32 SpawnedCount = 0;
};
