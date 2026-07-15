// Fill out your copyright notice in the Description page of Project Settings.

#include "Enemy/Character/WOMToadMonster.h"
#include "Game/WOMGameInstance.h"
#include "Component/AC_CombatSystem.h"
#include "Engine/AssetManager.h"
#include "GameData/ToadMonsterStat.h"
#include "Enemy/AI/WOMToadAIController.h"
#include "Player/GameData/WOMCharacterStat.h"
#include "AIController.h"
#include "BrainComponent.h"
#include "BehaviorTree/BlackboardComponent.h"
#include "Enemy/AI/WOMAI.h"
#include "Kismet/KismetSystemLibrary.h"
#include "NiagaraFunctionLibrary.h"
#include "Enemy/Item/WOMItemDrop.h"
#include "Components/CapsuleComponent.h"
#include "GameFramework/CharacterMovementComponent.h"
#include "Player/Item/WOMItemType.h"
#include "DrawDebugHelpers.h"
#include "Player/UI/WOMTutorialWidget.h"

AWOMToadMonster::AWOMToadMonster()
{
	// 시작할 때는 메시 안 보이게 설정.
	//GetMesh()->SetHiddenInGame(true);

	// AIController 클래스 설정.
	AIControllerClass = AWOMToadAIController::StaticClass();
	MonsterType = EMonsterType::Toad;

	CombatSystem = CreateDefaultSubobject<UAC_CombatSystem>(TEXT("CombatSystem"));

	// 맵에서 로드 또는 런타임에 스폰(생성)되는 모든 경웅
	// 미리 지정한 AIController에 빙의되도록 설정.
	AutoPossessAI = EAutoPossessAI::PlacedInWorldOrSpawned;

	//GetCapsuleComponent()->SetCollisionResponseToChannel(ECC_Pawn, ECR_Block);
	
	static ConstructorHelpers::FClassFinder<UUserWidget> TutorialWidgetRef(
		TEXT("/Game/Player/UI/WBP_Tutorial.WBP_Tutorial_C") // 실제 경로에 맞게 수정하세요!
	);

	if (TutorialWidgetRef.Succeeded())
	{
		TutorialWidgetClass = TutorialWidgetRef.Class;
	}
}

void AWOMToadMonster::BeginPlay()
{
	Super::BeginPlay();

	if (UWOMGameInstance* GI = Cast<UWOMGameInstance>(GetGameInstance()))
	{
		if (GI->IsMonsterKilled(GetFName()))
		{
			Destroy();
			return;
		}
	}

	CurrentHp = MaxHp;
}

void AWOMToadMonster::PostInitializeComponents()
{
	Super::PostInitializeComponents();
	
}

void AWOMToadMonster::NPCMeshLoadCompleted()
{
	// 로드가 완료되어 핸들이 유효한지 확인.
	if (NPCMeshHandle.IsValid())
	{
		// 로드된 애셋을 스켈레탈 메시로 변환.
		USkeletalMesh* NPCMesh
			= Cast<USkeletalMesh>(NPCMeshHandle->GetLoadedAsset());

		// 메시 애셋 설정.
		if (NPCMesh)
		{
			// 스켈레탈 메시 애셋 설정.
			GetMesh()->SetSkeletalMesh(NPCMesh);

			// 메시 컴포넌트가 화면에 보이도록 설정.
			GetMesh()->SetHiddenInGame(false);
		}
	}

	// 애셋 로드에 사용했던 핸들 해제.
	NPCMeshHandle->ReleaseHandle();
}

void AWOMToadMonster::SetDead()
{
	Super::SetDead();
	
	UWOMGameInstance* GameInstance = Cast<UWOMGameInstance>(GetGameInstance());
	if (GameInstance)
	{
		GameInstance->RegisterKilledMonster(GetFName());
	}
	
	FTimerHandle TimerHandle;
	GetWorldTimerManager().SetTimer(TimerHandle, this, &AWOMToadMonster::ShowTutorialWidget, 2.0f, false);

}

