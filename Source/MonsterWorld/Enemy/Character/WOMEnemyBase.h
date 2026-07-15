// Fill out your copyright notice in the Description page of Project Settings.

#pragma once

#include "CoreMinimal.h"
#include "Enemy/Enum/MonsterEnums.h"
#include "GameFramework/Character.h"
#include "WOMEnemyBase.generated.h"


UCLASS()
class MONSTERWORLD_API AWOMEnemyBase : public ACharacter
{
	GENERATED_BODY()

public:
	// Sets default values for this character's properties
	AWOMEnemyBase();

protected:
	// Called when the game starts or when spawned
	virtual void BeginPlay() override;

public:	
	// Called every frame
	virtual void Tick(float DeltaTime) override;

	// Called to bind functionality to input
	virtual void SetupPlayerInputComponent(class UInputComponent* PlayerInputComponent) override;

	// NPC가 공격이 끝나는 지점을 알 수 있도록 함수 선언.
	virtual void NotifyComboActionEnd();
	
	//몬스터가 죽는 시점(디졸브 등 효과)에 animnotify에서 호출
	virtual void NotifyMonsterDeath();
protected:
	void StartDissolve();
	virtual void SetDead();
	void SpawnDamageFont(float Damage);
	void PlayHitFlash();
	void TryHalfHpFlash(float CurrentHp, float MaxHp);
public:
	FORCEINLINE void SetMovementState(EMovementState State) { MovementState = State; }
public:
	FORCEINLINE EActionState GetActionState() const { return ActionState; }
	FORCEINLINE EMovementState GetMovementState() const { return MovementState; }
protected:
	UPROPERTY(EditAnywhere, BlueprintReadOnly, Category = "Monster")
	EMonsterType MonsterType = EMonsterType::None;

	UPROPERTY(EditAnywhere, Category = "UI")
	TSubclassOf<class AWOMDamageFont> DamageFontClass;

	UPROPERTY(EditAnywhere, Category = "UI")
	TObjectPtr<UMaterialInterface> HitFlashMaterial;

	UPROPERTY(EditAnywhere, Category = "UI")
	TObjectPtr<UMaterialInterface> HalfHpFlashMaterial;

	UPROPERTY(EditAnywhere, Category = "Dissolve")
	float DissolveStartDelay = 8.0f;

	UPROPERTY(EditAnywhere, Category = "Dissolve")
	float DissolveDuration = 2.0f;

	UPROPERTY()
	TArray<TObjectPtr<UMaterialInstanceDynamic>> DissolveMIDs;

	FTimerHandle HitFlashTimerHandle;
	FTimerHandle HalfHpFlashTimerHandle;
	FTimerHandle DissolveStartTimerHandle;
	FTimerHandle DissolveTickTimerHandle;
	float DissolveElapsed = 0.f;
	bool bHalfHpFlashed = false;

	UPROPERTY()
	TObjectPtr<UMaterialInstanceDynamic> HalfHpFlashMID;
	float HalfHpFlashElapsed = 0.f;

	UPROPERTY(VisibleAnywhere, BlueprintReadWrite, Category= "Monster")
	TObjectPtr<USkeletalMeshComponent> SkeletalMesh;
	UPROPERTY(VisibleAnywhere, BlueprintReadOnly, Category= "State")
	EActionState ActionState;
	UPROPERTY(VisibleAnywhere, BlueprintReadOnly, Category= "State")
	EMovementState MovementState;
	
};
