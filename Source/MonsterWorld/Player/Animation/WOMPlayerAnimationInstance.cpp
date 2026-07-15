// Fill out your copyright notice in the Description page of Project Settings.


#include "WOMPlayerAnimationInstance.h"
#include "GameFramework/Character.h"
#include "GameFramework/CharacterMovementComponent.h"
#include "KismetAnimationLibrary.h"


UWOMPlayerAnimationInstance::UWOMPlayerAnimationInstance()
{
	// 이동을 판단할 때 사용할 값.
	MovingThreshold = 3.0f;
}

void UWOMPlayerAnimationInstance::NativeInitializeAnimation()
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

void UWOMPlayerAnimationInstance::NativeUpdateAnimation(float DeltaSeconds)
{
	Super::NativeUpdateAnimation(DeltaSeconds);
	
	// 애니메이션 재생에 사용할 값 설정.
	if (Movement && Owner)
	{
		// 현재 속도.
		Velocity = Movement->Velocity;

		// 지면에서 이동하는 속력(빠르기).
		GroundSpeed = Velocity.Size2D();

		// 이동/정지 상태 설정.
		bIsIdle = GroundSpeed < MovingThreshold;
		
		if (bIsAimming)
		{
			FRotator AimRotation = Owner->GetControlRotation();
			
			MovementDirection = UKismetAnimationLibrary::CalculateDirection(Velocity, AimRotation);
		}
		
		else
		{
			MovementDirection = 0.0f;
		}
		
	}
	
}
