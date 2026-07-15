// Fill out your copyright notice in the Description page of Project Settings.

#pragma once

#include "CoreMinimal.h"
#include "GameFramework/Actor.h"
#include "WOMBossDragonStage.generated.h"

//delegate for state changes
DECLARE_DELEGATE(FOnStateChangedDelegate)

UENUM()
enum class EBossDragonStageState : uint8
{
	Ready = 0,
	Spawn,
	Fight,
	Clear
};
UCLASS()
class MONSTERWORLD_API AWOMBossDragonStage : public AActor
{
	GENERATED_BODY()
	
public:	
	// Sets default values for this actor's properties
	AWOMBossDragonStage();

protected:
	// Called when the game starts or when spawned
	virtual void BeginPlay() override;

public:	
	// Called every frame
	virtual void Tick(float DeltaTime) override;
protected:
	virtual void OnConstruction(const FTransform& Transform) override;
protected:
	UPROPERTY(VisibleAnywhere, Category="Stage")
	TObjectPtr<class UStaticMeshComponent> StageMesh;
	UPROPERTY(VisibleAnywhere, Category="Stage")
	TObjectPtr<class UBoxComponent> SpawnBossTriggerBox;
	UFUNCTION()
	void OnSpawnBossTriggerBeginOverlap(UPrimitiveComponent* OverlappedComponent,AActor* OtherActor,UPrimitiveComponent* OtherComp,int32 OtherBodyIndex,bool bFromSweep,const FHitResult& SweepResult);
	void OnBossDragonSpawn();
protected:
	UPROPERTY(EditAnywhere, Category="Stage")
	EBossDragonStageState CurrentStageState;
	
	void SetStageState(EBossDragonStageState NewState);
	void SetReady();
	void SetSpawn();
	void SetClear();
	
	TMap<EBossDragonStageState, FOnStateChangedDelegate> StateChangedDelegateMap;
	
protected:
	UFUNCTION()
	void OnBossDestroy(AActor* DestroyActor);
	UPROPERTY(EditAnywhere, Category="Fight")
	TSubclassOf<class AWOMBossDragon> BossDragonClass;
	UPROPERTY(VisibleAnywhere, BlueprintReadOnly, Category="Stage")
	TObjectPtr<class AWOMBossDragon> BossDragon;
};
