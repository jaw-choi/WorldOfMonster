// Fill out your copyright notice in the Description page of Project Settings.


#include "Enemy/Component/AC_BossDragonAttack_Spike.h"

#include "Enemy/Projectile/WOMBossDragon_Spike.h"
#include "Kismet/GameplayStatics.h"

void UAC_BossDragonAttack_Spike::BeginPlay()
{
	Super::BeginPlay();
	
	APawn* PlayerPawn = GetWorld()->GetFirstPlayerController()->GetPawn();
	if (PlayerPawn)
	{
		TargetPlayer = PlayerPawn;
	}
	else
	{
		UE_LOG(LogTemp, Error, TEXT("failed to get player at UAC_BossDragonAttack_Spike"));
	}
}

void UAC_BossDragonAttack_Spike::EndPlay(const EEndPlayReason::Type EndPlayReason)
{
	Super::EndPlay(EndPlayReason);
	
	if (GetWorld())
	{
		GetWorld()->GetTimerManager().ClearTimer(SpikeTimerHandle);
	}
}

void UAC_BossDragonAttack_Spike::StartAttack()
{
	Super::StartAttack();
	
	if (!SpikeClass) return;

	SpawnedCount = 0;
	SpawnSpikes();
	GetWorld()->GetTimerManager().SetTimer(SpikeTimerHandle, this, &UAC_BossDragonAttack_Spike::ActivateSpikes, SpikeDelay, true);
}

void UAC_BossDragonAttack_Spike::EndAttack()
{
	Super::EndAttack();
}

void UAC_BossDragonAttack_Spike::TickAttack(float DeltaTime)
{
	Super::TickAttack(DeltaTime);
}

void UAC_BossDragonAttack_Spike::OnNotify(FName NotifyName)
{
	Super::OnNotify(NotifyName);
}

void UAC_BossDragonAttack_Spike::InitializeFromClassDefaults(TSubclassOf<UAC_BossDragonAttack> AttackClass)
{
	
	Super::InitializeFromClassDefaults(AttackClass);
}

void UAC_BossDragonAttack_Spike::SpawnSpikes()
{
	// 컴포넌트를 소유하고 있는 드래곤 액터(Owner)의 위치를 기준으로 삼음
	AActor* Owner = GetOwner();
	if (!Owner || !SpikeClass || !TargetPlayer) return;
	
	//플레이어 위치를 중심으로 원형 범위 내 spike 6개 랜덤한 위치에 생성
	FVector TargetLocation = TargetPlayer->GetActorLocation();

	for (int i = 0; i < TotalSpikes; ++i)
	{
		// 원 내부 균등 랜덤 좌표 계산
		float RandomAngle = FMath::FRandRange(0.0f, 2.0f * PI);
		float SquareRootRadius = FMath::Sqrt(FMath::FRand()) * SpawnRadius;
		
		float LocalX = FMath::Cos(RandomAngle) * SquareRootRadius;
		float LocalY = FMath::Sin(RandomAngle) * SquareRootRadius;
		
		FVector SpawnLocation = TargetLocation + FVector(LocalX, LocalY, InitialOffsetZ);
		FRotator SpawnRotation = FRotator::ZeroRotator;

		// 스폰 파라미터 설정 (소유자와 가해자를 드래곤으로 지정)
		FActorSpawnParameters SpawnParams;
		SpawnParams.Owner = Owner;
		SpawnParams.Instigator = Cast<APawn>(Owner);
		SpawnParams.SpawnCollisionHandlingOverride = ESpawnActorCollisionHandlingMethod::AlwaysSpawn;

		// 월드에 프로젝타일 생성
		AWOMBossDragon_Spike* NewSpike = GetWorld()->SpawnActor<AWOMBossDragon_Spike>(SpikeClass, SpawnLocation, SpawnRotation, SpawnParams);
		if (NewSpike)
			SpawnedSpikes.Add(NewSpike);
	}
}

void UAC_BossDragonAttack_Spike::ActivateSpikes()
{
	for (const auto& spike : SpawnedSpikes)
	{
		if (IsValid(spike))
			spike->ActivateSpike();
	}
	
	// 2. 사운드 이펙트 딱 한 번만 재생
	if (ImpactSound && GetOwner())
	{
		// 가시가 솟구치는 소리이므로 보스 위치 혹은 가시들이 생성된 플레이어 위치(TargetPlayer->GetActorLocation())를 사용해도 좋습니다.
		FVector PlayLocation = GetOwner()->GetActorLocation(); 

		// 🌟 3D 공간 사운드로 딱 한 번 재생
		UGameplayStatics::PlaySoundAtLocation(GetWorld(), ImpactSound, PlayLocation);
	}
    
	// 3. 사용이 끝난 단발성 타이머 핸들 명시적으로 초기화 (안전장치)
	GetWorld()->GetTimerManager().ClearTimer(SpikeTimerHandle);
	
	EndAttack();
}
