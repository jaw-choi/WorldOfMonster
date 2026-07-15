// Fill out your copyright notice in the Description page of Project Settings.

#pragma once

#include "CoreMinimal.h"
#include "GameFramework/Actor.h"
#include "WOMBossDragon_Spike.generated.h"

class UBoxComponent;
class UNiagaraSystem;
class USphereComponent;

UCLASS()
class MONSTERWORLD_API AWOMBossDragon_Spike : public AActor
{
	GENERATED_BODY()
	
public:	
	// Sets default values for this actor's properties
	AWOMBossDragon_Spike();

protected:
	// Called when the game starts or when spawned
	virtual void BeginPlay() override;

public:	
	// Called every frame
	virtual void Tick(float DeltaTime) override;
protected:
	UFUNCTION()
	void OnSpikeOverlap(UPrimitiveComponent* OverlappedComponent, AActor* OtherActor, UPrimitiveComponent* OtherComp, int32 OtherBodyIndex, bool bFromSweep, const FHitResult& SweepResult);
	
	UFUNCTION()
	void OnSpikeHit(UPrimitiveComponent* HitComponent, AActor* OtherActor, UPrimitiveComponent* OtherComp, FVector NormalImpulse, const FHitResult& Hit);

public:
	void ActivateSpike();
private:
	void ActivateDamage();
	void DeactivateDamage();
	void SelfDestroy();
private:
	UPROPERTY(VisibleAnywhere, BlueprintReadOnly, Category = "Components", meta = (AllowPrivateAccess = "true"))
	UStaticMeshComponent* SpikeMesh;
	
	UPROPERTY(VisibleAnywhere, BlueprintReadOnly, Category = "Components", meta = (AllowPrivateAccess = "true"))
	UBoxComponent* CollisionComp;
	
	UPROPERTY(EditDefaultsOnly, BlueprintReadOnly, Category = "FX", meta = (AllowPrivateAccess = "true"))
	UNiagaraSystem* FXSystem;

	UPROPERTY(EditDefaultsOnly, BlueprintReadOnly, Category = "Spike Settings", meta = (AllowPrivateAccess = "true"))
	float BaseDamage = 30.f;

	UPROPERTY(EditDefaultsOnly, BlueprintReadOnly, Category = "Spike Settings", meta = (AllowPrivateAccess = "true"))
	float AttackDelay = 2.f;
	
	UPROPERTY(EditDefaultsOnly, BlueprintReadOnly, Category = "Spike Settings", meta = (AllowPrivateAccess = "true"))
	float DamageDuration = 0.1f;
	
	UPROPERTY(EditDefaultsOnly, BlueprintReadOnly, Category = "Spike Settings", meta = (AllowPrivateAccess = "true"))
	float LifeTime = 4.f;

	UPROPERTY(EditDefaultsOnly, BlueprintReadOnly, Category = "Spike Settings", meta = (AllowPrivateAccess = "true"))
	float RiseSpeed = 20.f;
	
	UPROPERTY(EditDefaultsOnly, BlueprintReadOnly, Category = "Spike Settings", meta = (AllowPrivateAccess = "true"))
	float TargetHeight = 260.f;
	
	FTimerHandle DamageEnableTimerHandle;
	FTimerHandle DamageDisableTimerHandle;
	FTimerHandle DestroyTimerHandle;
	
private:
	FVector TargetLocation = FVector::ZeroVector;
	bool bIsRising = false;
	
};
