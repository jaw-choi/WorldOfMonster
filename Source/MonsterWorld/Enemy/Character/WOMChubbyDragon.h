// Fill out your copyright notice in the Description page of Project Settings.

#pragma once

#include "CoreMinimal.h"
#include "Common/CombatInterface.h"
#include "Enemy/Character/WOMEnemyBase.h"
#include "Enemy/Interface/WOMEnemyAIInterface.h"
#include "Perception/AIPerceptionTypes.h"
#include "WOMChubbyDragon.generated.h"

class UWOMEnemyAnimInstance;
class AAIController;
class UAISenseConfig_Sight;
/**
 * 
 */
UCLASS()
class MONSTERWORLD_API AWOMChubbyDragon : public AWOMEnemyBase, public IWOMEnemyAIInterface, public ICombatInterface
{
	GENERATED_BODY()
public:
	AWOMChubbyDragon();

	virtual void AttackDamageCheck(const float Damage, AActor* DamageCauser) override;
	virtual bool RequestParry(float Damage, AActor* DamageCauser) override;
public:
	UFUNCTION()
	void OnTargetDetected(AActor* Actor, FAIStimulus Stimulus);
protected:
	virtual void PostInitializeComponents() override;
	virtual void BeginPlay() override;
	virtual void Tick(float DeltaSeconds) override;
	// virtual void NotifyComboActionEnd() override;
protected://AI interface
	virtual float GetAIPatrolRadius() const;
	virtual float GetAIDetectRange() const;
	virtual float GetAIAttackRange() const;
	virtual float GetAIRotateSpeed() const;
	virtual void AttackByAI();
	virtual void SetAIAttackDelegate(const FAICharacterAttackFinished& InOnAttackFinished) override;
	// 공격 모션이 끝나면 호출되는 이벤트 함수.
	virtual void NotifyComboActionEnd() override;
	
	// // SetAIAttackDelegate 함수로부터 전달받은 델리게이트를 저정할 변수.
	FAICharacterAttackFinished OnAttackFinished;
protected:
	UFUNCTION()
	void OnAttackMontageEnded(UAnimMontage* Montage, bool bInterrupted);
protected:
	void UpdateState();
protected:
	UPROPERTY(VisibleAnywhere, BlueprintReadOnly, Category="AI")
	UAIPerceptionComponent* PerceptionComponent;
	UPROPERTY(EditAnywhere, BlueprintReadWrite, Category = "AI")
	TObjectPtr<UAnimMontage> AttackMontage;

	UPROPERTY(EditAnywhere, Category = "Stat")
	float MaxHp = 100.f;

	UPROPERTY(VisibleAnywhere, BlueprintReadOnly, Category = "Stat")
	float CurrentHp = 0.f;

	void HandleDamage(float Damage);
	
	UAISenseConfig_Sight* SightConfig;
	AAIController* AIController;
	TObjectPtr<UWOMEnemyAnimInstance> AnimInstance;
};
