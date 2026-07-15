// Fill out your copyright notice in the Description page of Project Settings.


#include "Enemy/Stage/WOMSlidingGate.h"

#include "Engine/StaticMeshActor.h"

// Sets default values
AWOMSlidingGate::AWOMSlidingGate()
{
	PrimaryActorTick.bCanEverTick = true;

	DefaultRoot = CreateDefaultSubobject<USceneComponent>(TEXT("DefaultRoot"));
	RootComponent = DefaultRoot;
}

// Called when the game starts or when spawned
void AWOMSlidingGate::BeginPlay()
{
	Super::BeginPlay();
    
	if (LeftWallActor && RightWallActor)
	{
		LeftOpenLocation = LeftWallActor->GetActorLocation();
		RightOpenLocation = RightWallActor->GetActorLocation();

		FVector CloseOffset = GetActorRightVector() * MoveDistance;
		
		LeftClosedLocation = LeftOpenLocation + CloseOffset;
		RightClosedLocation = RightOpenLocation - CloseOffset;
	}
}

// Called every frame
void AWOMSlidingGate::Tick(float DeltaTime)
{
	Super::Tick(DeltaTime);

	// 안전장치: 에디터에서 벽 액터를 지정 안 해줬으면 연산 패스
	if (!LeftWallActor || !RightWallActor) return;

	// 현재 상태(bShouldClose)에 따른 실제 '월드 목적지' 선택
	FVector TargetLeft = bShouldClose ? LeftClosedLocation : LeftOpenLocation;
	FVector TargetRight = bShouldClose ? RightClosedLocation : RightOpenLocation;

	// 월드 좌표끼리 부드럽게 보간
	FVector NewLeftLoc = FMath::VInterpTo(LeftWallActor->GetActorLocation(), TargetLeft, DeltaTime, InterpSpeed);
	FVector NewRightLoc = FMath::VInterpTo(RightWallActor->GetActorLocation(), TargetRight, DeltaTime, InterpSpeed);

	// 월드 위치 갱신
	LeftWallActor->SetActorLocation(NewLeftLoc);
	RightWallActor->SetActorLocation(NewRightLoc);
}

