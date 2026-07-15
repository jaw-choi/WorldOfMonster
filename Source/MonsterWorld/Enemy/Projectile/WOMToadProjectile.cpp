// Fill out your copyright notice in the Description page of Project Settings.

#include "Enemy/Projectile/WOMToadProjectile.h"
#include "Components/SphereComponent.h"
#include "NiagaraComponent.h"
#include "GameFramework/ProjectileMovementComponent.h"
#include "Common/CombatInterface.h"
#include "NiagaraFunctionLibrary.h"

AWOMToadProjectile::AWOMToadProjectile()
{
	CollisionComp = CreateDefaultSubobject<USphereComponent>(TEXT("SphereComp"));
	CollisionComp->InitSphereRadius(20.0f);
	CollisionComp->SetCollisionEnabled(ECollisionEnabled::QueryAndPhysics);
	CollisionComp->SetCollisionObjectType(ECC_WorldDynamic);
	CollisionComp->SetCollisionResponseToAllChannels(ECR_Ignore);
	CollisionComp->SetCollisionResponseToChannel(ECC_WorldStatic, ECR_Block);
	CollisionComp->SetCollisionResponseToChannel(ECC_Pawn, ECR_Overlap);
	RootComponent = CollisionComp;

	CollisionComp->OnComponentBeginOverlap.AddDynamic(this, &AWOMToadProjectile::OnOverlap);

	FlightComp = CreateDefaultSubobject<UNiagaraComponent>(TEXT("FlightComp"));
	FlightComp->SetupAttachment(RootComponent);

	ProjectileMovement = CreateDefaultSubobject<UProjectileMovementComponent>(TEXT("ProjectileComp"));
	ProjectileMovement->bShouldBounce = false;
	ProjectileMovement->ProjectileGravityScale = 1.0f;
	ProjectileMovement->InitialSpeed = 0.0f;
	ProjectileMovement->MaxSpeed = 5000.0f;
	ProjectileMovement->OnProjectileStop.AddDynamic(this, &AWOMToadProjectile::OnProjectileStopped);

	InitialLifeSpan = 5.0f;
}

void AWOMToadProjectile::Launch(FVector InVelocity, AController* InInstigator, float InDamage)
{
	DamageInstigator = InInstigator;
	Damage = InDamage;
	ProjectileMovement->Velocity = InVelocity;

	if (AActor* OwnerActor = GetOwner())
	{
		CollisionComp->IgnoreActorWhenMoving(OwnerActor, true);
	}

	if (APlayerController* PC = GetWorld()->GetFirstPlayerController())
	{
		if (APawn* PlayerPawn = PC->GetPawn())
		{
			CollisionComp->IgnoreActorWhenMoving(PlayerPawn, true);
		}
	}

	//UE_LOG(LogTemp, Log, TEXT("[Projectile] Launched at %s, Speed=%.1f"),
		//*GetActorLocation().ToString(), InVelocity.Size());
}

void AWOMToadProjectile::OnProjectileStopped(const FHitResult& ImpactResult)
{
	UE_LOG(LogTemp, Log, TEXT("[Projectile] Stopped at %s"), *GetActorLocation().ToString());

	if (ImpactEffect)
	{
		UNiagaraFunctionLibrary::SpawnSystemAtLocation(this, ImpactEffect, GetActorLocation());
	}
	Destroy();
}

void AWOMToadProjectile::OnOverlap(UPrimitiveComponent* OverlappedComp, AActor* OtherActor,
	UPrimitiveComponent* OtherComp, int32 OtherBodyIndex, bool bFromSweep, const FHitResult& SweepResult)
{
	if (!OtherActor || OtherActor == GetOwner() || bHasDamaged) return;

	bHasDamaged = true;
	if (ICombatInterface* Target = Cast<ICombatInterface>(OtherActor))
	{
		Target->AttackDamageCheck(Damage, GetOwner());
	}
}