void AWOMToadMonster::ShowTutorialWidget()
{
	
	UWOMGameInstance* GameInstance = Cast<UWOMGameInstance>(GetGameInstance());
	
	if (!GameInstance->GetTutorialFlags(4))
	{
		
		UUserWidget* WOMTutorialWidget = CreateWidget<UUserWidget>(GetWorld(), TutorialWidgetClass);
		
		if (WOMTutorialWidget)
		{
			UWOMTutorialWidget* TutorialWidget = Cast<UWOMTutorialWidget>(WOMTutorialWidget);
			if (TutorialWidget)
			{
				TutorialWidget->AddToViewport();
				
				TutorialWidget->TutorialOpen(4); 
				
			}
		}
		
		GameInstance->SetTutorialFlags(4);
	}
}

float AWOMToadMonster::GetAIDetectRange() const
{
	return 1500.0f;
}


float AWOMToadMonster::GetAIPatrolRadius() const
{
	return 800.0f;
}



float AWOMToadMonster::GetAIAttackRange() const
{
	// 공격 거리.
	// 캡슐 형태 = 공격 거리 + (공격 반경 x 2).
	//return Stat->GetTotalStat().AttackRange 
		//+ (Stat->GetAttackRadius() * 2);
	return 800.f;
}

float AWOMToadMonster::GetAIRotateSpeed() const
{
	return 2.0f;
}

void AWOMToadMonster::AttackByAI()
{
	UAnimInstance* AnimInstance = GetMesh()->GetAnimInstance();
	if (!AnimInstance || !AttackMontage)
	{
		UE_LOG(LogTemp, Warning, TEXT("[ToadMonster] AttackByAI: 몽타주 없음 → 즉시 완료"));
		NotifyComboActionEnd();
		return;
	}

	AnimInstance->OnMontageEnded.RemoveDynamic(this, &AWOMToadMonster::OnAttackMontageEnded);
	AnimInstance->OnMontageEnded.AddDynamic(this, &AWOMToadMonster::OnAttackMontageEnded);

	// 블랙보드에서 타겟 가져오기
	AActor* Target = nullptr;
	if (AAIController* AICtrl = Cast<AAIController>(GetController()))
	{
		if (UBlackboardComponent* BB = AICtrl->GetBlackboardComponent())
		{
			Target = Cast<AActor>(BB->GetValueAsObject(BBKEY_TARGET));
		}
	}

	FName SelectedSection;
	const float DistToTarget = Target
		? FVector::Dist(GetActorLocation(), Target->GetActorLocation())
		: 0.0f;

	if (Target && DistToTarget >= JumpAttackMinDistance)
	{
		SelectedSection = TEXT("JumpAttack");
		JumpAttackTarget = Target;
		AnimInstance->OnPlayMontageNotifyBegin.RemoveDynamic(this, &AWOMToadMonster::OnJumpAttackNotify);
		AnimInstance->OnPlayMontageNotifyBegin.AddDynamic(this, &AWOMToadMonster::OnJumpAttackNotify);
	}
	else
	{
		// Attack1, Attack2, Fire(Eat4) 중 랜덤
		const TArray<FName> NormalSections = { TEXT("Attack1"), TEXT("Attack2"), TEXT("Fire") };
		SelectedSection = NormalSections[FMath::RandRange(0, NormalSections.Num() - 1)];
	}

	const bool bPlayed = AnimInstance->Montage_Play(AttackMontage) > 0.f;
	AnimInstance->Montage_JumpToSection(SelectedSection, AttackMontage);
	UE_LOG(LogTemp, Log, TEXT("[ToadMonster] 공격 실행: 섹션=%s, 거리=%.0f, 몽타주재생=%s"),
		*SelectedSection.ToString(), DistToTarget, bPlayed ? TEXT("성공") : TEXT("실패"));
}

void AWOMToadMonster::Tick(float DeltaTime)
{
	Super::Tick(DeltaTime);

	if (!bIsJumpMoving) return;

	// XY 평면만 보간 이동, Z는 물리/루트모션에 맡김
	const FVector CurrentLoc = GetActorLocation();
	const FVector Target2D = FVector(JumpTargetLocation.X, JumpTargetLocation.Y, CurrentLoc.Z);
	const FVector NewLoc = FMath::VInterpConstantTo(CurrentLoc, Target2D, DeltaTime, JumpMoveSpeed);
	SetActorLocation(NewLoc, false, nullptr, ETeleportType::TeleportPhysics);
}

