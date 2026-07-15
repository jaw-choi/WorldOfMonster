// Fill out your copyright notice in the Description page of Project Settings.


#include "Enemy/Projectile/WOMBossDragon_Missile.h"

#include "NiagaraFunctionLibrary.h"
#include "Common/CombatInterface.h"
#include "Components/BoxComponent.h"
#include "Components/SphereComponent.h"
#include "Enemy/AI/BossDragon/WOMBossDragonAI.h"
#include "GameFramework/ProjectileMovementComponent.h"
#include "Kismet/GameplayStatics.h"

// Sets default values
AWOMBossDragon_Missile::AWOMBossDragon_Missile()
{
 	// Set this actor to call Tick() every frame.  You can turn this off to improve performance if you don't need it.
	PrimaryActorTick.bCanEverTick = false;
	
	CollisionComp = CreateDefaultSubobject<USphereComponent>(TEXT("CollisionComponent"));
	CollisionComp->SetCollisionEnabled(ECollisionEnabled::QueryAndPhysics);
	
	//CollisionComp->OnComponentHit.AddDynamic(this, &AWOMBossDragon_Missile::OnMissileHit);
	RootComponent = CollisionComp;
	
	MissileMesh = CreateDefaultSubobject<UStaticMeshComponent>(TEXT("MissileMesh"));
	MissileMesh->SetupAttachment(RootComponent);
	MissileMesh->SetCollisionResponseToAllChannels(ECR_Ignore);
    
	
	ProjectileMovement = CreateDefaultSubobject<UProjectileMovementComponent>(TEXT("ProjectileComp"));
	ProjectileMovement->UpdatedComponent = CollisionComp;
	ProjectileMovement->bShouldBounce = false;
	ProjectileMovement->ProjectileGravityScale = 0.0f;
	ProjectileMovement->InitialSpeed = MoveSpeed;
	ProjectileMovement->MaxSpeed = 5000.0f;
	ProjectileMovement->OnProjectileStop.AddDynamic(this, &AWOMBossDragon_Missile::OnProjectileStopped);
	ProjectileMovement->bIsHomingProjectile = false;
	ProjectileMovement->bRotationFollowsVelocity = true;
	ProjectileMovement->HomingAccelerationMagnitude = 10000.f;
}

// Called when the game starts or when spawned
void AWOMBossDragon_Missile::BeginPlay()
{
	Super::BeginPlay();
	
	if (ProjectileMovement)
	{
		ProjectileMovement->InitialSpeed = MoveSpeed;
		ProjectileMovement->MaxSpeed = 5000.0f;
		// 속도 변경 값을 컴포넌트에 업데이트하고 다시 연산하도록 강제 유도
		ProjectileMovement->SetVelocityInLocalSpace(FVector::ForwardVector * MoveSpeed);
	}
	
	CollisionComp->IgnoreActorWhenMoving(GetOwner(), true);
	
	// 소멸 타이밍 예약
	//GetWorldTimerManager().SetTimer(DestroyTimerHandle, this, &AWOMBossDragon_Missile::SelfDestroy, LifeTime, false);
	
	RandomOrbitForce = FMath::FRandRange(-1.f, 1.f);
	ElapsedTIme = 0.f;
}

// Called every frame
void AWOMBossDragon_Missile::Tick(float DeltaTime)
{
	// Super::Tick(DeltaTime);
	//
	// ElapsedTIme += DeltaTime;
	//
	// FVector CurrentForwardVector = GetActorForwardVector();
	// FVector TargetForwardVector = CurrentForwardVector;
	//
	// if (TargetActor && TargetActor->IsValidLowLevel())
	// {
	// 	FVector TargetLocation = TargetActor->GetActorLocation();
	// 	FVector CurrentLocation = GetActorLocation();
	// 	
	// 	FVector DirToTarget = (TargetLocation - CurrentLocation).GetSafeNormal();
	// 	
	// 	if (ElapsedTIme < HomingDelay)
	// 	{
	// 		FVector OrbitOffset = GetActorRightVector() + RandomOrbitForce * 1.5f;
	// 		TargetForwardVector = (DirToTarget + OrbitOffset).GetSafeNormal();
	// 	}
	// 	else
	// 	{
	// 		TargetForwardVector = DirToTarget;
	// 	}
	// }
	//
	// float DynamicTurnSpeed = TurnSpeed * (1.f + (ElapsedTIme * 2.f));
	//
	// FVector NewForwardVector = FMath::VInterpTo(CurrentForwardVector, TargetForwardVector, DeltaTime, DynamicTurnSpeed).GetSafeNormal();
	//
	// FRotator NewRotation = NewForwardVector.Rotation();
	// SetActorRotation(NewRotation);
	//
	// FVector NewLocation = GetActorLocation() + (NewForwardVector * MoveSpeed * DeltaTime);
	// SetActorLocation(NewLocation);
}

void AWOMBossDragon_Missile::SelfDestroy()
{
	//GetWorldTimerManager().ClearTimer(DestroyTimerHandle);
	Destroy();
}

void AWOMBossDragon_Missile::LaunchMissile(AActor* Target)
{
	if (Target && ProjectileMovement)
	{
		ProjectileMovement->bIsHomingProjectile = true;
		if (Target->GetRootComponent())
		{
			ProjectileMovement->HomingTargetComponent = Target->GetRootComponent();
		}
	}
}

void AWOMBossDragon_Missile::OnMissileHit(const FHitResult& Hit)
{
	// 1. 유효성 검사 (아무것도 안 부딪힌 예외 상황 방지)
	AActor* HitActor = Hit.GetActor();
	UPrimitiveComponent* HitComp = Hit.GetComponent();
    
	if (HitActor && HitActor != this && HitActor != GetOwner() && HitActor != GetInstigator())
	{
		// 2. 대미지 처리 (기존 Overlap 로직을 그대로 이관)
		if (ICombatInterface* Target = Cast<ICombatInterface>(HitActor))
		{
			Target->AttackDamageCheck(BaseDamage, GetOwner());
		}
	}
	
	if (FXSystem)
	{
		UNiagaraFunctionLibrary::SpawnSystemAtLocation(
			GetWorld(), 
			FXSystem, 
			Hit.ImpactPoint, 
			Hit.ImpactNormal.Rotation() // 지면 기울기에 맞춰 스폰되도록 회전값 적용
		);
	}

	SelfDestroy();
}

void AWOMBossDragon_Missile::OnProjectileStopped(const FHitResult& Hit)
{
	// 1. 유효성 검사 (아무것도 안 부딪힌 예외 상황 방지)
	AActor* HitActor = Hit.GetActor();
	UPrimitiveComponent* HitComp = Hit.GetComponent();
    
	if (HitActor && HitActor != this && HitActor != GetOwner() && HitActor != GetInstigator())
	{
		// 2. 대미지 처리 (기존 Overlap 로직을 그대로 이관)
		if (ICombatInterface* Target = Cast<ICombatInterface>(HitActor))
		{
			Target->AttackDamageCheck(BaseDamage, GetOwner());
		}
	}
	
	if (FXSystem)
	{
		UNiagaraFunctionLibrary::SpawnSystemAtLocation(
			GetWorld(), 
			FXSystem, 
			Hit.ImpactPoint, 
			Hit.ImpactNormal.Rotation() // 지면 기울기에 맞춰 스폰되도록 회전값 적용
		);
	}

	SelfDestroy();
}

