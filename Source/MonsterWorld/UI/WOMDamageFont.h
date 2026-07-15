// Fill out your copyright notice in the Description page of Project Settings.

#pragma once

#include "CoreMinimal.h"
#include "GameFramework/Actor.h"
#include "WOMDamageFont.generated.h"

UCLASS()
class MONSTERWORLD_API AWOMDamageFont : public AActor
{
	GENERATED_BODY()

public:
	AWOMDamageFont();
	virtual void Tick(float DeltaTime) override;

	void Init(float Damage);

private:
	UPROPERTY(VisibleAnywhere)
	class UWidgetComponent* WidgetComp;

	UPROPERTY(EditAnywhere, Category = "DamageFont")
	float FloatSpeed = 80.f;

	UPROPERTY(EditAnywhere, Category = "DamageFont")
	float LifeTime = 1.2f;

	float ElapsedTime = 0.f;
};
