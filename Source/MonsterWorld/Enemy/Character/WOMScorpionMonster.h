// Fill out your copyright notice in the Description page of Project Settings.

#pragma once

#include "CoreMinimal.h"
#include "Enemy/Character/WOMEnemyBase.h"
#include "Engine/StreamableManager.h"
#include "Enemy/Interface/WOMEnemyAIInterface.h"
#include "Animation/AnimMontage.h"
#include "Common/CombatInterface.h"
#include "WOMScorpionMonster.generated.h"

/**
 *
 */
UCLASS()
class MONSTERWORLD_API AWOMScorpionMonster : public AWOMEnemyBase, public IWOMEnemyAIInterface, public ICombatInterface
{
	GENERATED_BODY()
public:
	AWOMScorpionMonster();

	virtual void AttackDamageCheck(const float Damage, AActor* DamageCauser) override;
	virtual bool RequestParry(float Damage, AActor* DamageCauser) override;
	virtual float TakeDamage(float DamageAmount, struct FDamageEvent const& DamageEvent, class AController* EventInstigator, AActor* DamageCauser) override;

protected:
	virtual void BeginPlay() override;
	virtual void PostInitializeComponents() override;
	void NPCMeshLoadCompleted();
	void SetDead() override;

	UPROPERTY(config)
	TArray<FSoftObjectPath> NPCMeshes;

	TSharedPtr<FStreamableHandle> NPCMeshHandle;

	UPROPERTY(VisibleAnywhere, Category = "Combat")
	TObjectPtr<class UAC_CombatSystem> CombatSystem;

	UPROPERTY(EditAnywhere, Category = "AI")
	TObjectPtr<class UAnimMontage> AttackMontage;

	UPROPERTY(EditAnywhere, Category = "AI")
	TObjectPtr<class UAnimMontage> BeatenMontage;

	UPROPERTY(EditAnywhere, Category = "AI")
	TObjectPtr<class UAnimMontage> HeavyFallMontage;

	UPROPERTY(EditAnywhere, Category = "AI")
	TObjectPtr<class UAnimMontage> StunMontage;

	UPROPERTY(EditAnywhere, Category = "AI")
	TObjectPtr<class UAnimMontage> DeathMontage;

	UPROPERTY(EditAnywhere, Category = "AI")
	TObjectPtr<class UAnimMontage> SpawnMontage;

	UPROPERTY(EditAnywhere, Category = "AI")
	TObjectPtr<class UAnimMontage> RoarMontage;

	UPROPERTY(EditAnywhere, Category = "Drop")
	TSubclassOf<class AWOMItemDrop> DropClass;

	UPROPERTY(EditAnywhere, Category = "Stat")
	float MaxHp = 150.f;

	// 이 값 미만의 데미지는 피격 애니메이션(IS_STUNNED)을 발생시키지 않음
	UPROPERTY(EditAnywhere, Category = "Stat")
	float StunThreshold = 0.f;

	UPROPERTY(VisibleAnywhere, BlueprintReadOnly, Category = "Stat")
	float CurrentHp = 0.f;

	void HandleDamage(float Damage, bool bFromParry = false);

	virtual float GetAIPatrolRadius() const override;
	virtual float GetAIDetectRange() const override;
	virtual float GetAIAttackRange() const override;
	virtual float GetAIRotateSpeed() const override;
	virtual void AttackByAI() override;

	UFUNCTION()
	void OnAttackMontageEnded(UAnimMontage* Montage, bool bInterrupted);

	virtual void SetAIAttackDelegate(const FAICharacterAttackFinished& InOnAttackFinished) override;
	FAICharacterAttackFinished OnAttackFinished;
	virtual void NotifyComboActionEnd() override;

public:
	void PlaySpawnAnim(FSimpleDelegate InOnComplete);
	void PlayCombatRoar(FSimpleDelegate InOnComplete);
	virtual void PlayBeatenByAI(bool bHeavyHit, const FAICharacterAttackFinished& InOnFinished) override;
	virtual void PlayStunByAI(const FAICharacterAttackFinished& InOnFinished) override;
	virtual void PlayHeavyFallByAI(const FAICharacterAttackFinished& InOnFinished) override;
	void PlayDeathByAI(const FAICharacterAttackFinished& InOnFinished);

private:
	FAICharacterAttackFinished OnBeatenFinished;
	FAICharacterAttackFinished OnStunFinished;
	FAICharacterAttackFinished OnHeavyFallFinished;
	FAICharacterAttackFinished OnDeathFinished;

	bool bIsOnGround = false;

public:
	// AN_ScorpionRecovery AnimNotify에서 호출 - HeavyFall 몽타주 내 Recovery 시작 시점에 bIsOnGround 리셋
	FORCEINLINE void SetIsOnGround(bool bValue) { bIsOnGround = bValue; }
	FSimpleDelegate OnSpawnComplete;

	UFUNCTION()
	void OnSpawnAnimEnded(UAnimMontage* Montage, bool bInterrupted);

	UFUNCTION()
	void OnCombatRoarEnded(UAnimMontage* Montage, bool bInterrupted);

	FSimpleDelegate OnCombatRoarComplete;

	UFUNCTION()
	void OnBeatenMontageEnded(UAnimMontage* Montage, bool bInterrupted);

	UFUNCTION()
	void OnHeavyFallMontageEnded(UAnimMontage* Montage, bool bInterrupted);

	UFUNCTION()
	void OnStunMontageEnded(UAnimMontage* Montage, bool bInterrupted);

	UFUNCTION()
	void OnDeathMontageEnded(UAnimMontage* Montage, bool bInterrupted);
};
