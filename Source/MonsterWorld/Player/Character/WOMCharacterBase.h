// Fill out your copyright notice in the Description page of Project Settings.

#pragma once

#include "CoreMinimal.h"
#include "GameFramework/Character.h"
#include "InputActionValue.h"
#include "Player/GameData/WOMCharacterUtil.h"
#include "Player/CharacterStat/WOMCharacterStatComponent.h"
#include "Common/CombatInterface.h"
#include "Enemy/Enum/MonsterEnums.h"
#include "Player/GameData/WOMCharacterSaveData.h"
#include "WOMCharacterBase.generated.h"


// 전방 선언
class UInputAction;

UCLASS()
class MONSTERWORLD_API AWOMCharacterBase
	: public ACharacter, public ICombatInterface
{
	GENERATED_BODY()

public:
	// Sets default values for this character's properties
	AWOMCharacterBase();

	// Called to bind functionality to input
	virtual void SetupPlayerInputComponent(class UInputComponent* PlayerInputComponent) override;

	// 모든 컴포넌트 세팅이 끝난 후 BeginPlay 이전에 호출되는 초기화 함수
	virtual void PostInitializeComponents() override;

	virtual void AttackDamageCheck(const float Damage, AActor* DamageCauser) override;

	// 데미지 처리 함수
	virtual float TakeDamage(
		float DamageAmount,
		struct FDamageEvent const& DamageEvent,
		class AController* EventInstigator,
		AActor* DamageCauser) override;

	//게임모드의 onmonsterkilled 델리게이트와 일치하는 규격의 수신 함수
	UFUNCTION()
	void HandleOnMonsterKilled(EMonsterType MonsterType);

	// 카메라 쉐이크 재생 함수
	virtual void PlayAttackCameraShake();

	//콤보 UI 업데이트 함수
	virtual void UpdateComboUI();

	void RespawnPlayer();

	// 기본 생성 설정 처리
	void AddBaseSetting();
	
	// 캐릭터 정보 불러오는 함수
	void LoadCharacterSavedData(const EWOMCharacterRestoreState& CurState, const FCharacterSaveData& SaveData);

	void SetEnding();
	
protected:
	// Called when the game starts or when spawned
	virtual void BeginPlay() override;

	virtual void Tick(float DeltaTime) override;
	
	//UFUNCTION()
	void EnddingPlay();

protected:
	// 입력 관련 함수

	// 이동 함수.
	void Move(const FInputActionValue& Value);

	// 회전 함수.
	void Look(const FInputActionValue& Value);

	// 달리기 함수.
	void SprintStart();
	void SprintEnd();

	// 퀵슬롯 아이템 사용 함수
	void UseCurrentQuickSlot();

	// 퀵슬롯 변경 함수
	void ScrollQuickSlot(const FInputActionValue& Value);

	// 상호작용 함수
	void TryInteract();

protected:
	// 죽음 판정 함수
	virtual void SetDead();

	// 죽는 애니메이션 재생 함수
	void PlayDeadAnimation();

	// 피격 애니메이션 재생 함수
	virtual void PlayHitAnimation(const AActor* DamageCauser);

	FName GetHitSectionName(const AActor* DamageCauser);

public:
	void SetupHUDWidget(class UWOMHUDWidget* InHUDWidget);
	FORCEINLINE EWOMCharacterType GetCurrentCharacterType() const { return CharacterType; }

	FORCEINLINE class UInventoryComponent* GetInventory() const { return Inventory; }

	FORCEINLINE class UWOMCharacterStatComponent* GetStat() const { return Stat; }

	FORCEINLINE class UStaticMeshComponent* GetMainWeaponMesh() const { return MainWeapon; }

	FORCEINLINE class UStaticMeshComponent* GetSubWeaponMesh() const { return SubWeapon; }

	FORCEINLINE int32 GetWeaponLevel() const { return WeaponLevel; }
	FORCEINLINE void SetWeaponLevel(const int32 InWeaponLevel) { WeaponLevel = InWeaponLevel; }

	FORCEINLINE int32 GetCurrentCompletedQuestNumber() const { return CurrentCompletedQuestNumber; }
	FORCEINLINE void SetCurrentCompletedQuestNumber(const int32 InCurrentCompletedQuestNumber)
	{
		CurrentCompletedQuestNumber = InCurrentCompletedQuestNumber;
	}

	FORCEINLINE EQuestState GetQuestState() const { return CurrentQuestState; }
	FORCEINLINE void SetQuestState(const EQuestState NewState) { CurrentQuestState = NewState; }

	FORCEINLINE int32 GetCurrentKillCount() const { return CurrentKillCount; }
	
	FORCEINLINE UInputAction* GetInteractInputAction() const { return InteractAction; }

	/** 현재 전투 상태인지 반환합니다. */
	FORCEINLINE bool IsInCombat() const { return bIsInCombat; }

	/** 전투 상태를 설정합니다. 몬스터나 전투 시스템에 의해 호출됩니다. */
	void SetCombatMode(bool bInCombat);
	
	void PlayWeaponUpgradeVFX(int32 Index);

protected:
	/** 현재 전투 중인지 나타내는 플래그 */
	UPROPERTY(VisibleAnywhere, BlueprintReadOnly, Category = "Combat")
	uint8 bIsInCombat : 1;

protected:
	// 컴포넌트 구성
	UPROPERTY(VisibleAnywhere, Category = "Camera")
	TObjectPtr<class USpringArmComponent> SpringArm;

	UPROPERTY(VisibleAnywhere, Category = "Camera")
	TObjectPtr<class UCameraComponent> Camera;

	// 스프링 암 목표 위치와 길이를 보간할 변수
	FVector TargetSpringArmLocation;
	float TargetArmlength;

	// 스프링 암 원본 속성 저장
	const FVector OriginSpringArmLocation = FVector(0.0f, 0.0f, 100.0f);
	const float OriginArmlength = 300.0f;

	// 보간 속도
	UPROPERTY(EditAnywhere, Category = "Camera")
	float CameraInterpSpeed = 5.0f;

	// 주무기 스태틱 메시
	UPROPERTY(VisibleAnywhere, Category = "Weapon")
	TSoftObjectPtr<UStaticMesh> MainWeaponMesh;

	// 주무기 메시 컴포넌트 (오른손)
	UPROPERTY(VisibleAnywhere, BlueprintReadOnly, Category = "Weapon")
	TObjectPtr<class UStaticMeshComponent> MainWeapon;

	// 보조무기 스태틱 메시
	UPROPERTY(VisibleAnywhere, Category = "Weapon")
	TSoftObjectPtr<UStaticMesh> SubWeaponMesh;

	// 보조무기 메시 컴포넌트 (왼손)
	UPROPERTY(VisibleAnywhere, BlueprintReadOnly, Category = "Weapon")
	TObjectPtr<class UStaticMeshComponent> SubWeapon;

	UPROPERTY(EditAnywhere, BlueprintReadOnly, Category = "Weapon")
	int32 WeaponLevel = 0;

	UPROPERTY(EditAnywhere, BlueprintReadOnly, Category = "Quest")
	int32 CurrentCompletedQuestNumber = 0;

	UPROPERTY(EditAnywhere, BlueprintReadOnly, Category = "Quest")
	EQuestState CurrentQuestState = EQuestState::NotStarted;
	
	UPROPERTY(EditAnywhere, BlueprintReadOnly, Category = "Quest")
	int32 CurrentKillCount = 0;
	
	// 튜토리얼 확인 여부를 저장할 배열
	UPROPERTY(EditAnywhere, BlueprintReadWrite, Category = "Player | Tutorial")
	TArray<bool> Comboflag;

protected:
	// 입력 관련

	// 무기와 상관없이 기본으로 깔려있는 기본 이동/시점 조작 매핑
	UPROPERTY(VisibleAnywhere, Category = Input, BlueprintReadOnly)
	TObjectPtr<class UInputMappingContext> BaseMappingContext;

	// 무기별 액션 조작 매핑을 저장할 맵
	UPROPERTY(VisibleAnywhere, Category = Input, BlueprintReadOnly)
	TMap<EWOMCharacterType, class UInputMappingContext*> WeaponTypeMappingContexts;

	// 카메라 조작 입력 액션
	UPROPERTY(VisibleAnywhere, Category = Input, BlueprintReadOnly)
	TObjectPtr<UInputAction> LookAction;

	// 달리기 입력 액션
	UPROPERTY(VisibleAnywhere, Category = Input, BlueprintReadOnly)
	TObjectPtr<UInputAction> SprintAction;

	// 이동 입력 액션
	UPROPERTY(VisibleAnywhere, Category = Input, BlueprintReadOnly)
	TObjectPtr<UInputAction> MoveAction;

	// 퀵슬롯 아이템 사용 입력 액션
	UPROPERTY(VisibleAnywhere, Category = Input, BlueprintReadOnly)
	TObjectPtr<UInputAction> QuickSlotUseAction;

	// 퀵슬롯 변경 입력 액션
	UPROPERTY(VisibleAnywhere, Category = Input, BlueprintReadOnly)
	TObjectPtr<UInputAction> QuickSlotScrollAction;

	// 상호작용 입력 액션
	UPROPERTY(VisibleAnywhere, Category = Input, BlueprintReadOnly)
	TObjectPtr<UInputAction> InteractAction;

	// 걷기 속도
	UPROPERTY(VisibleAnywhere, BlueprintReadOnly, Category = "Movement")
	float WalkSpeed = 500.0f;

	// 달리기 속도
	UPROPERTY(VisibleAnywhere, BlueprintReadOnly, Category = "Movement")
	float SprintSpeed = 1600.0f;

	// 현재 달리기 중인지 판단하는 변수
	UPROPERTY(VisibleAnywhere, BlueprintReadOnly, Category = "Movement")
	uint8 bIsSprint = 0;

	// 스태미나가 0이되서 회복 중인지 판단하는 변수
	UPROPERTY(VisibleAnywhere, BlueprintReadOnly, Category = "Movement")
	uint8 bIsExhausted = 0;

protected:
	// 플레이어 타입 (예: 대검 / 쌍검 / 검방 등)
	UPROPERTY(VisibleAnywhere, BlueprintReadOnly, Category = "Stat")
	EWOMCharacterType CharacterType;

public:
	// 스탯 관련 컴포넌트
	UPROPERTY(VisibleAnywhere, BlueprintReadOnly, Category = "Stat")
	TObjectPtr<class UWOMCharacterStatComponent> Stat;

protected:
	// 인벤토리 컴포넌트
	UPROPERTY(VisibleAnywhere, BlueprintReadOnly, Category = "Inventory")
	TObjectPtr<class UInventoryComponent> Inventory;

public:
	// --- Getter ---
	FORCEINLINE class UWOMNavGuideComponent* GetNavGuide() const { return NavGuide; }

protected:
	// 상호작용 관련
	UPROPERTY(VisibleAnywhere, Category = "Interaction")
	TObjectPtr<class USphereComponent> InteractionTrigger;

	const float InteractDistance = 200.0f;

	UPROPERTY(VisibleAnywhere, Category = "Interaction")
	TArray<TObjectPtr<class AActor>> InteractableActors;

	UPROPERTY(VisibleAnywhere, Category = "Interaction")
	TObjectPtr<class AActor> ExInteractableActor;

	UPROPERTY(VisibleAnywhere, Category = "Interaction")
	TObjectPtr<class AActor> BestInteractableActor;

	// 범위에 들어왔을 때 배열에 추가할 BeginOverlap
	UFUNCTION()
	void OnInteractTriggerBeginOverlap(
		UPrimitiveComponent* OverlappedComponent,
		AActor* OtherActor,
		UPrimitiveComponent* OtherComp,
		int32 OtherBodyIndex,
		bool bFromSweep,
		const FHitResult& SweepResult
	);

	// 범위에서 벗어났을 때 배열에서 빼기 위한 EndOverlap
	UFUNCTION()
	void OnInteractTriggerEndOverlap(
		UPrimitiveComponent* OverlappedComponent,
		AActor* OtherActor,
		UPrimitiveComponent* OtherComp,
		int32 OtherBodyIndex
	);

	// 현재 상호작용 가능 배열 중에서 가장 적합한 대상을 고르는 함수
	void FindBestInteractableActor();

protected:
	// 플레이어 공격 판정 관련
	UPROPERTY(VisibleAnywhere, Category = "Attack")
	TObjectPtr<class UWOMPlayerCombatSystem> CombatSystem;

	// 플레이어의 현재 공격 상태
	UPROPERTY(VisibleAnywhere, Category = "Attack")
	FName CurrentComboState = TEXT("Idle");

	// 콤보 판정에 사용할 타이머.
	FTimerHandle ComboTimerHandle;

	// 콤보 점프를 판정할 때 사용할 플래그.
	UPROPERTY(VisibleAnywhere, Category = "Attack")
	bool bHasNextComboCommand = false;

	// 새로 누른 입력
	UPROPERTY(VisibleAnywhere, Category = "Attack")
	EAttackInputType CurrentBufferedInput;

	// 죽음 몽타주
	UPROPERTY(EditAnywhere, BlueprintReadWrite, Category = "Dead")
	TObjectPtr<class UAnimMontage> DeadMontage;

	// 죽음 대기할 시간 (단위 : 초)
	// float DeadEventDelayTime = 5.0f;

	// 피격 몽타주
	UPROPERTY(EditAnywhere, BlueprintReadWrite, Category = "Attack")
	TObjectPtr<class UAnimMontage> HitMontage;

	// 무적 상태 변수
	UPROPERTY(VisibleAnywhere, Category = "Dash")
	uint8 bIsInvincible : 1;

	// 회피 판정에 사용할 타이머.
	FTimerHandle DodgeTimer;

	// 캐릭터가 적에게 맞을 때 플레이할 카메라 쉐이크 경로
	UPROPERTY(VisibleAnywhere, Category = "Camera  Shake")
	FName CS_HitPath = TEXT("/Game/Player/CameraShake/CShake_Hit.CShake_Hit_C");

protected:
	// 내비게이션 가이드 컴포넌트
	UPROPERTY(VisibleAnywhere, BlueprintReadOnly, Category = "Navigation")
	TObjectPtr<class UWOMNavGuideComponent> NavGuide;
	
protected:
	UPROPERTY(VisibleAnywhere, Category = "Interact")
	TSoftObjectPtr<class USoundBase> InteractSound;

	// 승리
protected:
	// 승리 몽타주
	UPROPERTY(EditAnywhere, BlueprintReadWrite, Category = "Win")
	TObjectPtr<class UAnimMontage> WinMontage;

};
