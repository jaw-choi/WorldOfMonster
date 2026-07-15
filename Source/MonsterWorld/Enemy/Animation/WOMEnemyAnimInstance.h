// Fill out your copyright notice in the Description page of Project Settings.

#pragma once

#include "CoreMinimal.h"
#include "Animation/AnimInstance.h"
#include "Enemy/Enum/MonsterEnums.h"
#include "WOMEnemyAnimInstance.generated.h"

/**
 * 
 */
UCLASS()
class MONSTERWORLD_API UWOMEnemyAnimInstance : public UAnimInstance
{
	GENERATED_BODY()
public:
	UWOMEnemyAnimInstance();
	FORCEINLINE AActor* GetTargetActor() { return TargetActor; }
	FORCEINLINE void SetTargetActor(AActor* Target) { this->TargetActor = Target; }
public:
	FORCEINLINE void SetMovementSpeed(float Speed) { MovementSpeed = Speed; }
	FORCEINLINE void SetMovementState(EMovementState State) { this->MovementState = State; }
	FORCEINLINE void SetBossDragonState(EBossDragonState State) { this->BossDragonState = State; }
protected:

	// 애니메이션 초기화될 때 호출되는 함수.
	virtual void NativeInitializeAnimation() override;

	// 애니메이션을 업데이트할 때마다(틱 마다) 실행되는 함수.
	virtual void NativeUpdateAnimation(float DeltaSeconds) override;
	
	// 오너를 저장해두고 재활용.
	UPROPERTY(VisibleAnywhere, BlueprintReadOnly, Category = "Character")
	TObjectPtr<class ACharacter> Owner;

	UPROPERTY(VisibleAnywhere, BlueprintReadOnly, Category = "Character")
	TObjectPtr<class UCharacterMovementComponent> Movement;

	// Idle - Move 전환을 위해 사용할 속도.
	UPROPERTY(VisibleAnywhere, BlueprintReadOnly, Category = "Character")
	FVector Velocity;

	// 이동 빠르기 (블렌드 스페이스에 적용).
	UPROPERTY(VisibleAnywhere, BlueprintReadOnly, Category = "Character")
	float GroundSpeed;
	
	UPROPERTY(VisibleAnywhere, BlueprintReadOnly, Category = "Character")
	float Angle;

	// 이동하는지 멈춰있는지 확인하는 변수.
	UPROPERTY(VisibleAnywhere, BlueprintReadOnly, Category = "Character")
	uint8 bIsIdle : 1;

	// 이동 여부를 판단할 때 사용할 문턱 값.
	UPROPERTY(VisibleAnywhere, BlueprintReadOnly, Category = "Character")
	float MovingThreshold;

	// 점프 확인용 변수.
	UPROPERTY(VisibleAnywhere, BlueprintReadOnly, Category = "Character")
	uint8 bIsFalling : 1;

	UPROPERTY(VisibleAnywhere, BlueprintReadOnly, Category = "Character")
	uint8 bIsJumping : 1;

	// 점프 여부를 판단할 때 사용할 문턱 값.
	UPROPERTY(VisibleAnywhere, BlueprintReadOnly, Category = "Character")
	float JumpingThreshold;
	
	UPROPERTY(VisibleAnywhere, BlueprintReadOnly, Category = "Character")
	float MovementSpeed;
	UPROPERTY(VisibleAnywhere, BlueprintReadOnly, Category = "State")
	EBossDragonState BossDragonState;
	UPROPERTY(VisibleAnywhere, BlueprintReadOnly, Category = "State")
	EActionState ActionState;
	UPROPERTY(VisibleAnywhere, BlueprintReadOnly, Category = "State")
	EMovementState MovementState;
	UPROPERTY(VisibleAnywhere, BlueprintReadOnly, Category = "Target")
	TObjectPtr<AActor> TargetActor;
};
