// Fill out your copyright notice in the Description page of Project Settings.


#include "Player/Character/WOMPlayerCombatSystem.h"

#include "WOMCharacterBase.h"
#include "Common/CombatInterface.h"
#include "Player/CharacterStat/WOMCharacterStatComponent.h"
#include "Player/GameData/WOMCharacterUtil.h"
#include "Engine/OverlapResult.h"
#include "GameData/WOMGameSingleton.h"
#include "Kismet/GameplayStatics.h"
#include "SwordShield/WOMCharacterSS.h"
#include "Enemy/Character/WOMEnemyBase.h"

// Sets default values for this component's properties
UWOMPlayerCombatSystem::UWOMPlayerCombatSystem()
{
	// Set this component to be initialized when the game starts, and to be ticked every frame.  You can turn these features
	// off to improve performance if you don't need them.
	PrimaryComponentTick.bCanEverTick = true;

	// ...
}


// Called when the game starts
void UWOMPlayerCombatSystem::BeginPlay()
{
	Super::BeginPlay();

	PlayerCharacter = Cast<AWOMCharacterBase>(GetOwner());
	if (PlayerCharacter == nullptr)
	{
		UE_LOG(LogTemp, Warning, TEXT("Character not found"));
	}

	WeaponMesh = PlayerCharacter->GetMainWeaponMesh();
	if (WeaponMesh == nullptr)
	{
		UE_LOG(LogTemp, Warning, TEXT("Mesh not found"));
	}

	ShieldMesh = PlayerCharacter->GetSubWeaponMesh();
	if (ShieldMesh == nullptr)
	{
		UE_LOG(LogTemp, Warning, TEXT("Shield Mesh not found"));
	}
}


// Called every frame
void UWOMPlayerCombatSystem::TickComponent(float DeltaTime, ELevelTick TickType,
                                           FActorComponentTickFunction* ThisTickFunction)
{
	Super::TickComponent(DeltaTime, TickType, ThisTickFunction);

	// ...
}

void UWOMPlayerCombatSystem::TriggerHitCheck(const FAttackProfile& AttackProfile)
{
	FCollisionQueryParams QueryParams;
	QueryParams.AddIgnoredActor(GetOwner());

	FVector StartLocation = FVector::ZeroVector;
	FVector EndLocation = FVector::ZeroVector;
	float fRadius = AttackProfile.HitSphereRadius;

	//get start location
	if (WeaponMesh && WeaponMesh->DoesSocketExist(AttackProfile.StartSocket))
	{
		StartLocation = WeaponMesh->GetSocketLocation(AttackProfile.StartSocket);
	}

	//get end location
	if (WeaponMesh && WeaponMesh->DoesSocketExist(AttackProfile.EndSocket))
	{
		EndLocation = WeaponMesh->GetSocketLocation(AttackProfile.EndSocket);
	}

	//convert to physics query parameter
	FCollisionObjectQueryParams ObjectParams;
	for (auto& objType : AttackProfile.HittableObjectTypes)
	{
		ObjectParams.AddObjectTypesToQuery(UEngineTypes::ConvertToCollisionChannel(objType));
	}

	TArray<FHitResult> HitResults;
	bool isHit = GetWorld()->SweepMultiByObjectType(
		HitResults,
		StartLocation,
		EndLocation,
		FQuat::Identity,
		ObjectParams,
		FCollisionShape::MakeSphere(fRadius),
		QueryParams);

	FColor LineColor = isHit ? FColor::Green : FColor::Red;
	
	if (isHit)
	{
		for (const FHitResult& HitResult : HitResults)
		{
			if (AActor* Actor = HitResult.GetActor())
			{
				if (!HitActors.Contains(Actor))
				{
					HitActors.Add(Actor);
					ApplyDamageToActors(Actor, AttackProfile);
					//DrawDebugSphere(GetWorld(), HitResult.ImpactPoint, 10.0f, 12, FColor::Cyan, false, 1.0f);
				}
			}
		}
	}
}

void UWOMPlayerCombatSystem::ApplyDamageToActors(AActor* InActor, const FAttackProfile& AttackProfile)
{
	if (!InActor)
	{
		UE_LOG(LogTemp, Log, TEXT("HitActors is NULL"));
		return;
	}
	
	if (!IsValid(InActor))
	{
		UE_LOG(LogTemp, Log, TEXT("HitActors is InValid"));
		return;
	}

	if (!PlayerCharacter)
	{
		UE_LOG(LogTemp, Log, TEXT("PlayerCharacter is NULL"));
		return;
	}

	UWOMCharacterStatComponent* PlayerStat = PlayerCharacter->GetStat();

	if (!PlayerStat)
	{
		UE_LOG(LogTemp, Log, TEXT("PlayerStat is NULL"));
		return;
	}

	float Damage = (PlayerStat->GetAttackDamage() +
		AttackProfile.BaseDamage +
		(PlayerCharacter->GetWeaponLevel() * 10)) *AttackProfile.DamageMultiplier;

	UE_LOG(LogTemp, Log, TEXT("Damage to %s with %f"), *InActor->GetName(), Damage);
	if (InActor->Implements<UCombatInterface>())
	{
		// 데미지 처리
		ICombatInterface* DamageTarget = Cast<ICombatInterface>(InActor);
		if (DamageTarget)
		{
			AWOMEnemyBase* EnemyBase = Cast<AWOMEnemyBase>(InActor);
			const bool bIsInvulnerable = EnemyBase && EnemyBase->GetActionState() == EActionState::Spawning;

			DamageTarget->AttackDamageCheck(Damage, PlayerCharacter);

			if (!bIsInvulnerable)
			{
				USoundBase* LoadedSound = UWOMGameSingleton::Get().GetOrLoadObject<USoundBase>(
					FName(TEXT("/Game/Monster/Audio/SC_MonsterHit.SC_MonsterHit")));

				if (LoadedSound)
				{
					FVector HitLocation = InActor->GetActorLocation();
					UGameplayStatics::PlaySoundAtLocation(InActor->GetWorld(), LoadedSound, HitLocation);
				}
				PlayerCharacter->PlayAttackCameraShake();
			}			
		}
	}
}

