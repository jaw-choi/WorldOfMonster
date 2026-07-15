// Fill out your copyright notice in the Description page of Project Settings.


#include "Enemy/Character/WOMEnemyBase.h"
#include "Game/WOMGameMode.h"
#include "GameFramework/CharacterMovementComponent.h"
#include "UI/WOMDamageFont.h"

// Sets default values
AWOMEnemyBase::AWOMEnemyBase()
{
 	// Set this character to call Tick() every frame.  You can turn this off to improve performance if you don't need it.
	PrimaryActorTick.bCanEverTick = true;

	GetCharacterMovement()->bOrientRotationToMovement = false;
}

// Called when the game starts or when spawned
void AWOMEnemyBase::BeginPlay()
{
	Super::BeginPlay();
	
}

// Called every frame
void AWOMEnemyBase::Tick(float DeltaTime)
{
	Super::Tick(DeltaTime);

}

// Called to bind functionality to input
void AWOMEnemyBase::SetupPlayerInputComponent(UInputComponent* PlayerInputComponent)
{
	Super::SetupPlayerInputComponent(PlayerInputComponent);

}

void AWOMEnemyBase::NotifyComboActionEnd()
{
}

void AWOMEnemyBase::NotifyMonsterDeath()
{
	
}

void AWOMEnemyBase::SetDead()
{
	//UE_LOG(LogGameMode, Log, TEXT("Set Dead 호출!!!!!!"));
	if (AWOMGameMode* GM = Cast<AWOMGameMode>(GetWorld()->GetAuthGameMode()))
	{
		GM->OnMonsterKilled.Broadcast(MonsterType);
	}

	GetWorldTimerManager().SetTimer(DissolveStartTimerHandle, this, &AWOMEnemyBase::StartDissolve, DissolveStartDelay, false);
}

void AWOMEnemyBase::StartDissolve()
{
	DissolveMIDs.Reset();

	// 각 머티리얼 슬롯의 원본 머티리얼로 MID 생성 (원본 텍스처/색상 유지)
	for (int32 i = 0; i < GetMesh()->GetNumMaterials(); i++)
	{
		UMaterialInterface* OriginalMat = GetMesh()->GetMaterial(i);
		if (!OriginalMat) continue;

		UMaterialInstanceDynamic* MID = UMaterialInstanceDynamic::Create(OriginalMat, this);
		GetMesh()->SetMaterial(i, MID);
		DissolveMIDs.Add(MID);
	}

	if (DissolveMIDs.IsEmpty()) return;

	DissolveElapsed = 0.f;
	GetWorldTimerManager().SetTimer(DissolveTickTimerHandle, [this]()
	{
		DissolveElapsed += 0.05f;
		const float Alpha = FMath::Clamp(DissolveElapsed / DissolveDuration, 0.f, 1.f);

		for (UMaterialInstanceDynamic* MID : DissolveMIDs)
		{
			if (MID) MID->SetScalarParameterValue(TEXT("DissolveAmount"), Alpha);
		}

		if (Alpha >= 1.f)
		{
			GetWorldTimerManager().ClearTimer(DissolveTickTimerHandle);
		}
	}, 0.05f, true);
}

void AWOMEnemyBase::PlayHitFlash()
{
	if (!HitFlashMaterial) return;
	if (GetWorldTimerManager().IsTimerActive(HalfHpFlashTimerHandle)) return;

	GetMesh()->SetOverlayMaterial(HitFlashMaterial);
	GetWorldTimerManager().SetTimer(HitFlashTimerHandle, [this]()
	{
		if (GetWorldTimerManager().IsTimerActive(HalfHpFlashTimerHandle)) return;
		GetMesh()->SetOverlayMaterial(nullptr);
	}, 0.15f, false);
}

void AWOMEnemyBase::TryHalfHpFlash(float CurrentHp, float MaxHp)
{
	if (bHalfHpFlashed || !HalfHpFlashMaterial) return;
	if (CurrentHp > MaxHp * 0.5f) return;

	bHalfHpFlashed = true;
	HalfHpFlashElapsed = 0.f;

	HalfHpFlashMID = UMaterialInstanceDynamic::Create(HalfHpFlashMaterial, this);
	GetMesh()->SetOverlayMaterial(HalfHpFlashMID);

	GetWorldTimerManager().SetTimer(HalfHpFlashTimerHandle, [this]()
	{
		HalfHpFlashElapsed += 0.05f;

		if (HalfHpFlashElapsed >= 1.5f)
		{
			GetMesh()->SetOverlayMaterial(nullptr);
			GetWorldTimerManager().ClearTimer(HalfHpFlashTimerHandle);
			return;
		}

		const float Intensity = FMath::Abs(FMath::Sin(HalfHpFlashElapsed * PI * 2.f));
		if (HalfHpFlashMID)
			HalfHpFlashMID->SetScalarParameterValue(TEXT("FlashIntensity"), Intensity);
	}, 0.05f, true);
}

void AWOMEnemyBase::SpawnDamageFont(float Damage)
{
	PlayHitFlash();
	//UE_LOG(LogTemp, Log, TEXT("[DamageFont] SpawnDamageFont 호출 - Damage=%.1f, Actor=%s"), Damage, *GetName());

	if (!DamageFontClass)
	{
		UE_LOG(LogTemp, Warning, TEXT("[DamageFont] DamageFontClass 미설정 - BP에서 DamageFontClass 지정 필요"));
		return;
	}

	const FVector SpawnLoc = GetActorLocation()
		+ FVector(FMath::RandRange(-40.f, 40.f), FMath::RandRange(-40.f, 40.f), 80.f);

	AWOMDamageFont* Font = GetWorld()->SpawnActor<AWOMDamageFont>(DamageFontClass, SpawnLoc, FRotator::ZeroRotator);
	if (Font)
	{
		Font->Init(Damage);
		//UE_LOG(LogTemp, Log, TEXT("[DamageFont] 스폰 성공 - Location=%s"), *SpawnLoc.ToString());
	}
	else
	{
		UE_LOG(LogTemp, Warning, TEXT("[DamageFont] SpawnActor 실패"));
	}
}