void AWOMToadMonster::OnJumpAttackNotify(FName NotifyName, const FBranchingPointNotifyPayload& BranchingPointPayload)
{
	if (NotifyName == TEXT("JumpStart"))
	{
		if (!JumpAttackTarget.IsValid()) return;

		// 타겟 앞 150 유닛을 목표 착지 지점으로 캐싱
		const FVector TargetLoc = JumpAttackTarget->GetActorLocation();
		const FVector Direction = (TargetLoc - GetActorLocation()).GetSafeNormal2D();
		JumpTargetLocation = TargetLoc - Direction * 100.0f;
		bIsJumpMoving = true;
	}
	else if (NotifyName == TEXT("JumpLand"))
	{
		bIsJumpMoving = false;

		if (LandingEffect)
		{
			UNiagaraFunctionLibrary::SpawnSystemAtLocation(this, LandingEffect, GetActorLocation());
		}

		UAnimInstance* AnimInstance = GetMesh()->GetAnimInstance();
		if (AnimInstance)
		{
			AnimInstance->OnPlayMontageNotifyBegin.RemoveDynamic(this, &AWOMToadMonster::OnJumpAttackNotify);
		}

		//DrawDebugSphere(GetWorld(), GetActorLocation(), JumpLandDamageRadius, 24, FColor::Orange, false, 0.5f, 0, 2.f);

		// 착지 위치 기준 구형 범위 내 Pawn에 데미지 적용
		TArray<AActor*> OverlappedActors;
		TArray<TEnumAsByte<EObjectTypeQuery>> ObjectTypes = {
			UEngineTypes::ConvertToObjectType(ECC_Pawn)
		};
		UKismetSystemLibrary::SphereOverlapActors(
			this, GetActorLocation(), JumpLandDamageRadius,
			ObjectTypes, nullptr, TArray<AActor*>{ this }, OverlappedActors);

		for (AActor* OtherActor : OverlappedActors)
		{
			if (ICombatInterface* Target = Cast<ICombatInterface>(OtherActor))
			{
				Target->AttackDamageCheck(JumpLandDamage, this);
			}
		}

		JumpAttackTarget.Reset();
	}
}

void AWOMToadMonster::OnAttackMontageEnded(UAnimMontage* Montage, bool bInterrupted)
{
	if (Montage == AttackMontage)
	{
		GetMesh()->GetAnimInstance()->OnMontageEnded.RemoveDynamic(
			this, &AWOMToadMonster::OnAttackMontageEnded);
		bIsJumpMoving = false;
		NotifyComboActionEnd();
	}
}

void AWOMToadMonster::SetAIAttackDelegate(
	const FAICharacterAttackFinished& InOnAttackFinished)
{
	OnAttackFinished = InOnAttackFinished;
}

void AWOMToadMonster::NotifyComboActionEnd()
{
	Super::NotifyComboActionEnd();
	OnAttackFinished.ExecuteIfBound();
}

void AWOMToadMonster::AttackDamageCheck(const float Damage, AActor* DamageCauser)
{
	if (Cast<AWOMToadMonster>(DamageCauser)) return;
	HandleDamage(Damage);
}

float AWOMToadMonster::TakeDamage(float DamageAmount, struct FDamageEvent const& DamageEvent, class AController* EventInstigator, AActor* DamageCauser)
{
	const float ActualDamage = Super::TakeDamage(DamageAmount, DamageEvent, EventInstigator, DamageCauser);
	HandleDamage(ActualDamage);
	return ActualDamage;
}

bool AWOMToadMonster::RequestParry(float Damage, AActor* DamageCauser)
{
	AAIController* AICtrl = Cast<AAIController>(GetController());
	if (!AICtrl) return false;

	UBlackboardComponent* BB = AICtrl->GetBlackboardComponent();
	// IS_PARRYABLE: ANS_WOMParryWindow NotifyBegin→true, NotifyEnd→false
	// false이면 패리 윈도우 밖이므로 패리 거부
	if (!BB || !BB->GetValueAsBool(BBKEY_IS_PARRYABLE))
	{
		UE_LOG(LogTemp, Warning, TEXT("[Parry] RequestParry 거부 - IS_PARRYABLE=false (패리 윈도우 밖)"));
		return false;
	}

	UE_LOG(LogTemp, Log, TEXT("[Parry] RequestParry 승인 - IS_PARRYABLE=true, Damage=%.1f"), Damage);
	HandleDamage(Damage, true);
	return true;
}

