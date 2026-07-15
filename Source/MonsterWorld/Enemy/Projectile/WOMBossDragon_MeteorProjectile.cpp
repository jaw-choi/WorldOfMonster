// Fill out your copyright notice in the Description page of Project Settings.


#include "Enemy/Projectile/WOMBossDragon_MeteorProjectile.h"

#include "NiagaraComponent.h"
#include "NiagaraFunctionLibrary.h"
#include "Common/CombatInterface.h"
#include "Components/SphereComponent.h"
#include "GameFramework/ProjectileMovementComponent.h"
#include "Kismet/GameplayStatics.h"

// Sets default values
AWOMBossDragon_MeteorProjectile::AWOMBossDragon_MeteorProjectile()
{
 	// Set this actor to call Tick() every frame.  You can turn this off to improve performance if you don't need it.
	PrimaryActorTick.bCanEverTick = true;
	// 루트 컴포넌트로 콜리전 설정
	CollisionComp = CreateDefaultSubobject<USphereComponent>(TEXT("SphereComp"));
	CollisionComp->SetCollisionEnabled(ECollisionEnabled::QueryAndPhysics);
	CollisionComp->InitSphereRadius(15.0f);
    
	// 콜리전 프로파일 설정 (Projectile 프로파일 혹은 Custom 설정)
	// CollisionComp->BodyInstance.SetCollisionProfileName(TEXT("Projectile"));
    
	// 충돌 이벤트 바인딩
	CollisionComp->OnComponentHit.AddDynamic(this, &AWOMBossDragon_MeteorProjectile::OnMeteorHit);
	RootComponent = CollisionComp;

	// 투사체 무브먼트 컴포넌트 설정 (중력 영향, 속도 등 제어)
	ProjectileMovement = CreateDefaultSubobject<UProjectileMovementComponent>(TEXT("ProjectileMoveComp"));
	ProjectileMovement->UpdatedComponent = CollisionComp;
	ProjectileMovement->InitialSpeed = 3000.0f;
	ProjectileMovement->MaxSpeed = 3000.0f;
	ProjectileMovement->Velocity = FVector(1.0f, 0.0f, 0.0f);
	ProjectileMovement->bRotationFollowsVelocity = true;
	ProjectileMovement->bShouldBounce = false;
	ProjectileMovement->ProjectileGravityScale = 0.0f; // 필요에 따라 중력 조절
	
	// 날아가는 트레일 이펙트 컴포넌트 생성 및 부착
	TrailFXComponent = CreateDefaultSubobject<UNiagaraComponent>(TEXT("TrailFX"));
	TrailFXComponent->SetupAttachment(RootComponent);
}

// Called when the game starts or when spawned
void AWOMBossDragon_MeteorProjectile::BeginPlay()
{
	Super::BeginPlay();
	
}

// Called every frame
void AWOMBossDragon_MeteorProjectile::Tick(float DeltaTime)
{
	Super::Tick(DeltaTime);

}

void AWOMBossDragon_MeteorProjectile::OnMeteorHit(UPrimitiveComponent* HitComponent, AActor* OtherActor,
	UPrimitiveComponent* OtherComp, FVector NormalImpulse, const FHitResult& Hit)
{
	// 자기 자신과의 충돌이나 유효하지 않은 액터는 무시
	if ((OtherActor != nullptr) && (OtherActor != this) && (OtherComp != nullptr))
	{
		// 1. 충돌 위치 지점에 분리해 둔 쇼크웨이브 이펙트(NS_Meteor_Explosion) 스폰
		if (ExplosionFXSystem)
		{
			UNiagaraFunctionLibrary::SpawnSystemAtLocation(
				GetWorld(), 
				ExplosionFXSystem, 
				Hit.ImpactPoint, 
				Hit.ImpactNormal.Rotation() // 지면 기울기에 맞춰 스폰되도록 회전값 적용
			);
		}

		// 2. C++ 데미지 판정 구역 (여기서 쇼크웨이브 스폰 시점과 100% 일치하게 연산 가능)
		// 예: 데미지를 줄 범위 지정 (Radius: 300 유닛)
		float DamageRadius = 300.0f;
		TArray<AActor*> IgnoredActors;
		IgnoredActors.Add(this); // 메테오 자신은 제외
		IgnoredActors.Add(GetInstigator()); // 드래곤 몬스터 자신은 제외

		// UGameplayStatics::ApplyRadialDamage(
		// 	GetWorld(),
		// 	BaseDamage, // 데미지 양
		// 	Hit.ImpactPoint, // 중심점 (쇼크웨이브 터진 곳)
		// 	DamageRadius,
		// 	UDamageType::StaticClass(),
		// 	IgnoredActors,
		// 	this,
		// 	GetInstigatorController(),
		// 	true // 가시성 블록 여부
		// );

		// 플레이어 캐릭터 데미지 처리
		if (ICombatInterface* Target = Cast<ICombatInterface>(OtherActor))
		{
			Target->AttackDamageCheck(BaseDamage, GetOwner());
		}
		
		
		Destroy();
	}
}