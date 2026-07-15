// Fill out your copyright notice in the Description page of Project Settings.


#include "Enemy/Projectile/WOMBossDragon_Spike.h"

#include "Common/CombatInterface.h"
#include "Components/BoxComponent.h"
#include "Kismet/GameplayStatics.h"

// Sets default values
AWOMBossDragon_Spike::AWOMBossDragon_Spike()
{
 	// Set this actor to call Tick() every frame.  You can turn this off to improve performance if you don't need it.
	PrimaryActorTick.bCanEverTick = true;
	
	CollisionComp = CreateDefaultSubobject<UBoxComponent>(TEXT("CollisionComponent"));
	CollisionComp->SetCollisionEnabled(ECollisionEnabled::QueryOnly);
	
	CollisionComp->OnComponentBeginOverlap.AddDynamic(this, &AWOMBossDragon_Spike::OnSpikeOverlap);
	CollisionComp->OnComponentHit.AddDynamic(this, &AWOMBossDragon_Spike::OnSpikeHit);
	RootComponent = CollisionComp;
	
	SpikeMesh = CreateDefaultSubobject<UStaticMeshComponent>(TEXT("SpikeMesh"));
	SpikeMesh->SetupAttachment(RootComponent);
	SpikeMesh->SetCollisionResponseToAllChannels(ECR_Ignore);
	SpikeMesh->SetRelativeLocation(FVector::ZeroVector);
}

// Called when the game starts or when spawned
void AWOMBossDragon_Spike::BeginPlay()
{
	Super::BeginPlay();
	
	if (CollisionComp)
		CollisionComp->SetCollisionEnabled(ECollisionEnabled::NoCollision);
	
	//timer delegates:
	GetWorldTimerManager().SetTimer(DamageEnableTimerHandle, this, &AWOMBossDragon_Spike::ActivateDamage, AttackDelay, false);

	// 소멸 타이밍 예약
	GetWorldTimerManager().SetTimer(DestroyTimerHandle, this, &AWOMBossDragon_Spike::SelfDestroy, LifeTime, false);
}

// Called every frame
void AWOMBossDragon_Spike::Tick(float DeltaTime)
{
	Super::Tick(DeltaTime);
	
	if (bIsRising && TargetLocation != FVector::ZeroVector)
	{
		FVector CurrentLocation = GetActorLocation();
		
		// VInterpTo는 현재 위치에서 목표 위치까지 '매끄럽게' 이동하는 벡터를 계산 
		// 마지막 인자는 이동 속도(높을수록 빠름)
		FVector NewLocation = FMath::VInterpTo(CurrentLocation, TargetLocation, DeltaTime, RiseSpeed);
		
		SetActorLocation(NewLocation);
		if (FVector::DistSquared(NewLocation, TargetLocation) < 1.f)
		{
			bIsRising = false;
		}
	}
}

void AWOMBossDragon_Spike::OnSpikeOverlap(UPrimitiveComponent* OverlappedComponent, AActor* OtherActor,
	UPrimitiveComponent* OtherComp, int32 OtherBodyIndex, bool bFromSweep, const FHitResult& SweepResult)
{
	if (!OtherActor || OtherActor == this || OtherComp == nullptr) return;
    
	// 🔍 디버그용 로그: 도대체 누구랑 겹쳐서 리턴되는지 로그 창에서 확인 가능합니다.
	UE_LOG(LogTemp, Warning, TEXT("Spike Overlap: %s | Owner: %s"), *OtherActor->GetName(), GetOwner() ? *GetOwner()->GetName() : TEXT("None"));

	// 주인(드래곤)이나 같은 적 진영이면 대미지 계산 패스
	if (OtherActor == GetOwner() || OtherActor == GetInstigator()) 
	{
		return; 
	}
    
	// 플레이어 캐릭터 데미지 처리
	if (ICombatInterface* Target = Cast<ICombatInterface>(OtherActor))
	{
		Target->AttackDamageCheck(BaseDamage, GetOwner());
		//SelfDestroy();
	}
}

void AWOMBossDragon_Spike::ActivateSpike()
{
	TargetLocation = GetActorLocation() + FVector(0.f, 0.f, TargetHeight);
	bIsRising = true;
	CollisionComp->SetCollisionEnabled(ECollisionEnabled::QueryOnly);
}

void AWOMBossDragon_Spike::ActivateDamage()
{
	if (!CollisionComp) return;
    
	// 1. 콜리전 활성화 (플레이어와 오버랩 가능한 상태로)
	CollisionComp->SetCollisionEnabled(ECollisionEnabled::QueryOnly);
    
	// 2. 중요: 콜리전이 켜지는 순간, 이미 이 박스 안에 들어와 있는 액터들을 강제로 수집
	TArray<AActor*> OverlappingActors;
	CollisionComp->GetOverlappingActors(OverlappingActors);
    
	for (AActor* OverlappedActor : OverlappingActors)
	{
		if (!OverlappedActor || OverlappedActor == this) continue;
        
		// 몬스터/보스(주인) 계열은 확실하게 제외 (태그나 클래스로 검사)
		if (OverlappedActor == GetOwner() || OverlappedActor == GetInstigator()) continue;
        
		// 대상이 플레이어(CombatInterface)라면 데미지 부여
		if (ICombatInterface* Target = Cast<ICombatInterface>(OverlappedActor))
		{
			Target->AttackDamageCheck(BaseDamage, GetOwner());
			//SelfDestroy();
			return; 
		}
	}
}

void AWOMBossDragon_Spike::DeactivateDamage()
{
	if (!CollisionComp) return;
	
	//CollisionComp->SetCollisionEnabled(ECollisionEnabled::NoCollision);
}

void AWOMBossDragon_Spike::SelfDestroy()
{
	if (UPrimitiveComponent* PrimeComp = Cast<UPrimitiveComponent>(GetRootComponent()))
	{
		PrimeComp->SetSimulatePhysics(false);
		PrimeComp->SetCollisionEnabled(ECollisionEnabled::NoCollision);
		PrimeComp->DestroyPhysicsState(); // 🌟 명시적으로 물리 상태를 먼저 안전하게 종료
	}
	
	Destroy();
}

void AWOMBossDragon_Spike::OnSpikeHit(UPrimitiveComponent* HitComponent, AActor* OtherActor,
                                      UPrimitiveComponent* OtherComp, FVector NormalImpulse, const FHitResult& Hit)
{
	
}