void UWOMPlayerCombatSystem::AddHitActor(AActor* Actor)
{
	HitActors.Add(Actor);
}

void UWOMPlayerCombatSystem::ResetHitActors()
{
	HitActors.Empty();
}

void UWOMPlayerCombatSystem::TriggerParryCheck()
{
	// 캐릭터가 유효한지 안전 검사
    if (!PlayerCharacter)
    {
       UE_LOG(LogTemp, Warning, TEXT("PlayerCharacter NULL"));
       return;
    }

    // 1. 플레이어의 위치와 정면 방향 벡터 가져오기
    FVector PlayerLocation = PlayerCharacter->GetActorLocation();
    FVector ForwardVector = PlayerCharacter->GetActorForwardVector();

    // 2. 플레이어 정면 20.0f 앞의 위치 계산 (박스의 중심점)
    // Z축(높이) 조절이 필요하다면 FVector(0, 0, OffsetZ)를 더해주시면 됩니다.
    FVector BoxCenterLocation = PlayerLocation + (ForwardVector * 50.0f);

    // 3. 박스의 회전값 설정 (캐릭터가 바라보는 방향으로 박스도 똑같이 회전)
    FQuat BoxRotation = PlayerCharacter->GetActorQuat();

    // 4. 박스 크기 설정 
    // MakeBox는 전체 크기가 아닌 절반 크기(Half Extent)를 매개변수로 받습니다.
    // 100 x 100 x 100 크기의 박스를 원한다면 50.0f를 넣어야 합니다.
    FVector BoxHalfExtent = FVector(20.0f, 100.0f, 100.0f);

    TArray<FOverlapResult> OverlapResults;

    FCollisionQueryParams Params;
    Params.AddIgnoredActor(PlayerCharacter); // 자기 자신은 무시

    // 충돌 가능 오브젝트 타입 지정
    FCollisionObjectQueryParams ObjectParams;
    ObjectParams.AddObjectTypesToQuery(ECC_Pawn);
	ObjectParams.AddObjectTypesToQuery(ECC_WorldDynamic); // 움직이는 물체 (무기, 투사체, 등등)
	ObjectParams.AddObjectTypesToQuery(ECC_PhysicsBody);  // 물리 엔진이 적용된 물체 (굴러오는 바위 등)

    // 5. 영역 검사 수행 (Sweep 대신 순간적인 Overlap 사용)
    bool bHit = GetWorld()->OverlapMultiByObjectType(
       OverlapResults,
       BoxCenterLocation,
       BoxRotation,
       ObjectParams,
       FCollisionShape::MakeBox(BoxHalfExtent),
       Params
    );

    // 디버그 드로우 (박스 그리기)
    //FColor DebugColor = bHit ? FColor::Green : FColor::Red;
    //DrawDebugBox(
    //   GetWorld(),
    //   BoxCenterLocation,
    //   BoxHalfExtent,
    //   BoxRotation,
    //   DebugColor,
    //   false,
    //   1.0f // 1초 동안 표시
    //);

    // 6. 적중 처리
    if (bHit)
    {
       // 적이 방패(박스 영역)와 닿았을 때 적에게 패링 요청
       for (const FOverlapResult& OverlapResult : OverlapResults)
       {
          if (AActor* Actor = OverlapResult.GetActor())
          {
             if (Actor->Implements<UCombatInterface>())
             {
                // 디버그용 구체는 타격점 대신 박스 중심에 그리거나 생략할 수 있습니다.
                //DrawDebugSphere(GetWorld(), BoxCenterLocation, 10.0f, 12, FColor::Cyan, false, 1.0f);
                
                // 한 번에 한 명만 패링할 것이라면 return, 범위 내 모두를 패링하려면 return 제거
                if (ApplyParryToEnemies(Actor))
                {
	                return;
                }
             }
          }
       }
    }
}

bool UWOMPlayerCombatSystem::ApplyParryToEnemies(AActor* TargetActor)
{
	// 패링 요청 처리
	ICombatInterface* ParryTarget = Cast<ICombatInterface>(TargetActor);
	if (ParryTarget)
	{
		UWOMCharacterStatComponent* PlayerStat = PlayerCharacter->GetStat();
		float Damage = PlayerStat ? PlayerStat->GetAttackDamage() : 0.f;
		bool bIsParried = ParryTarget->RequestParry(Damage, PlayerCharacter);

		if (bIsParried)
		{
			AWOMCharacterSS* SSCharacter = Cast<AWOMCharacterSS>(PlayerCharacter);
			if (SSCharacter)
			{
				SSCharacter->ParrySucceed();
				return true;
			}
		}
	}
	return false;
}
