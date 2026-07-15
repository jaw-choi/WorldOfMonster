// Fill out your copyright notice in the Description page of Project Settings.

#include "Enemy/Character/WOMScorpionMonster.h"
#include "Game/WOMGameInstance.h"
#include "Sound/SoundBase.h"
#include "Engine/AssetManager.h"
#include "GameData/ToadMonsterStat.h"
#include "Enemy/AI/WOMScorpionAIController.h"
#include "Player/GameData/WOMCharacterStat.h"
#include "AIController.h"
#include "BrainComponent.h"
#include "BehaviorTree/BlackboardComponent.h"
#include "Enemy/AI/WOMAI.h"
#include "Component/AC_CombatSystem.h"
#include "Components/CapsuleComponent.h"
#include "GameFramework/CharacterMovementComponent.h"
#include "Enemy/Item/WOMItemDrop.h"
#include "Player/Item/WOMItemType.h"

AWOMScorpionMonster::AWOMScorpionMonster()
{
	AIControllerClass = AWOMScorpionAIController::StaticClass();
	AutoPossessAI = EAutoPossessAI::PlacedInWorldOrSpawned;
	MonsterType = EMonsterType::Scorpion;

	CombatSystem = CreateDefaultSubobject<UAC_CombatSystem>(TEXT("CombatSystem"));
}

// HP 초기화, 집게발 본의 Pawn 충돌 채널을 Ignore로 설정하여 플레이어가 끼이지 않게 함
void AWOMScorpionMonster::BeginPlay()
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

	static const TArray<FName> NoPawnCollisionBones = {
		TEXT("Bip001_R_Hand"),
		TEXT("Bip001_R_Finger0"),
		TEXT("Bip001_L_Hand"),
		TEXT("Bip001_L_Finger0")
	};

	for (const FName& BoneName : NoPawnCollisionBones)
	{
		FBodyInstance* Body = GetMesh()->GetBodyInstance(BoneName);
		if (Body)
		{
			Body->SetResponseToChannel(ECC_Pawn, ECR_Ignore);
		}
	}
}

void AWOMScorpionMonster::PostInitializeComponents()
{
	Super::PostInitializeComponents();
}

void AWOMScorpionMonster::NPCMeshLoadCompleted()
{
	if (NPCMeshHandle.IsValid())
	{
		USkeletalMesh* NPCMesh = Cast<USkeletalMesh>(NPCMeshHandle->GetLoadedAsset());
		if (NPCMesh)
		{
			GetMesh()->SetSkeletalMesh(NPCMesh);
			GetMesh()->SetHiddenInGame(false);
		}
	}
	NPCMeshHandle->ReleaseHandle();
}

void AWOMScorpionMonster::SetDead()
{
	Super::SetDead();
	if (UWOMGameInstance* GI = Cast<UWOMGameInstance>(GetGameInstance()))
	{
		GI->RegisterKilledMonster(GetFName());
	}
}

// AI 탐지 반경 반환
float AWOMScorpionMonster::GetAIDetectRange() const
{
	return 1200.0f;
}

// AI 순찰 반경 반환
float AWOMScorpionMonster::GetAIPatrolRadius() const
{
	return 1000.0f;
}

// AI 공격 사거리 반환 (BT에서 공격 범위 판정에 사용)
float AWOMScorpionMonster::GetAIAttackRange() const
{
	return 800.f;
}

// AI 회전 속도 반환
float AWOMScorpionMonster::GetAIRotateSpeed() const
{
	return 2.0f;
}

// BT에서 공격 명령을 받았을 때 공격 몽타주를 재생하고 섹션으로 점프
void AWOMScorpionMonster::AttackByAI()
{
	UAnimInstance* AnimInstance = GetMesh()->GetAnimInstance();
	if (!AnimInstance || !AttackMontage)
	{
		UE_LOG(LogTemp, Warning, TEXT("[ScorpionMonster] AttackByAI: 몽타주 없음 → 즉시 완료"));
		NotifyComboActionEnd();
		return;
	}

	AnimInstance->OnMontageEnded.RemoveDynamic(this, &AWOMScorpionMonster::OnAttackMontageEnded);
	AnimInstance->OnMontageEnded.AddDynamic(this, &AWOMScorpionMonster::OnAttackMontageEnded);

	//const FName SelectedSection = TEXT("Attack4"); 
	static const TArray<FName> Sections = { TEXT("Attack1"), TEXT("Attack2"),TEXT("Attack3"), TEXT("Attack4") };
	const FName SelectedSection = Sections[FMath::RandRange(0, Sections.Num() - 1)];

	const bool bPlayed = AnimInstance->Montage_Play(AttackMontage) > 0.f;
	AnimInstance->Montage_JumpToSection(SelectedSection, AttackMontage);
	UE_LOG(LogTemp, Log, TEXT("[ScorpionMonster] 공격 실행: 섹션=%s, 몽타주재생=%s"),
		*SelectedSection.ToString(), bPlayed ? TEXT("성공") : TEXT("실패"));
}

