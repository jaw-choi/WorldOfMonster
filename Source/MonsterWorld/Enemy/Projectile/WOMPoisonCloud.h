// Fill out your copyright notice in the Description page of Project Settings.

#pragma once

#include "CoreMinimal.h"
#include "GameFramework/Actor.h"
#include "WOMPoisonCloud.generated.h"

UCLASS()
class MONSTERWORLD_API AWOMPoisonCloud : public AActor
{
	GENERATED_BODY()

public:
	AWOMPoisonCloud();

	UPROPERTY(EditAnywhere, Category = "Poison")
	float Radius = 200.f;

	UPROPERTY(EditAnywhere, Category = "Poison")
	float DamagePerTick = 20.f;

	UPROPERTY(EditAnywhere, Category = "Poison")
	float TickInterval = 1.f;

	UPROPERTY(EditAnywhere, Category = "Poison")
	float Lifetime = 5.f;

	FName AttachedSocketName;

protected:
	virtual void BeginPlay() override;
	virtual void Tick(float DeltaTime) override;

private:
	void ApplyPoisonDamage();

	FTimerHandle DamageTimerHandle;
};