void AWOMToadMonster::HandleDamage(float Damage, bool bFromParry)
{
	if (ActionState == EActionState::Death || ActionState == EActionState::Spawning) return;

	CurrentHp = FMath::Max(0.f, CurrentHp - Damage);
	UE_LOG(LogTemp, Log, TEXT("[ToadMonster] HP: %.1f / %.1f"), CurrentHp, MaxHp);
	SpawnDamageFont(Damage);
	TryHalfHpFlash(CurrentHp, MaxHp);

	if (CurrentHp <= 0.f)
	{
		ActionState = EActionState::Death;

		GetCharacterMovement()->StopMovementImmediately();
		GetCharacterMovement()->DisableMovement();
		GetCapsuleComponent()->SetCollisionEnabled(ECollisionEnabled::NoCollision);
		GetMesh()->SetCollisionEnabled(ECollisionEnabled::NoCollision);
		SetLifeSpan(10.0f);

		if (DropClass)
		{
			AWOMItemDrop* DropItem = GetWorld()->
			SpawnActor<AWOMItemDrop>(DropClass, GetActorLocation(), FRotator::ZeroRotator);
			
			if (DropItem)
			{
				DropItem->SetOwnedItemInfo(INGREDIENT_TOAD, 1);
			}
		}

		if (AAIController* AICtrl = Cast<AAIController>(GetController()))
		{
			if (UBlackboardComponent* BB = AICtrl->GetBlackboardComponent())
			{
				BB->SetValueAsBool(BBKEY_IS_DEAD, true);
			}
			if (AICtrl->BrainComponent)
			{
				AICtrl->BrainComponent->StopLogic(TEXT("Dead"));
			}
		}

		if (UAnimInstance* Anim = GetMesh()->GetAnimInstance())
		{
			Anim->StopAllMontages(0.25f);
		}

		PlayDeathByAI(FAICharacterAttackFinished());
	}
	else
	{
		// bIsOnGround=true: 바닥에 쓰러진 상태 (PlayBeatenByAI bHeavyHit=true 또는 PlayHeavyFallByAI 호출 시 세팅)
		// → IS_PARRIED/IS_STUNNED 세팅 건너뜀. OnRecoveryMontageEnded에서 false로 리셋됨
		if (bIsOnGround)
		{
			UE_LOG(LogTemp, Warning, TEXT("[Parry] HandleDamage 차단 - bIsOnGround=true → IS_PARRIED 세팅 안됨 (Recovery 미완료 의심)"));
			return;
		}

		if (AAIController* AICtrl = Cast<AAIController>(GetController()))
		{
			if (UBlackboardComponent* BB = AICtrl->GetBlackboardComponent())
			{
				if (bFromParry)
				{
					// IS_PARRIED=true: BTTask_PlayStun 또는 BTTask_PlayHeavyFall이 반응해서 스턴 애니 재생
					BB->SetValueAsBool(BBKEY_IS_PARRIED, true);
					UE_LOG(LogTemp, Log, TEXT("[Parry] IS_PARRIED = true 세팅"));
				}
				else if (Damage >= StunThreshold)
				{
					BB->SetValueAsBool(BBKEY_IS_STUNNED, true);
				}
			}
		}
	}
}

void AWOMToadMonster::PlaySpawnAnim(FSimpleDelegate InOnComplete)
{
	InOnComplete.ExecuteIfBound();
}

void AWOMToadMonster::OnSpawnAnimEnded(UAnimMontage* Montage, bool bInterrupted)
{
	if (Montage != RoarMontage) return;
	GetMesh()->GetAnimInstance()->OnMontageEnded.RemoveDynamic(this, &AWOMToadMonster::OnSpawnAnimEnded);
	ActionState = EActionState::Locomotion;
	OnSpawnComplete.ExecuteIfBound();
	OnSpawnComplete.Unbind();
}

void AWOMToadMonster::PlayCombatRoar(FSimpleDelegate InOnComplete)
{
	UAnimInstance* Anim = GetMesh()->GetAnimInstance();
	if (!Anim || !RoarMontage)
	{
		InOnComplete.ExecuteIfBound();
		return;
	}

	OnCombatRoarComplete = InOnComplete;
	ActionState = EActionState::Spawning;
	UE_LOG(LogTemp, Log, TEXT("[Toad] ActionState -> Spawning (무적)"));

	Anim->OnMontageEnded.RemoveDynamic(this, &AWOMToadMonster::OnCombatRoarEnded);
	Anim->OnMontageEnded.AddDynamic(this, &AWOMToadMonster::OnCombatRoarEnded);
	Anim->Montage_Play(RoarMontage);
}