// 공격 몽타주 종료 시 델리게이트 해제 및 콤보 종료 처리
void AWOMScorpionMonster::OnAttackMontageEnded(UAnimMontage* Montage, bool bInterrupted)
{
	if (Montage == AttackMontage)
	{
		GetMesh()->GetAnimInstance()->OnMontageEnded.RemoveDynamic(this, &AWOMScorpionMonster::OnAttackMontageEnded);
		NotifyComboActionEnd();
	}
}

// BT의 공격 완료 콜백 델리게이트 저장
void AWOMScorpionMonster::SetAIAttackDelegate(const FAICharacterAttackFinished& InOnAttackFinished)
{
	OnAttackFinished = InOnAttackFinished;
}

// 공격 몽타주 종료 시 BT에 공격 완료를 알림
void AWOMScorpionMonster::NotifyComboActionEnd()
{
	Super::NotifyComboActionEnd();
	OnAttackFinished.ExecuteIfBound();
}

// ICombatInterface: 외부 액터(무기 스윕 등)로부터 데미지를 받을 때 호출
void AWOMScorpionMonster::AttackDamageCheck(const float Damage, AActor* DamageCauser)
{
	if (Cast<AWOMScorpionMonster>(DamageCauser)) return;
	HandleDamage(Damage);
}

// UE 기본 데미지 시스템으로부터 데미지를 받을 때 호출
float AWOMScorpionMonster::TakeDamage(float DamageAmount, struct FDamageEvent const& DamageEvent, class AController* EventInstigator, AActor* DamageCauser)
{
	const float ActualDamage = Super::TakeDamage(DamageAmount, DamageEvent, EventInstigator, DamageCauser);
	HandleDamage(ActualDamage);
	return ActualDamage;
}

// ICombatInterface: 플레이어 패링 요청 처리. IsParryable이 true일 때만 패링 성공(true 반환)
bool AWOMScorpionMonster::RequestParry(float Damage, AActor* DamageCauser)
{
	AAIController* AICtrl = Cast<AAIController>(GetController());
	if (!AICtrl) return false;

	UBlackboardComponent* BB = AICtrl->GetBlackboardComponent();
	if (!BB || !BB->GetValueAsBool(BBKEY_IS_PARRYABLE)) return false;

	HandleDamage(Damage, true);
	return true;
}

// 데미지 처리 공통 로직. 사망/스포닝 중엔 무시. HP가 0이 되면 사망 처리, 아니면 스턴/패링 BB키 설정
void AWOMScorpionMonster::HandleDamage(float Damage, bool bFromParry)
{
	if (ActionState == EActionState::Death || ActionState == EActionState::Spawning) return;

	CurrentHp = FMath::Max(0.f, CurrentHp - Damage);
	UE_LOG(LogTemp, Log, TEXT("[ScorpionMonster] HP: %.1f / %.1f"), CurrentHp, MaxHp);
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
			AWOMItemDrop* DropItem = GetWorld()->SpawnActor<AWOMItemDrop>(DropClass, GetActorLocation(), FRotator::ZeroRotator);
			if (DropItem)
			{
				DropItem->SetOwnedItemInfo(INGREDIENT_SCORPION, 1);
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
		// HeavyFall 중에는 피격 반응 무시
		if (bIsOnGround) return;

		if (AAIController* AICtrl = Cast<AAIController>(GetController()))
		{
			if (UBlackboardComponent* BB = AICtrl->GetBlackboardComponent())
			{
				if (bFromParry)
					BB->SetValueAsBool(BBKEY_IS_PARRIED, true);
				else if (Damage >= StunThreshold)
					BB->SetValueAsBool(BBKEY_IS_STUNNED, true);
			}
		}
	}
}

