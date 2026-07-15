#pragma once

#include "CoreMinimal.h"
#include "Engine/EngineTypes.h"
#include "CombatInfo.generated.h"

USTRUCT(BlueprintType)
struct FAttackProfile
{
	GENERATED_BODY()
	UPROPERTY(EditAnywhere, BlueprintReadWrite, Category="Combat")
	float BaseDamage = 10.f;
	UPROPERTY(EditAnywhere, BlueprintReadWrite, Category = "Combat")
	float DamageMultiplier = 1.0f;
	UPROPERTY(EditAnywhere, BlueprintReadWrite, Category="Combat")
	float HitSphereRadius = 20.f;
	UPROPERTY(EditAnywhere, BlueprintReadWrite, Category="Combat")
	FName StartSocket = "WeaponCollisionStart";
	UPROPERTY(EditAnywhere, BlueprintReadWrite, Category="Combat")
	FName EndSocket = "WeaponCollisionEnd";
	UPROPERTY(EditAnywhere, BlueprintReadWrite, Category="Combat")
	TArray<TEnumAsByte<EObjectTypeQuery>> HittableObjectTypes = {EObjectTypeQuery::ObjectTypeQuery3};//PAWN
};