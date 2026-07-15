// Fill out your copyright notice in the Description page of Project Settings.

#include "Enemy/Projectile/WOMPoisonCloud.h"
#include "Common/CombatInterface.h"
#include "Kismet/KismetSystemLibrary.h"
#include "DrawDebugHelpers.h"

AWOMPoisonCloud::AWOMPoisonCloud()
{
	PrimaryActorTick.bCanEverTick = true;

	RootComponent = CreateDefaultSubobject<USceneComponent>(TEXT("Root"));
}

// 스폰 즉시 DamageTimer와 Lifetime 시작. Lifetime 경과 후 자동 소멸
void AWOMPoisonCloud::BeginPlay()
{
	Super::BeginPlay();

	UE_LOG(LogTemp, Log, TEXT("[PoisonCloud] Spawned at %s | Radius=%.0f TickInterval=%.1f Lifetime=%.1f"),
		*GetActorLocation().ToString(), Radius, TickInterval, Lifetime);

	GetWorldTimerManager().SetTimer(
		DamageTimerHandle,
		this,
		&AWOMPoisonCloud::ApplyPoisonDamage,
		TickInterval,
		true);

	SetLifeSpan(Lifetime);
}

// 매 프레임 독 범위를 초록 구체로 시각화
void AWOMPoisonCloud::Tick(float DeltaTime)
{
	Super::Tick(DeltaTime);

	//DrawDebugSphere(GetWorld(), GetActorLocation(), Radius, 24, FColor::Green, false, -1.f, 0, 2.f);
}

// TickInterval마다 호출. 현재 위치 기준 Radius 내 Pawn에게 DamagePerTick 적용 (Owner 제외)
void AWOMPoisonCloud::ApplyPoisonDamage()
{
	TArray<AActor*> OverlappedActors;
	TArray<TEnumAsByte<EObjectTypeQuery>> ObjectTypes = {
		UEngineTypes::ConvertToObjectType(ECC_Pawn)
	};

	UKismetSystemLibrary::SphereOverlapActors(
		this,
		GetActorLocation(),
		Radius,
		ObjectTypes,
		nullptr,
		TArray<AActor*>{ GetOwner() },
		OverlappedActors);

	UE_LOG(LogTemp, Log, TEXT("[PoisonCloud] Tick | Location=%s Overlapped=%d"),
		*GetActorLocation().ToString(), OverlappedActors.Num());

	for (AActor* Target : OverlappedActors)
	{
		ICombatInterface* CombatTarget = Cast<ICombatInterface>(Target);
		UE_LOG(LogTemp, Log, TEXT("[PoisonCloud] Target=%s HasCombatInterface=%s"),
			*Target->GetName(),
			CombatTarget ? TEXT("YES") : TEXT("NO"));

		if (CombatTarget)
		{
			CombatTarget->AttackDamageCheck(DamagePerTick, GetOwner());
		}
	}
}
