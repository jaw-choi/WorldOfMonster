// Fill out your copyright notice in the Description page of Project Settings.


#include "Enemy/Stage/WOMBossDragonStage.h"

#include "Components/BoxComponent.h"
#include "DynamicMesh/DynamicMesh3.h"
#include "Enemy/Character/WOMBossDragon.h"


// Sets default values
AWOMBossDragonStage::AWOMBossDragonStage()
{
 	// Set this actor to call Tick() every frame.  You can turn this off to improve performance if you don't need it.
	PrimaryActorTick.bCanEverTick = true;
	
	StageMesh = CreateDefaultSubobject<UStaticMeshComponent>("StageMesh");
	RootComponent = StageMesh;
	
	static ConstructorHelpers::FObjectFinder<UStaticMesh> StageMeshRef(
		TEXT("/Game/Architecture/Floors/SM_Floor.SM_Floor")
	);
	
	if (StageMeshRef.Succeeded())
		StageMesh->SetStaticMesh(StageMeshRef.Object);
	
	SpawnBossTriggerBox = CreateDefaultSubobject<UBoxComponent>(TEXT("SpawnBossTriggerBox"));
	SpawnBossTriggerBox->SetupAttachment(StageMesh);
	SpawnBossTriggerBox->OnComponentBeginOverlap.AddDynamic(this, &AWOMBossDragonStage::OnSpawnBossTriggerBeginOverlap);
	
	CurrentStageState = EBossDragonStageState::Ready;
	
	StateChangedDelegateMap.Add(
		EBossDragonStageState::Ready,
		FOnStateChangedDelegate::CreateUObject(this, &AWOMBossDragonStage::SetReady));
	
	StateChangedDelegateMap.Add(
		EBossDragonStageState::Spawn,
		FOnStateChangedDelegate::CreateUObject(this, &AWOMBossDragonStage::SetSpawn));
	
	StateChangedDelegateMap.Add(
		EBossDragonStageState::Clear,
		FOnStateChangedDelegate::CreateUObject(this, &AWOMBossDragonStage::SetClear));
}

// Called when the game starts or when spawned
void AWOMBossDragonStage::BeginPlay()
{
	Super::BeginPlay();
	
}

// Called every frame
void AWOMBossDragonStage::Tick(float DeltaTime)
{
	Super::Tick(DeltaTime);

}

void AWOMBossDragonStage::OnConstruction(const FTransform& Transform)
{
	Super::OnConstruction(Transform);
}

void AWOMBossDragonStage::OnSpawnBossTriggerBeginOverlap(UPrimitiveComponent* OverlappedComponent, AActor* OtherActor,
	UPrimitiveComponent* OtherComp, int32 OtherBodyIndex, bool bFromSweep, const FHitResult& SweepResult)
{
	SetStageState(EBossDragonStageState::Spawn);
	// UE_LOG(LogTemp, Log, TEXT("Boss Spawn Triggered"));
	// GEngine->AddOnScreenDebugMessage(-1, 2.f, FColor::Yellow, 
	// FString::Printf(TEXT("Boss Spawn Triggered")));
}

void AWOMBossDragonStage::OnBossDragonSpawn()
{
	const FVector SpawnLocation = GetActorLocation() + FVector::UpVector * 200.f;
	const FTransform SpawnTransform(SpawnLocation);
	
	if (BossDragon) return;
	BossDragon = GetWorld()->SpawnActorDeferred<AWOMBossDragon>(BossDragonClass, SpawnTransform);
	if (!BossDragon) return;
	
	BossDragon->SetActorRotation(FRotator(0.f, 180.f, 0.f));
	BossDragon->OnDestroyed.AddDynamic(this, &AWOMBossDragonStage::OnBossDestroy);
	BossDragon->FinishSpawning(SpawnTransform);
}

void AWOMBossDragonStage::SetStageState(EBossDragonStageState NewState)
{
	if (CurrentStageState == NewState) return;
	
	CurrentStageState = NewState;
	
	if (StateChangedDelegateMap.Contains(CurrentStageState))
	{
		StateChangedDelegateMap[CurrentStageState].ExecuteIfBound();
	}
}

void AWOMBossDragonStage::SetReady()
{
	//
	SpawnBossTriggerBox->SetCollisionEnabled(ECollisionEnabled::QueryOnly);
}

void AWOMBossDragonStage::SetSpawn()
{
	//spawn boss
	SpawnBossTriggerBox->SetCollisionEnabled(ECollisionEnabled::NoCollision);
	OnBossDragonSpawn();
}

void AWOMBossDragonStage::SetClear()
{
	//destroy boss actor
	SpawnBossTriggerBox->SetCollisionEnabled(ECollisionEnabled::NoCollision);
}

void AWOMBossDragonStage::OnBossDestroy(AActor* DestroyActor)
{
	
}

