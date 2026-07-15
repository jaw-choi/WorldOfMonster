// Fill out your copyright notice in the Description page of Project Settings.


#include "Enemy/Animation/WOMEnemyAnimInstance.h"

#include "Enemy/Character/WOMEnemyBase.h"
#include "GameFramework/Character.h"
#include "GameFramework/CharacterMovementComponent.h"

UWOMEnemyAnimInstance::UWOMEnemyAnimInstance()
:ActionState(EActionState::Locomotion),
	MovementState(EMovementState::Idle),
	TargetActor(nullptr)
{
	// 이동을 판단할 때 사용할 값.
	MovingThreshold = 3.0f;

	// 점프 중인지 판단할 기준 값.
	JumpingThreshold = 100.0f;
	
}

void UWOMEnemyAnimInstance::NativeInitializeAnimation()
{
	Super::NativeInitializeAnimation();

	// 애니메이션을 소유하는 캐릭터 저장.
	Owner = Cast<ACharacter>(GetOwningActor());

	// 캐릭터 무브먼트 컴포넌트 저장.
	if (Owner)
	{
		Movement = Owner->GetCharacterMovement();
	}
}

void UWOMEnemyAnimInstance::NativeUpdateAnimation(float DeltaSeconds)
{
	Super::NativeUpdateAnimation(DeltaSeconds);

	// 애니메이션 재생에 사용할 값 설정.
	if (Movement)
	{
		// 현재 속도.
		Velocity = Movement->Velocity;

		// 지면에서 이동하는 속력(빠르기).
		GroundSpeed = Velocity.Size2D();

		// 이동/정지 상태 설정.
		bIsIdle = GroundSpeed < MovingThreshold;

		// 공중에 떠 있는지 확인.
		bIsFalling = Movement->IsFalling();

		// 점프 중인지 판단.
		bIsJumping = bIsFalling & (Velocity.Z > JumpingThreshold);
	}
	
	if (Owner)
	{
		AWOMEnemyBase* Enemy = Cast<AWOMEnemyBase>(Owner);
		if (Enemy)
		{
			ActionState = Enemy->GetActionState();
			MovementState = Enemy->GetMovementState();
		}
	}
	
	if (TargetActor != nullptr && Owner != nullptr)
	{
		// 1. Get positions but strip the height (Z)
		FVector BossLoc = Owner->GetActorLocation();
		FVector TargetLoc = TargetActor->GetActorLocation();
		BossLoc.Z = 0.f;
		TargetLoc.Z = 0.f;

		// 2. Flatten the Forward vector
		FVector MyForward = Owner->GetActorForwardVector();
		MyForward.Z = 0.f;
		MyForward = MyForward.GetSafeNormal();

		// 3. Direction on a flat plane
		FVector DirToTarget = (TargetLoc - BossLoc).GetSafeNormal();

		// 4. Dot Product & Angle
		float fDot = FMath::Clamp(FVector::DotProduct(MyForward, DirToTarget), -1.f, 1.f);
		float TargetAngle = FMath::RadiansToDegrees(FMath::Acos(fDot));

		// 5. Cross Product for Sign
		FVector Cross = FVector::CrossProduct(MyForward, DirToTarget);
		if (Cross.Z < 0) TargetAngle *= -1.f;

		// 6. CRITICAL: Interpolation
		// Without this, the 'Angle' jumps instantly, causing the animation to "pop" or flicker
		Angle = FMath::FInterpTo(Angle, TargetAngle, DeltaSeconds, 5.0f);
		//UE_LOG(LogTemp, Log, TEXT("Angle to Target: %f"), Angle);
	}
}