void AWOMToadMonster::OnCombatRoarEnded(UAnimMontage* Montage, bool bInterrupted)
{
	if (Montage != RoarMontage) return;
	GetMesh()->GetAnimInstance()->OnMontageEnded.RemoveDynamic(this, &AWOMToadMonster::OnCombatRoarEnded);
	ActionState = EActionState::Locomotion;
	UE_LOG(LogTemp, Log, TEXT("[Toad] ActionState -> Locomotion (무적 해제)"));
	OnCombatRoarComplete.ExecuteIfBound();
	OnCombatRoarComplete.Unbind();
}

void AWOMToadMonster::PlayRandomIdleByAI(const FAICharacterAttackFinished& InOnFinished)
{
	UAnimInstance* Anim = GetMesh()->GetAnimInstance();
	if (!Anim || !IdleMontage)
	{
		InOnFinished.ExecuteIfBound();
		return;
	}

	OnIdleFinished = InOnFinished;

	static const TArray<FName> Sections = { TEXT("Idle1"),TEXT("Idle2"),TEXT("Idle3"),TEXT("Idle4"),TEXT("Idle5"),TEXT("Idle6"),TEXT("Idle7"), };
	const FName Section = Sections[FMath::RandRange(0, Sections.Num() - 1)];

	Anim->OnMontageEnded.RemoveDynamic(this, &AWOMToadMonster::OnIdleMontageEnded);
	Anim->OnMontageEnded.AddDynamic(this, &AWOMToadMonster::OnIdleMontageEnded);

	Anim->Montage_Play(IdleMontage);
	Anim->Montage_JumpToSection(Section, IdleMontage);
}

void AWOMToadMonster::OnIdleMontageEnded(UAnimMontage* Montage, bool bInterrupted)
{
	if (Montage != IdleMontage) return;
	GetMesh()->GetAnimInstance()->OnMontageEnded.RemoveDynamic(this, &AWOMToadMonster::OnIdleMontageEnded);
	OnIdleFinished.ExecuteIfBound();
}

void AWOMToadMonster::CancelIdleByAI()
{
	UAnimInstance* Anim = GetMesh()->GetAnimInstance();
	if (Anim && IdleMontage)
	{
		Anim->OnMontageEnded.RemoveDynamic(this, &AWOMToadMonster::OnIdleMontageEnded);
		Anim->Montage_Stop(0.25f, IdleMontage);
	}
	OnIdleFinished.Unbind();
}

void AWOMToadMonster::PlayBeatenByAI(bool bHeavyHit, const FAICharacterAttackFinished& InOnFinished)
{
	UAnimInstance* Anim = GetMesh()->GetAnimInstance();
	if (!Anim || !BeatenMontage)
	{
		InOnFinished.ExecuteIfBound();
		return;
	}

	OnBeatenFinished = InOnFinished;

	Anim->OnMontageEnded.RemoveDynamic(this, &AWOMToadMonster::OnBeatenMontageEnded);
	Anim->OnMontageEnded.AddDynamic(this, &AWOMToadMonster::OnBeatenMontageEnded);
	Anim->Montage_Play(BeatenMontage);

	if (bHeavyHit)
	{
		// 에디터에서 HeavyFall 섹션 끝에 Next Section = HeavyGround(Death2) 링크
		bIsOnGround = true;
		UE_LOG(LogTemp, Log, TEXT("[Parry] bIsOnGround = true (PlayBeatenByAI HeavyHit)"));
		Anim->Montage_JumpToSection(TEXT("HeavyFall"), BeatenMontage);
	}
	else
	{
		bIsOnGround = false;
		UE_LOG(LogTemp, Log, TEXT("[Parry] bIsOnGround = false (PlayBeatenByAI 일반)"));
		static const TArray<FName> Sections = { TEXT("Beaten1"), TEXT("Beaten2"), TEXT("Beaten3") };
		Anim->Montage_JumpToSection(Sections[FMath::RandRange(0, Sections.Num() - 1)], BeatenMontage);
	}
}