// BT 피격 태스크 호출. bHeavyHit이면 HeavyFall, 아니면 HitL/R 랜덤 재생
void AWOMScorpionMonster::PlayBeatenByAI(bool bHeavyHit, const FAICharacterAttackFinished& InOnFinished)
{
	UAnimInstance* Anim = GetMesh()->GetAnimInstance();
	if (!Anim || !BeatenMontage)
	{
		InOnFinished.ExecuteIfBound();
		return;
	}

	OnBeatenFinished = InOnFinished;
	Anim->OnMontageEnded.RemoveDynamic(this, &AWOMScorpionMonster::OnBeatenMontageEnded);
	Anim->OnMontageEnded.AddDynamic(this, &AWOMScorpionMonster::OnBeatenMontageEnded);
	Anim->Montage_Play(BeatenMontage);

	if (bHeavyHit)
	{
		bIsOnGround = true;
		Anim->Montage_JumpToSection(TEXT("HeavyFall"), BeatenMontage);
	}
	else
	{
		bIsOnGround = false;
		static const TArray<FName> Sections = { TEXT("HitL"), TEXT("HitR") };
		Anim->Montage_JumpToSection(Sections[FMath::RandRange(0, Sections.Num() - 1)], BeatenMontage);
	}
}

// BT 스턴 태스크 호출. Stun/StunL/StunR 중 랜덤 재생
void AWOMScorpionMonster::PlayStunByAI(const FAICharacterAttackFinished& InOnFinished)
{
	UAnimInstance* Anim = GetMesh()->GetAnimInstance();
	if (!Anim || !StunMontage)
	{
		InOnFinished.ExecuteIfBound();
		return;
	}

	OnStunFinished = InOnFinished;
	Anim->OnMontageEnded.RemoveDynamic(this, &AWOMScorpionMonster::OnStunMontageEnded);
	Anim->OnMontageEnded.AddDynamic(this, &AWOMScorpionMonster::OnStunMontageEnded);
	Anim->Montage_Play(StunMontage);

	static const TArray<FName> Sections = { TEXT("Stun"), TEXT("StunL"), TEXT("StunR") };
	Anim->Montage_JumpToSection(Sections[FMath::RandRange(0, Sections.Num() - 1)], StunMontage);
}

// BT HeavyFall 태스크 호출. bIsOnGround=true로 설정하여 피격 중 재피격 무시
void AWOMScorpionMonster::PlayHeavyFallByAI(const FAICharacterAttackFinished& InOnFinished)
{
	UAnimInstance* Anim = GetMesh()->GetAnimInstance();
	if (!Anim || !HeavyFallMontage)
	{
		InOnFinished.ExecuteIfBound();
		return;
	}

	OnHeavyFallFinished = InOnFinished;
	bIsOnGround = true;
	Anim->OnMontageEnded.RemoveDynamic(this, &AWOMScorpionMonster::OnHeavyFallMontageEnded);
	Anim->OnMontageEnded.AddDynamic(this, &AWOMScorpionMonster::OnHeavyFallMontageEnded);
	Anim->Montage_Play(HeavyFallMontage);
}

// BT 사망 태스크 호출. 블렌드아웃 시작 시점에 애니메이션을 마지막 프레임에서 정지
void AWOMScorpionMonster::PlayDeathByAI(const FAICharacterAttackFinished& InOnFinished)
{
	UAnimInstance* Anim = GetMesh()->GetAnimInstance();
	if (!Anim || !DeathMontage)
	{
		InOnFinished.ExecuteIfBound();
		return;
	}

	OnDeathFinished = InOnFinished;
	Anim->OnMontageBlendingOut.RemoveDynamic(this, &AWOMScorpionMonster::OnDeathMontageEnded);
	Anim->OnMontageBlendingOut.AddDynamic(this, &AWOMScorpionMonster::OnDeathMontageEnded);
	Anim->Montage_Play(DeathMontage);
	
	SetDead();
}

