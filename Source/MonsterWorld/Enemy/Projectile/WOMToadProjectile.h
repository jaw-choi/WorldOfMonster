// Fill out your copyright notice in the Description page of Project Settings.

#pragma once

#include "CoreMinimal.h"
#include "GameFramework/Actor.h"
#include "WOMToadProjectile.generated.h"

UCLASS()
class MONSTERWORLD_API AWOMToadProjectile : public AActor
{
	GENERATED_BODY()

public:
	AWOMToadProjectile();

	void Launch(FVector InVelocity, AController* InInstigator, float InDamage);

protected:
	UPROPERTY(VisibleAnywhere)
	TObjectPtr<class USphereComponent> CollisionComp;

	UPROPERTY(VisibleAnywhere)
	TObjectPtr<class UNiagaraComponent> FlightComp;

	UPROPERTY(VisibleAnywhere)
	TObjectPtr<class UProjectileMovementComponent> ProjectileMovement;

	UPROPERTY(EditAnywhere, Category = "Combat")
	TObjectPtr<class UNiagaraSystem> ImpactEffect;

	UFUNCTION()
	void OnProjectileStopped(const FHitResult& ImpactResult);

	UFUNCTION()
	void OnOverlap(UPrimitiveComponent* OverlappedComp, AActor* OtherActor, UPrimitiveComponent* OtherComp,
		int32 OtherBodyIndex, bool bFromSweep, const FHitResult& SweepResult);

private:
	float Damage = 0.0f;
	TWeakObjectPtr<AController> DamageInstigator;
	bool bHasDamaged = false;
};
