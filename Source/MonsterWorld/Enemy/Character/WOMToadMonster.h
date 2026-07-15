// Fill out your copyright notice in the Description page of Project Settings.

#pragma once

#include "CoreMinimal.h"
#include "Enemy/Character/WOMEnemyBase.h"
#include "Engine/StreamableManager.h"
#include "Enemy/Interface/WOMEnemyAIInterface.h"
#include "Animation/AnimMontage.h"
#include "Common/CombatInterface.h"

#include "WOMToadMonster.generated.h"

/**
 *
 */
UCLASS()
class MONSTERWORLD_API AWOMToadMonster : public AWOMEnemyBase, public IWOMEnemyAIInterface, public ICombatInterface
{
	GENERATED_BODY()
public:
	AWOMToadMonster();

	virtual void AttackDamageCheck(const float Damage, AActor* DamageCauser) override;
	virtual bool RequestParry(float Damage, AActor* DamageCauser) override;
	virtual float TakeDamage(float DamageAmount, struct FDamageEvent const& DamageEvent, class AController* EventInstigator, AActor* DamageCauser) override;

	// AN_ToadRecovery AnimNotify에서 호출 - HeavyFall 몽타주 내 Recovery 시작 시점에 bIsOnGround 리셋
	FORCEINLINE void SetIsOnGround(bool bValue) { bIsOnGround = bValue; }

protected:
	virtual void BeginPlay() override;

	// 랜덤으로 메시 로드 처리를 위해 선언.
	virtual void PostInitializeComponents() override;

	// NPC 메시의 로드가 완료되면 호출될 콜백 함수.
	void NPCMeshLoadCompleted();

	// NPC에서 부가적으로 죽었을 때 처리를 위해 오버라이드.
	void SetDead() override;
	
	void ShowTutorialWidget();

	// config 파일에 설정된 경로 값을 배열로 관리.
	UPROPERTY(config)
	TArray<FSoftObjectPath> NPCMeshes;

	// 비동기 방식으로 애셋을 로드하기 위한 핸들.
	TSharedPtr<FStreamableHandle> NPCMeshHandle;

	UPROPERTY(EditAnywhere, Category = "AI")
	TObjectPtr<class UAnimMontage> AttackMontage;

	// 섹션: Eat1, Eat2, Massage
	UPROPERTY(EditAnywhere, Category = "AI")
	TObjectPtr<class UAnimMontage> IdleMontage;

	// 섹션: Beaten1, Beaten2, Beaten3 / HeavyFall(Death1→Death2 에디터 링크)
	UPROPERTY(EditAnywhere, Category = "AI")
	TObjectPtr<class UAnimMontage> BeatenMontage;

	// 패링 피격 시 강제 다운 애니메이션
	UPROPERTY(EditAnywhere, Category = "AI")
	TObjectPtr<class UAnimMontage> HeavyFallMontage;

	// bIsOnGround에 따라 Death2(바닥스턴), Stun1, Stun2 중 선택
	UPROPERTY(EditAnywhere, Category = "AI")
	TObjectPtr<class UAnimMontage> StunMontage;

	// 섹션: Death3, Death4, Death5 랜덤
	UPROPERTY(EditAnywhere, Category = "AI")
	TObjectPtr<class UAnimMontage> DeathMontage;

	// JumpLand 이후 등장 포효 (Roar2)
	UPROPERTY(EditAnywhere, Category = "AI")
	TObjectPtr<class UAnimMontage> RoarMontage;

	UPROPERTY(VisibleAnywhere, Category = "Combat")
	TObjectPtr<class UAC_CombatSystem> CombatSystem;

	UPROPERTY(EditAnywhere, Category = "Drop")
	TSubclassOf<class AWOMItemDrop> DropClass;

	UPROPERTY(EditAnywhere, Category = "Stat")
	float MaxHp = 100.f;

	// 이 값 미만의 데미지는 피격 애니메이션(IS_STUNNED)을 발생시키지 않음
	UPROPERTY(EditAnywhere, Category = "Stat")
	float StunThreshold = 0.f;

	UPROPERTY(VisibleAnywhere, BlueprintReadOnly, Category = "Stat")
	float CurrentHp = 0.f;

	// 이 거리 이상이면 JumpAttack, 미만이면 근거리 공격
	UPROPERTY(EditAnywhere, Category = "AI")
	TObjectPtr<class UNiagaraSystem> LandingEffect;

