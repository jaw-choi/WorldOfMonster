// Fill out your copyright notice in the Description page of Project Settings.

#pragma once

#include "CoreMinimal.h"
#include "GameFramework/Actor.h"
#include "WOMBossDragon_Missile.generated.h"

class UProjectileMovementComponent;
class UNiagaraSystem;
class USphereComponent;

UCLASS()
class MONSTERWORLD_API AWOMBossDragon_Missile : public AActor
{
	GENERATED_BODY()
	
public:	
	// Sets default values for this actor's properties
	AWOMBossDragon_Missile();

protected:
	// Called when the game starts or when spawned
	virtual void BeginPlay() override;

public:	
	// Called every frame
	virtual void Tick(float DeltaTime) override;
public:
	UFUNCTION(BlueprintCallable, Category = "Combat")
	void LaunchMissile(AActor* Target);
protected:
	UFUNCTION()
	void OnMissileHit(const FHitResult& Hit);
UFUNCTION()
	void OnProjectileStopped(const FHitResult& Hit);
private:
	void SelfDestroy();
private:
	UPROPERTY(VisibleAnywhere, BlueprintReadOnly, Category = "Movement", meta = (AllowPrivateAccess = "true"))
	UProjectileMovementComponent* ProjectileMovement;
	
	UPROPERTY(VisibleAnywhere, BlueprintReadOnly, Category = "Components", meta = (AllowPrivateAccess = "true"))
	UStaticMeshComponent* MissileMesh;
	
	UPROPERTY(VisibleAnywhere, BlueprintReadOnly, Category = "Components", meta = (AllowPrivateAccess = "true"))
	USphereComponent* CollisionComp;
	
	UPROPERTY(EditDefaultsOnly, BlueprintReadOnly, Category = "FX", meta = (AllowPrivateAccess = "true"))
	UNiagaraSystem* FXSystem;

	UPROPERTY(EditDefaultsOnly, BlueprintReadOnly, Category = "Missile Settings", meta = (AllowPrivateAccess = "true"))
	float BaseDamage = 30.f;
	
	UPROPERTY(EditDefaultsOnly, BlueprintReadOnly, Category = "Missile Settings", meta = (AllowPrivateAccess = "true"))
	float LifeTime = 4.f;

	UPROPERTY(EditDefaultsOnly, BlueprintReadOnly, Category = "Missile Settings", meta = (AllowPrivateAccess = "true"))
	float MoveSpeed = 1500.f;
	
	UPROPERTY(EditDefaultsOnly, BlueprintReadOnly, Category = "Missile Settings", meta = (AllowPrivateAccess = "true"))
	float TurnSpeed = 10.f;
	
	FTimerHandle DestroyTimerHandle;
	
private:
	float ElapsedTIme = 0.f;//elapsed time after missile launch
	float HomingDelay = 1.5f;
	float RandomOrbitForce = 0.f;
};
