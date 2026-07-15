// Fill out your copyright notice in the Description page of Project Settings.


#include "Enemy/Component/AC_BossDragonAttack_Missile.h"

#include "Enemy/Projectile/WOMBossDragon_Missile.h"

void UAC_BossDragonAttack_Missile::BeginPlay()
{
	Super::BeginPlay();
	
	APawn* PlayerPawn = GetWorld()->GetFirstPlayerController()->GetPawn();
	if (PlayerPawn)
	{
		TargetPlayer = PlayerPawn;
	}
	else
	{
		UE_LOG(LogTemp, Error, TEXT("failed to get player at UAC_BossDragonAttack_Missile"));
	}
}

void UAC_BossDragonAttack_Missile::StartAttack()
{
	Super::StartAttack();
	
	if (!MissileClass) return;

	SpawnedCount = 0;

	// 타이머를 사용해 일정 간격으로 메테오 스폰 함수 호출
	GetWorld()->GetTimerManager().SetTimer(MissileTimerHandle, this, &UAC_BossDragonAttack_Missile::SpawnSingleMissile, SpawnInterval, true);
}

void UAC_BossDragonAttack_Missile::EndAttack()
{
	Super::EndAttack();
}

void UAC_BossDragonAttack_Missile::TickAttack(float DeltaTime)
{
	Super::TickAttack(DeltaTime);
}

void UAC_BossDragonAttack_Missile::OnNotify(FName NotifyName)
{
	Super::OnNotify(NotifyName);
}

void UAC_BossDragonAttack_Missile::InitializeFromClassDefaults(TSubclassOf<UAC_BossDragonAttack> AttackClass)
{
	Super::InitializeFromClassDefaults(AttackClass);
}

void UAC_BossDragonAttack_Missile::SpawnSingleMissile()
{
	// 컴포넌트를 소유하고 있는 드래곤 액터(Owner)의 위치를 기준으로 삼음
	AActor* Owner = GetOwner();
	if (!Owner || !MissileClass) return;

	if (!TargetPlayer || !TargetPlayer->IsValidLowLevel())
	{
		if (APlayerController* PC = GetWorld()->GetFirstPlayerController())
			TargetPlayer = PC->GetPawn();
	}
	
	if (!TargetPlayer)
	{
		UE_LOG(LogTemp, Warning, TEXT("SpawnSingleMissile: TargetPlayer를 찾을 수 없어 발사를 취소합니다."));
		return;
	}
	
	FVector OwnerLocation = Owner->GetActorLocation();
	OwnerLocation.Z += 400.f;
	
	FVector DirToTarget = (TargetPlayer->GetActorLocation() - OwnerLocation).GetSafeNormal();
	FRotator SpawnRotation = DirToTarget.Rotation();

	// 스폰 파라미터 설정 (소유자와 가해자를 드래곤으로 지정)
	FActorSpawnParameters SpawnParams;
	SpawnParams.Owner = Owner;
	SpawnParams.Instigator = Cast<APawn>(Owner);
	SpawnParams.SpawnCollisionHandlingOverride = ESpawnActorCollisionHandlingMethod::AlwaysSpawn;

	// 월드에 프로젝타일 생성
	AWOMBossDragon_Missile* NewMissile =
		Cast<AWOMBossDragon_Missile>(GetWorld()->SpawnActor<AWOMBossDragon_Missile>(MissileClass, OwnerLocation, SpawnRotation, SpawnParams));

	if (NewMissile && TargetPlayer)
	{
		NewMissile->LaunchMissile(TargetPlayer);
	}
	
	++SpawnedCount;

	// 지정된 개수를 다 스폰하면 타이머 종료
	if (SpawnedCount >= TotalMissiles)
	{
		GetWorld()->GetTimerManager().ClearTimer(MissileTimerHandle);
	}
}