	UPROPERTY(EditAnywhere, Category = "AI")
	float JumpAttackMinDistance = 600.0f;

	// JumpAttack 중 XY 이동 속도 (units/sec)
	UPROPERTY(EditAnywhere, Category = "AI")
	float JumpMoveSpeed = 600.0f;

	// 착지 시 데미지 적용 반경
	UPROPERTY(EditAnywhere, Category = "AI")
	float JumpLandDamageRadius = 200.0f;

	// 착지 시 적용할 데미지 양
	UPROPERTY(EditAnywhere, Category = "AI")
	float JumpLandDamage = 20.0f;

	// JumpAttack 데미지용 타겟 (약 참조)
	TWeakObjectPtr<AActor> JumpAttackTarget;

	// JumpStart notify 시 캐싱된 목표 XY 위치
	FVector JumpTargetLocation;

	// JumpStart~JumpLand 사이 Tick 이동 여부
	bool bIsJumpMoving = false;

	void HandleDamage(float Damage, bool bFromParry = false);
	
	UPROPERTY(EditDefaultsOnly, Category = "UI")
	TSubclassOf<class UWOMTutorialWidget> TutorialWidgetClass;

	// Inherited via IABCharacterAIInterface
	virtual float GetAIPatrolRadius() const override;
	virtual float GetAIDetectRange() const override;
	virtual float GetAIAttackRange() const override;
	virtual float GetAIRotateSpeed() const override;
	virtual void AttackByAI() override;
	virtual void Tick(float DeltaTime) override;

	UFUNCTION()
	void OnAttackMontageEnded(UAnimMontage* Montage, bool bInterrupted);

	// "JumpStart" / "JumpLand" notify 처리
	UFUNCTION()
	void OnJumpAttackNotify(FName NotifyName, const FBranchingPointNotifyPayload& BranchingPointPayload);

	virtual void SetAIAttackDelegate(
		const FAICharacterAttackFinished& InOnAttackFinished
	) override;

	FAICharacterAttackFinished OnAttackFinished;

	virtual void NotifyComboActionEnd() override;

public:
	// 스폰 등장 애니메이션 — 완료 후 InOnComplete 호출 (AIController에서 BT 시작)
	void PlaySpawnAnim(FSimpleDelegate InOnComplete);

	// 전투 시작 포효 — 완료 후 InOnComplete 호출
	void PlayCombatRoar(FSimpleDelegate InOnComplete);

	// BT Task에서 호출하는 함수들
	void PlayRandomIdleByAI(const FAICharacterAttackFinished& InOnFinished);
	void CancelIdleByAI();
	void PlayBeatenByAI(bool bHeavyHit, const FAICharacterAttackFinished& InOnFinished);
	void PlayStunByAI(const FAICharacterAttackFinished& InOnFinished);
	void PlayHeavyFallByAI(const FAICharacterAttackFinished& InOnFinished);
	void PlayDeathByAI(const FAICharacterAttackFinished& InOnFinished);

private:
	FAICharacterAttackFinished OnIdleFinished;
	FAICharacterAttackFinished OnBeatenFinished;
	FAICharacterAttackFinished OnStunFinished;
	FAICharacterAttackFinished OnHeavyFallFinished;
	FAICharacterAttackFinished OnDeathFinished;

	// 강한 피격으로 쓰러진 상태 여부 (Stun 섹션 선택에 사용)
	bool bIsOnGround = false;

	UFUNCTION()
	void OnIdleMontageEnded(UAnimMontage* Montage, bool bInterrupted);

	UFUNCTION()
	void OnBeatenMontageEnded(UAnimMontage* Montage, bool bInterrupted);

	UFUNCTION()
	void OnHeavyFallMontageEnded(UAnimMontage* Montage, bool bInterrupted);

	UFUNCTION()
	void OnStunMontageEnded(UAnimMontage* Montage, bool bInterrupted);

	UFUNCTION()
	void OnSpawnAnimEnded(UAnimMontage* Montage, bool bInterrupted);

	UFUNCTION()
	void OnCombatRoarEnded(UAnimMontage* Montage, bool bInterrupted);

	FSimpleDelegate OnSpawnComplete;
	FSimpleDelegate OnCombatRoarComplete;

	UFUNCTION()
	void OnDeathMontageEnded(UAnimMontage* Montage, bool bInterrupted);
};
