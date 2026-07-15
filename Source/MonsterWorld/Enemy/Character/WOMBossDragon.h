// Fill out your copyright notice in the Description page of Project Settings.

#pragma once

#include "CoreMinimal.h"
#include "Common/CombatInterface.h"
#include "Enemy/Character/WOMEnemyBase.h"
#include "Enemy/Data/BossDragonAttackData.h"
#include "Enemy/Interface/WOMEnemyAIInterface.h"
#include "Engine/StreamableManager.h"
#include "WOMBossDragon.generated.h"

class AWOMCharacterBase;
class UAC_BossDragonAttack;
class UBehaviorTreeComponent;
/**
 * 
 */
DECLARE_DYNAMIC_MULTICAST_DELEGATE(FOnBornEndDelegate);
DECLARE_DYNAMIC_MULTICAST_DELEGATE(FOnAttackEndDelegate);
UCLASS()
class MONSTERWORLD_API AWOMBossDragon : public AWOMEnemyBase, public ICombatInterface
{
	GENERATED_BODY()
public:
	AWOMBossDragon();
public:
	//UFUNCTION()
	//void OnTargetDetected(AActor* Actor, FAIStimulus Stimulus);
	void SetBossDragonState(EBossDragonState State);
	FORCEINLINE EBossDragonState& GetBossDragonState() { return BossDragonState; }
	UFUNCTION(BlueprintCallable, CallInEditor, Category = "Debug")
	void DebugPlayCurrentMontage();
	void PlayBornMontage();
	void PlayAttackMontageByName(const FName& AttackName);
	FName SelectRandomAttack();
	UAnimInstance* GetAnimInstance() const {return AnimInstance;}
	UAnimMontage* GetBornAnimMontage() const {return BornAnimMontage;}
	UAnimMontage* GetCurrentAttackMontage() const { return CurrentAttackData.AttackMontage; }
	UDataTable* GetAttackDataTable() const { return AttackDataTable; }
	FBossAttackData GetCurrentAttackData() const { return CurrentAttackData; }
	UAC_BossDragonAttack* GetAttackComponent(TSubclassOf<UAC_BossDragonAttack> ComponentClass);
protected:
	virtual void BeginPlay() override;
	virtual void Tick( float DeltaTime ) override;
	virtual void PostInitializeComponents() override;
	virtual void EndPlay(const EEndPlayReason::Type EndPlayReason) override;
protected:
	virtual void AttackDamageCheck(const float Damage, AActor* DamageCauser) override;
	virtual bool RequestParry(float Damage, AActor* DamageCauser) override;
	virtual void SetDead() override;
	virtual void NotifyMonsterDeath() override;
protected:
	void OnBornMontageEnd(UAnimMontage* Montage, bool bInterrupted);
	void OnAttackMontageEnd(UAnimMontage* Montage, bool bInterrupted);
	void UpdateMovementState();
	void HandleDamage(float Damage, bool bFromParry = false);
	void OnDissolveComplete();
protected:
	UPROPERTY(VisibleAnywhere, BlueprintReadOnly, Category = "State")
	EBossDragonState BossDragonState;
	UPROPERTY(VisibleAnywhere, BlueprintReadOnly, Category = "Movement")
	float Speed;
	UPROPERTY(VisibleAnywhere, BlueprintReadOnly, Category = "Status")
	float CurHealth = 0.f;
	UPROPERTY(EditAnywhere, BlueprintReadWrite, Category = "Status")
	float MaxHealth = 12000.f;
protected:
	UPROPERTY(EditAnywhere, BlueprintReadWrite, Category="Animation")
	TArray<UAnimMontage*> AttackAnimMontages;
	UPROPERTY(EditAnywhere, BlueprintReadWrite, Category="Animation")
	TObjectPtr<UAnimMontage> BornAnimMontage;
	UPROPERTY(EditAnywhere, BlueprintReadWrite, Category="Animation")
	TObjectPtr<UAnimMontage> DeathAnimMontage;
	UPROPERTY(EditAnywhere, BlueprintReadWrite, Category = "DataTable")
	TObjectPtr<UDataTable> AttackDataTable;
	UPROPERTY(VisibleAnywhere, BlueprintReadOnly, Category="Animation")
	TObjectPtr<UAnimInstance> AnimInstance;
	FBossAttackData CurrentAttackData;
	//store all attack components
	UPROPERTY()
	TMap<TSubclassOf<UAC_BossDragonAttack>, UAC_BossDragonAttack*> MapAttackComponents;
	
	UPROPERTY(VisibleAnywhere, BlueprintReadOnly, Category = "Collision", meta = (AllowPrivateAccess = "true"))
	TObjectPtr<UCapsuleComponent> HitboxCapsule;
protected:
	UPROPERTY(VisibleAnywhere, BlueprintReadOnly, Category="AI")
	class AAIController* AIController;
	// class UAIPerceptionComponent* PerceptionComponent;
	// class UAISenseConfig_Sight* SightConfig;
public:
	UPROPERTY()
	FOnBornEndDelegate OnBornEnd;
	UPROPERTY()
	FOnAttackEndDelegate OnAttackEnd;
private:
	UPROPERTY(EditAnywhere, Category = "Drop")
	TSubclassOf<class AWOMItemDrop> DropClass;
private:
	FTimerHandle DissolveTimerHandle;
	
	UPROPERTY()
	TObjectPtr<AActor> TargetPlayer = nullptr;
public:
	UFUNCTION()
	void OnPlayerPossess(AActor* Character);
};