// 피격 몽타주 종료 시 델리게이트 해제 및 BT에 완료 알림
void AWOMScorpionMonster::OnBeatenMontageEnded(UAnimMontage* Montage, bool bInterrupted)
{
	if (Montage == BeatenMontage)
	{
		GetMesh()->GetAnimInstance()->OnMontageEnded.RemoveDynamic(this, &AWOMScorpionMonster::OnBeatenMontageEnded);
		OnBeatenFinished.ExecuteIfBound();
	}
}

// HeavyFall 몽타주 종료 시 델리게이트 해제 및 BT에 완료 알림
void AWOMScorpionMonster::OnHeavyFallMontageEnded(UAnimMontage* Montage, bool bInterrupted)
{
	if (Montage == HeavyFallMontage)
	{
		GetMesh()->GetAnimInstance()->OnMontageEnded.RemoveDynamic(this, &AWOMScorpionMonster::OnHeavyFallMontageEnded);
		OnHeavyFallFinished.ExecuteIfBound();
	}
}

// 스턴 몽타주 종료 시 델리게이트 해제 및 BT에 완료 알림
void AWOMScorpionMonster::OnStunMontageEnded(UAnimMontage* Montage, bool bInterrupted)
{
	if (Montage == StunMontage)
	{
		GetMesh()->GetAnimInstance()->OnMontageEnded.RemoveDynamic(this, &AWOMScorpionMonster::OnStunMontageEnded);
		OnStunFinished.ExecuteIfBound();
	}
}

// 사망 몽타주 블렌드아웃 시작 시 애니메이션 정지(마지막 포즈 유지) 및 BT에 완료 알림
void AWOMScorpionMonster::OnDeathMontageEnded(UAnimMontage* Montage, bool bInterrupted)
{
	if (Montage == DeathMontage)
	{
		GetMesh()->GetAnimInstance()->OnMontageBlendingOut.RemoveDynamic(this, &AWOMScorpionMonster::OnDeathMontageEnded);
		GetMesh()->bPauseAnims = true;
		if (UWOMGameInstance* GI = Cast<UWOMGameInstance>(GetGameInstance()))
		{
			GI->PlayTownBGM();
		}
		OnDeathFinished.ExecuteIfBound();
	}
}

// AI Controller로부터 호출. SpawnMontage 재생 후 완료 시 콜백(RunAI) 실행
void AWOMScorpionMonster::PlaySpawnAnim(FSimpleDelegate InOnComplete)
{
	InOnComplete.ExecuteIfBound();
}

// 등장 몽타주 종료 시 ActionState를 Locomotion으로 복구하고 BT 시작 콜백 실행
void AWOMScorpionMonster::OnSpawnAnimEnded(UAnimMontage* Montage, bool bInterrupted)
{
	if (Montage != SpawnMontage) return;
	GetMesh()->GetAnimInstance()->OnMontageEnded.RemoveDynamic(this, &AWOMScorpionMonster::OnSpawnAnimEnded);
	ActionState = EActionState::Locomotion;
	OnSpawnComplete.ExecuteIfBound();
	OnSpawnComplete.Unbind();
}

void AWOMScorpionMonster::PlayCombatRoar(FSimpleDelegate InOnComplete)
{
	UAnimInstance* Anim = GetMesh()->GetAnimInstance();
	if (!Anim || !RoarMontage)
	{
		InOnComplete.ExecuteIfBound();
		return;
	}

	OnCombatRoarComplete = InOnComplete;
	ActionState = EActionState::Spawning;
	UE_LOG(LogTemp, Log, TEXT("[Scorpion] ActionState -> Spawning (무적)"));

	Anim->OnMontageEnded.RemoveDynamic(this, &AWOMScorpionMonster::OnCombatRoarEnded);
	Anim->OnMontageEnded.AddDynamic(this, &AWOMScorpionMonster::OnCombatRoarEnded);
	Anim->Montage_Play(RoarMontage);
}

void AWOMScorpionMonster::OnCombatRoarEnded(UAnimMontage* Montage, bool bInterrupted)
{
	if (Montage != RoarMontage) return;
	GetMesh()->GetAnimInstance()->OnMontageEnded.RemoveDynamic(this, &AWOMScorpionMonster::OnCombatRoarEnded);
	ActionState = EActionState::Locomotion;
	UE_LOG(LogTemp, Log, TEXT("[Scorpion] ActionState -> Locomotion (무적 해제)"));
	OnCombatRoarComplete.ExecuteIfBound();
	OnCombatRoarComplete.Unbind();
}
