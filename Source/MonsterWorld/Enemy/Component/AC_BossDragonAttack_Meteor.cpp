// Fill out your copyright notice in the Description page of Project Settings.


#include "Enemy/Component/AC_BossDragonAttack_Meteor.h"

#include "NiagaraFunctionLibrary.h"
#include "Enemy/Projectile/WOMBossDragon_MeteorProjectile.h"

void UAC_BossDragonAttack_Meteor::StartAttack()
{
	Super::StartAttack();
	
	if (!MeteorClass) return;

	SpawnedCount = 0;

	// 타이머를 사용해 일정 간격으로 메테오 스폰 함수 호출
	GetWorld()->GetTimerManager().SetTimer(MeteorTimerHandle, this, &UAC_BossDragonAttack_Meteor::SpawnSingleMeteor, SpawnInterval, true);
}

void UAC_BossDragonAttack_Meteor::EndAttack()
{
	Super::EndAttack();
}

void UAC_BossDragonAttack_Meteor::TickAttack(float DeltaTime)
{
	Super::TickAttack(DeltaTime);
}

void UAC_BossDragonAttack_Meteor::OnNotify(FName NotifyName)
{
	Super::OnNotify(NotifyName);
}

void UAC_BossDragonAttack_Meteor::InitializeFromClassDefaults(TSubclassOf<UAC_BossDragonAttack> AttackClass)
{
	if (!AttackClass) return;
	
	if (UAC_BossDragonAttack_Meteor* DefaultObj = Cast<UAC_BossDragonAttack_Meteor>(AttackClass.GetDefaultObject()))
	{
		// 에디터 패널에서 마우스로 할당했던 값들을 현재 컴포넌트에 주입
		this->MeteorClass  = DefaultObj->MeteorClass;
		this->SpawnRadius  = DefaultObj->SpawnRadius;
		this->SpawnHeight  = DefaultObj->SpawnHeight;
		this->TotalMeteors = DefaultObj->TotalMeteors;
		this->SpawnInterval = DefaultObj->SpawnInterval;
	}
}

void UAC_BossDragonAttack_Meteor::SpawnSingleMeteor()
{
	// 컴포넌트를 소유하고 있는 드래곤 액터(Owner)의 위치를 기준으로 삼음
	AActor* Owner = GetOwner();
	if (!Owner || !MeteorClass) return;

	FVector OwnerLocation = Owner->GetActorLocation();

	// 원 내부 균등 랜덤 좌표 계산
	float RandomAngle = FMath::FRandRange(0.0f, 2.0f * PI);
	float SquareRootRadius = FMath::Sqrt(FMath::FRand()) * SpawnRadius;

	float LocalX = FMath::Cos(RandomAngle) * SquareRootRadius;
	float LocalY = FMath::Sin(RandomAngle) * SquareRootRadius;

	// 최종 스폰 위치 (하늘 위) 및 수직 하강 회전값
	FVector SpawnLocation = OwnerLocation + FVector(LocalX, LocalY, SpawnHeight);
	FRotator SpawnRotation = FRotator(-90.0f, 0.0f, 0.0f);

	// 스폰 파라미터 설정 (소유자와 가해자를 드래곤으로 지정)
	FActorSpawnParameters SpawnParams;
	SpawnParams.Owner = Owner;
	SpawnParams.Instigator = Cast<APawn>(Owner);
	SpawnParams.SpawnCollisionHandlingOverride = ESpawnActorCollisionHandlingMethod::AlwaysSpawn;

	// 월드에 프로젝타일 생성
	GetWorld()->SpawnActor<AWOMBossDragon_MeteorProjectile>(MeteorClass, SpawnLocation, SpawnRotation, SpawnParams);

	SpawnedCount++;

	// 지정된 개수를 다 스폰하면 타이머 종료
	if (SpawnedCount >= TotalMeteors)
	{
		GetWorld()->GetTimerManager().ClearTimer(MeteorTimerHandle);
	}
}
