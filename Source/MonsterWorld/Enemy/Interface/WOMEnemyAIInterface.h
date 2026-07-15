// Fill out your copyright notice in the Description page of Project Settings.

#pragma once

#include "CoreMinimal.h"
#include "UObject/Interface.h"
#include "WOMEnemyAIInterface.generated.h"

DECLARE_DELEGATE(FAICharacterAttackFinished);
// This class does not need to be modified.
UINTERFACE(MinimalAPI)
class UWOMEnemyAIInterface : public UInterface
{
	GENERATED_BODY()
};

/**
 * 
 */
class MONSTERWORLD_API IWOMEnemyAIInterface
{
	GENERATED_BODY()

public:
	virtual float GetAIPatrolRadius() const = 0;
	virtual float GetAIDetectRange() const = 0;
	virtual float GetAIAttackRange() const = 0;
	virtual float GetAIRotateSpeed() const = 0;
	virtual void AttackByAI() = 0;
	virtual void SetAIAttackDelegate(
		const FAICharacterAttackFinished& InOnAttackFinished
	) = 0;
	virtual void PlayBeatenByAI(bool bHeavyHit, const FAICharacterAttackFinished& InOnFinished) {}
	virtual void PlayStunByAI(const FAICharacterAttackFinished& InOnFinished) {}
	virtual void PlayHeavyFallByAI(const FAICharacterAttackFinished& InOnFinished) {}
	virtual void PlayDeathByAI(const FAICharacterAttackFinished& InOnFinished) {}
};