void AWOMToadMonster::PlayHeavyFallByAI(const FAICharacterAttackFinished& InOnFinished)
{
	UAnimInstance* Anim = GetMesh()->GetAnimInstance();
	if (!Anim || !HeavyFallMontage)
	{
		InOnFinished.ExecuteIfBound();
		return;
	}

	OnHeavyFallFinished = InOnFinished;
	bIsOnGround = true;

	UE_LOG(LogTemp, Log, TEXT("[Parry] bIsOnGround = true (PlayHeavyFallByAI)"));

	Anim->OnMontageEnded.RemoveDynamic(this, &AWOMToadMonster::OnHeavyFallMontageEnded);
	Anim->OnMontageEnded.AddDynamic(this, &AWOMToadMonster::OnHeavyFallMontageEnded);
	Anim->Montage_Play(HeavyFallMontage);
}

void AWOMToadMonster::OnHeavyFallMontageEnded(UAnimMontage* Montage, bool bInterrupted)
{
	if (Montage != HeavyFallMontage) return;
	GetMesh()->GetAnimInstance()->OnMontageEnded.RemoveDynamic(this, &AWOMToadMonster::OnHeavyFallMontageEnded);
	OnHeavyFallFinished.ExecuteIfBound();
}

void AWOMToadMonster::OnBeatenMontageEnded(UAnimMontage* Montage, bool bInterrupted)
{
	if (Montage != BeatenMontage) return;
	GetMesh()->GetAnimInstance()->OnMontageEnded.RemoveDynamic(this, &AWOMToadMonster::OnBeatenMontageEnded);
	OnBeatenFinished.ExecuteIfBound();
}

void AWOMToadMonster::PlayStunByAI(const FAICharacterAttackFinished& InOnFinished)
{
	UAnimInstance* Anim = GetMesh()->GetAnimInstance();
	if (!Anim || !StunMontage)
	{
		InOnFinished.ExecuteIfBound();
		return;
	}

	OnStunFinished = InOnFinished;
	ActionState = EActionState::Stunned;

	// 이전에 강한 피격으로 쓰러진 상태면 바닥 스턴, 아니면 서있는 스턴
	FName Section;
	if (bIsOnGround)
	{
		Section = TEXT("Death2");
	}
	else
	{
		Section = FMath::RandBool() ? TEXT("Stun1") : TEXT("Stun2");
	}

	Anim->OnMontageEnded.RemoveDynamic(this, &AWOMToadMonster::OnStunMontageEnded);
	Anim->OnMontageEnded.AddDynamic(this, &AWOMToadMonster::OnStunMontageEnded);
	Anim->Montage_Play(StunMontage);
	Anim->Montage_JumpToSection(Section, StunMontage);
}

void AWOMToadMonster::OnStunMontageEnded(UAnimMontage* Montage, bool bInterrupted)
{
	if (Montage != StunMontage) return;
	GetMesh()->GetAnimInstance()->OnMontageEnded.RemoveDynamic(this, &AWOMToadMonster::OnStunMontageEnded);
	ActionState = EActionState::Locomotion;
	OnStunFinished.ExecuteIfBound();
}

void AWOMToadMonster::PlayDeathByAI(const FAICharacterAttackFinished& InOnFinished)
{
	UAnimInstance* Anim = GetMesh()->GetAnimInstance();
	if (!Anim || !DeathMontage)
	{
		InOnFinished.ExecuteIfBound();
		return;
	}

	OnDeathFinished = InOnFinished;
	ActionState = EActionState::Death;
	
	SetDead();

	static const TArray<FName> Sections = { TEXT("Death3"), TEXT("Death4"), TEXT("Death5") };
	const FName Section = Sections[FMath::RandRange(0, Sections.Num() - 1)];

	Anim->OnMontageBlendingOut.RemoveDynamic(this, &AWOMToadMonster::OnDeathMontageEnded);
	Anim->OnMontageBlendingOut.AddDynamic(this, &AWOMToadMonster::OnDeathMontageEnded);
	Anim->Montage_Play(DeathMontage);
	Anim->Montage_JumpToSection(Section, DeathMontage);
}

void AWOMToadMonster::OnDeathMontageEnded(UAnimMontage* Montage, bool bInterrupted)
{
	if (Montage != DeathMontage) return;
	GetMesh()->GetAnimInstance()->OnMontageBlendingOut.RemoveDynamic(this, &AWOMToadMonster::OnDeathMontageEnded);
	GetMesh()->bPauseAnims = true;
	if (UWOMGameInstance* GI = Cast<UWOMGameInstance>(GetGameInstance()))
	{
		GI->PlayTownBGM();
	}
	OnDeathFinished.ExecuteIfBound();
}