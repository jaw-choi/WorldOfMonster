// Fill out your copyright notice in the Description page of Project Settings.


#include "Player/Character/Bow/Arrow.h"
#include "Components/SphereComponent.h"
#include "Components/StaticMeshComponent.h"
#include "GameFramework/ProjectileMovementComponent.h"
#include "WOMCharacterBow.h"
#include "Player/Character/WOMCharacterBase.h"
#include "Player/Character/WOMPlayerCombatSystem.h"

// Sets default values
AArrow::AArrow()
{
 	// Set this actor to call Tick() every frame.  You can turn this off to improve performance if you don't need it.
	PrimaryActorTick.bCanEverTick = true;
	
	//충돌 판정할 컴포넌트
	CollisionComponent = CreateDefaultSubobject<USphereComponent>(TEXT("SphereComponent"));
	CollisionComponent->SetSphereRadius(10.0f);
	CollisionComponent->SetCollisionProfileName(TEXT("ArrowPreset"));
	// 1. 프로필 이름을 쓰지 말고 'Custom' 상태로 직접 제어합니다. (에디터에 안 휘둘리게)
	CollisionComponent->SetCollisionEnabled(ECollisionEnabled::QueryAndPhysics);
    
	// 2. 내 몸의 타입을 'Arrow' 채널로 설정 (첫 번째 채널이면 1번)
	CollisionComponent->SetCollisionObjectType(ECC_GameTraceChannel1);
    
	// 3. 모든 채널은 막되(Block), 'Arrow' 타입끼리는 무시(Ignore)한다.
	CollisionComponent->SetCollisionResponseToAllChannels(ECR_Block);
	CollisionComponent->SetCollisionResponseToChannel(ECC_GameTraceChannel1, ECR_Ignore);

	//플레이어와 충돌도 무시
	CollisionComponent->SetCollisionResponseToChannel(ECC_GameTraceChannel2, ECR_Ignore);
	
	
	RootComponent = CollisionComponent;
	
	//외형을 결정할 메시 컴포넌트
	ArrowMeshComponent = CreateDefaultSubobject<UStaticMeshComponent>(TEXT("ArrowMeshComponent"));
	ArrowMeshComponent->SetupAttachment(RootComponent); // 충돌체에 붙이기
	ArrowMeshComponent->SetRelativeRotation(FRotator(0.0f, -90.0f, 0.0f));
	ArrowMeshComponent->SetRelativeScale3D(FVector(4.0f, 4.0f, 4.0f));
	ArrowMeshComponent->SetCollisionEnabled(ECollisionEnabled::NoCollision);
	ArrowMeshComponent->SetCollisionResponseToAllChannels(ECR_Ignore);
	
	// 나이아가라 컴포넌트 생성
	TrailParticle = CreateDefaultSubobject<UNiagaraComponent>(TEXT("TrailParticle"));
	TrailParticle->SetupAttachment(ArrowMeshComponent,FName("VFX_Socket"));
    
	static ConstructorHelpers::FObjectFinder<UNiagaraSystem> VFXRef(TEXT("/Game/Fab/MeleeWeaponAura_VFX/VFX/V1/NS_StylizedWeapon_V1_13_Arrow.NS_StylizedWeapon_V1_13_Arrow"));
	if (VFXRef.Succeeded())
	{
		DefaultTrailSystem = VFXRef.Object;
		TrailParticle->SetAsset(DefaultTrailSystem);
	}
	
	
	// 기본적으로 자동 활성화
	TrailParticle->bAutoActivate = false;
	
	
	static ConstructorHelpers::FObjectFinder<UStaticMesh> MeshRef(TEXT("/Game/Player/Dark_Knight/Weapon/Bow/SM_AA_ARROW.SM_AA_ARROW"));
	if (MeshRef.Succeeded())
	{
		ArrowMeshComponent->SetStaticMesh(MeshRef.Object);
	}
	
	//이동 컴포넌트 설정
	ArrowMovement = CreateDefaultSubobject<UProjectileMovementComponent>(TEXT("ProjectileMovement"));
	ArrowMovement->UpdatedComponent = CollisionComponent;
	ArrowMovement->InitialSpeed = 3000.0f;	//발사속도
	ArrowMovement->MaxSpeed = 3000.0f;
	ArrowMovement->bRotationFollowsVelocity = true;	// 날아가는 방향으로 머리 돌리기
	ArrowMovement->bShouldBounce = false;
	ArrowMovement->ProjectileGravityScale = 0.0f;	//중력판정
	
	
	CollisionComponent->OnComponentHit.AddDynamic(this, &AArrow::OnHit);
	
	//UE_LOG(LogTemp, Log, TEXT("ArrowConstructor"));
}

void AArrow::SetEnhancedArrow(float SpeedMultiplier, float ScaleMultiplier, FLinearColor TrailColor)
{
	
	if (ArrowMovement)
	{
		// 속도 증가 및 최대 속도 한도 확장
		ArrowMovement->MaxSpeed *= SpeedMultiplier;
		ArrowMovement->InitialSpeed *= SpeedMultiplier;
       
		// 강사(Attack3)는 완벽한 직선으로 꽂히도록 중력 0 유지
		ArrowMovement->ProjectileGravityScale = 0.0f; 
       
		// 변경된 속도를 즉시 컴포넌트에 갱신
		ArrowMovement->Velocity = GetActorForwardVector() * ArrowMovement->InitialSpeed;
	}


	if (ArrowMeshComponent)
	{

		ArrowMeshComponent->SetRelativeScale3D(FVector(4.0f * ScaleMultiplier));
	}

	if (TrailParticle)
	{
	
		TrailParticle->Activate(true);
		TrailParticle->SetVariableLinearColor(FName("User.Color"), TrailColor);
		
	}
}

// Called when the game starts or when spawned
void AArrow::BeginPlay()
{
	Super::BeginPlay();
	
	BowOwner = Cast<AWOMCharacterBow>(GetOwner());
	
	CollisionComponent->IgnoreActorWhenMoving(BowOwner,true);

	SpawnLocation = GetActorLocation();
}

// Called every frame
void AArrow::Tick(float DeltaTime)
{
	Super::Tick(DeltaTime);
	
	// [추가] 시작 위치와 현재 위치 사이의 거리를 계산
	float DistanceTraveled = FVector::Dist(SpawnLocation, GetActorLocation());

	// 설정한 최대 사거리를 벗어나면 파괴
	if (DistanceTraveled >= MaxRange)
	{
		//UE_LOG(LogTemp, Log, TEXT("Arrow Destroyed due to Max Range"));
		Destroy();
	}

}

void AArrow::OnHit(UPrimitiveComponent* HitComponent, AActor* OtherActor, UPrimitiveComponent* OtherComp, FVector NormalImpulse, const FHitResult& Hit)
{
	//UE_LOG(LogTemp, Log, TEXT("Arrow Hit"));
	
	//toDone: 데미지 어떻게 할지 구체화 해야함
	
	UWOMPlayerCombatSystem* CombatSystem = BowOwner->FindComponentByClass<UWOMPlayerCombatSystem>();
	
	
	if (IsValid(CombatSystem))
	{
		CombatSystem->AddHitActor(OtherActor);
		
		CombatSystem->ApplyDamageToActors(OtherActor, AttackProfile);
	}
	Destroy();
}