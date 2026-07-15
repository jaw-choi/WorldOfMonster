// Fill out your copyright notice in the Description page of Project Settings.


#include "Player/Character/Bow/WOMCharacterBow.h"

#include "EnhancedInputComponent.h"
#include "EnhancedInputSubsystems.h"
#include "Player/GameData/WOMCharacterUtil.h"
#include "WOM_Bow_ComboActionData.h"
#include "Components/CapsuleComponent.h"
#include "GameData/WOMGameSingleton.h"
#include "Player/Animation/WOMPlayerAnimationInstance.h"
#include "GameFramework/CharacterMovementComponent.h"
#include "GameFramework/SpringArmComponent.h"
#include "Player/UI/WOMHUDWidget.h"
#include "Player/Character/WOMPlayerController.h"

//#include "Blueprint/UserWidget.h"


AWOMCharacterBow::AWOMCharacterBow()
{
	Comboflag.Init(false, 4);

	// 좌클릭 입력 액션 바인드
	static ConstructorHelpers::FObjectFinder<UInputAction> LeftAttackActionRef(
		TEXT("/Game/Player/Input/Actions/Bow/IA_LeftClickBow.IA_LeftClickBow")
	);

	if (LeftAttackActionRef.Succeeded())
	{
		LeftAttackAction = LeftAttackActionRef.Object;
	}

	// 우클릭 입력 액션 바인드
	static ConstructorHelpers::FObjectFinder<UInputAction> RightAttackActionRef(
		TEXT("/Game/Player/Input/Actions/Bow/IA_RightClickBow.IA_RightClickBow")
	);

	if (RightAttackActionRef.Succeeded())
	{
		RightAttackAction = RightAttackActionRef.Object;
	}

	// ctrl 입력 액션 바인드
	static ConstructorHelpers::FObjectFinder<UInputAction> CtrlActionRef(
		TEXT("/Game/Player/Input/Actions/Bow/IA_CtrlBow.IA_CtrlBow")
	);

	if (CtrlActionRef.Succeeded())
	{
		CtrlAction = CtrlActionRef.Object;
	}

	//Ctrl + 좌클릭 바인드
	static ConstructorHelpers::FObjectFinder<UInputAction> CtrlLeftClickActionRef(
		TEXT("/Game/Player/Input/Actions/Bow/IA_Ctrl+LeftClickBow.IA_Ctrl+LeftClickBow")
	);

	if (CtrlLeftClickActionRef.Succeeded())
	{
		CtrlLeftClickAction = CtrlLeftClickActionRef.Object;
	}

	//스페이스바 바인드
	static ConstructorHelpers::FObjectFinder<UInputAction> DashActionRef(
		TEXT("/Game/Player/Input/Actions/Bow/IA_SpaceBarBow.IA_SpaceBarBow")
	);

	if (DashActionRef.Succeeded())
	{
		DashAction = DashActionRef.Object;
	}

	// 콤보 액션 데이터 에셋
	static ConstructorHelpers::FObjectFinder<UWOM_Bow_ComboActionData> ComboActionDataRef(
		TEXT("/Game/Player/GameData/Bow/WomBowCombo.WOMBowCombo")
	);

	if (ComboActionDataRef.Succeeded())
	{
		//UE_LOG(LogTemp, Log, TEXT("ComboActionData is Loaded"));
		ComboActionData = ComboActionDataRef.Object;
	}

	CharacterType = EWOMCharacterType::Bow;

	// Quiver 컴포넌트
	Quiver = CreateDefaultSubobject<UStaticMeshComponent>(TEXT("Quiver"));

	// 주무기 매시 세팅
	FSoftObjectPath MainWeaponMeshPath(
		TEXT("/Game/Player/Dark_Knight/Weapon/Bow/SM_AA_BOW.SM_AA_BOW"));

	// TSoftObjectPtr에 할당
	MainWeaponMesh = MainWeaponMeshPath;

	//화살통 메시 세팅
	// 계층 설정
	MainWeapon->SetupAttachment(GetMesh(), BOW_MAINWEAPON_SOCKET);

	// 화살통 매시 세팅
	FSoftObjectPath QuiverMeshPath(
		TEXT("/Game/Player/Dark_Knight/Weapon/Bow/SM_SM_MergeQuiver.SM_SM_MergeQuiver"));

	// TSoftObjectPtr에 할당
	QuiverMesh = QuiverMeshPath;

	// 계층 설정
	Quiver->SetupAttachment(GetMesh(), BOW_QUIVER_SOCKET);

	// 화살 매시 세팅
	FSoftObjectPath SubWeaponMeshPath(
		TEXT("/Game/Player/Dark_Knight/Weapon/Bow/SM_AA_ARROW.SM_AA_ARROW"));

	// TSoftObjectPtr에 할당
	SubWeaponMesh = SubWeaponMeshPath;

	// // 계층 설정
	SubWeapon->SetupAttachment(GetMesh(), BOW_ARROW_SOCKET);

	ArrowClass = AArrow::StaticClass();


	CurrentBowMoveInput = FVector2D::ZeroVector;

	static ConstructorHelpers::FClassFinder<UCameraShakeBase> BowShakeRef(
		TEXT("/Game/Player/CameraShake/CShake_BowCasting.CShake_BowCasting_C")
	);
	if (BowShakeRef.Succeeded())
	{
		BowCommonShakeClass = BowShakeRef.Class;
	}

	CurrentBowMoveInput = FVector2D::ZeroVector;
}

void AWOMCharacterBow::Tick(float DeltaSeconds)
{
	Super::Tick(DeltaSeconds);

	//UE_LOG(LogTemp,Log,TEXT("CurrentState: %s, bisAime: %s"),*CurrentComboState.ToString(),bIsAimming?TEXT("True"):TEXT("False"));

	// 카메라 위치 부드럽게 이동
	FVector CurrentLoc = SpringArm->GetRelativeLocation();
	if (!SpringArm->GetRelativeLocation().Equals(TargetSpringArmLocation, 0.1f))
	{
		//FVector NewLoc = FMath::VInterpTo(SpringArm->GetRelativeLocation(), TargetSpringArmLocation, DeltaSeconds, CameraInterpSpeed);
		//SpringArm->SetRelativeLocation(NewLoc);
		FVector NewLoc = FMath::VInterpTo(CurrentLoc, TargetSpringArmLocation, DeltaSeconds, CameraInterpSpeed);
		SpringArm->SetRelativeLocation(NewLoc);
	}

	// 카메라 길이 부드럽게 조절
	float CurrentLength = SpringArm->TargetArmLength;
	if (!FMath::IsNearlyEqual(SpringArm->TargetArmLength, TargetArmlength, 0.1f))
	{
		//float NewLength = FMath::FInterpTo(SpringArm->TargetArmLength, TargetArmlength, DeltaSeconds, CameraInterpSpeed);
		//SpringArm->TargetArmLength = NewLength;
		float NewLength = FMath::FInterpTo(CurrentLength, TargetArmlength, DeltaSeconds, CameraInterpSpeed);
		SpringArm->TargetArmLength = NewLength;
	}

	if (bIsAimming) // 조준 중일 때만 계산하도록 최적화 가능
	{
		FRotator ControlRot = GetControlRotation();
		FRotator ActorRot = GetActorRotation();

		// 단순히 Pitch만 넘기는 게 아니라, Delta를 계산해서 넘겨주는 게 
		// 에임 오프셋(AO) 노드에서 정확한 좌표값(-90~90 등)으로 인식하기 좋습니다.
		FRotator Delta = (ControlRot - ActorRot).GetNormalized();

		GetCharacterMovement()->MaxWalkSpeed = AimWalkSpeed;

		AimPitch = Delta;
	}
	else
	{
		// 조준을 풀었을 때 서서히 정면(0,0,0)으로 돌아오게 하고 싶다면 보간(Interp)을 추가할 수 있습니다.
		AimPitch = FMath::RInterpTo(AimPitch, FRotator::ZeroRotator, DeltaSeconds, 5.0f);
	}

	if (bIsCasting)
	{
		float ElapsedTime = GetWorld()->GetTimeSeconds() - CastingStartTime;

		// 0.5초가 지났고, 아직 쉐이크가 작동 중이지 않다면 루프 모드로 재생
		if (ElapsedTime >= 0.5f && !ActiveBowShake)
		{
			PlayBowCameraShake(BowCommonShakeClass, true);
		}
	}
	
	// //UE_LOG(LogTemp, Warning, TEXT("CurrentCompletedQuestNumber: %d"),CurrentCompletedQuestNumber );
	// UE_LOG(LogTemp, Warning, TEXT("CurrentQuestState: %s"),*UEnum::GetValueAsString(CurrentQuestState) );

	if (!Comboflag.Contains(false)&&CurrentCompletedQuestNumber==0)

	{
		FWOMQuestData CachedQuestData;
		bool isSuccess = UWOMGameSingleton::Get().GetQuestData(CurrentCompletedQuestNumber, CachedQuestData);

		if (CurrentQuestState != EQuestState::InProgress)
		{
			return;
		}

		AWOMPlayerController* PC = Cast<AWOMPlayerController>(GetController());
		
		CurrentQuestState = EQuestState::ObjectiveMet;

		UWOMGameSingleton::Get().AddLogOnHUD(TEXT("Quest Clear!"));

		if (PC)
		{
			PC->UpdateQuestSuccess();
		}
	}
	
	
}

void AWOMCharacterBow::SetAimWidget(UWOMHUDWidget* Widget)
{
	HUDWidget = Widget;
}

void AWOMCharacterBow::UpdateComboUI()
{
	Super::UpdateComboUI();
	if (!ComboActionData)
	{
		return;
	}
	UWOMGameSingleton::Get().ClearComboUIOnHUD();

	FString CUrrentStateStr = CurrentComboState.ToString();

	const FComboNodeDataBow* CurrentNode = ComboActionData->ComboGraph.Find(CurrentComboState);
	if (CurrentNode)
	{
		for (const FComboTransitionBow& Transition : CurrentNode->NextTransitions)
		{
			FString UIName = WOMComboUIHelper::GetStateUIName(Transition.NextStateID.ToString(), CharacterType);
			TSoftObjectPtr<UTexture2D> UIIcon = WOMComboUIHelper::GetInputIcon(Transition.InputType);

			UWOMGameSingleton::Get().AddComboUIOnHUD(UIIcon, UIName);
		}
	}
}

void AWOMCharacterBow::NotifyFireArrow3()
{
	//ToDone 카메라 움직임
	TargetArmlength = 350.0f;
	FireArrow();
}

void AWOMCharacterBow::BeginPlay()
{
	Super::BeginPlay();

	// 주무기 애셋이 로드 됐는지 확인
	if (MainWeaponMesh.IsPending())
	{
		// 로드 안됐다면 동기 방식으로 메시 애셋 로드
		MainWeaponMesh.LoadSynchronous();
	}

	MainWeapon->SetStaticMesh(MainWeaponMesh.Get());
	MainWeapon->SetCollisionEnabled(ECollisionEnabled::NoCollision);

	// 화살통 애셋이 로드 됐는지 확인
	if (QuiverMesh.IsPending())
	{
		// 로드 안됐다면 동기 방식으로 메시 애셋 로드
		QuiverMesh.LoadSynchronous();
	}

	Quiver->SetStaticMesh(QuiverMesh.Get());

	// 화살 애셋이 로드 됐는지 확인
	if (SubWeaponMesh.IsPending())
	{
		// 로드 안됐다면 동기 방식으로 메시 애셋 로드
		SubWeaponMesh.LoadSynchronous();
	}

	SubWeapon->SetStaticMesh(SubWeaponMesh.Get());

	SubWeapon->SetHiddenInGame(true);

	//HP가 Zero가 되면 에임이 풀리게 델리게이트 지정
	Stat->OnHPZero.AddUObject(this, &AWOMCharacterBow::RightAttackReleased);
}

void AWOMCharacterBow::SetupPlayerInputComponent(UInputComponent* PlayerInputComponent)
{
	Super::SetupPlayerInputComponent(PlayerInputComponent);

	// 입력 매핑 컨텍스트 설정.
	APlayerController* PlayerController = Cast<APlayerController>(GetController());
	if (PlayerController)
	{
		UEnhancedInputLocalPlayerSubsystem* InputSystem
			= ULocalPlayer::GetSubsystem<UEnhancedInputLocalPlayerSubsystem>(PlayerController->GetLocalPlayer());

		if (InputSystem && WeaponTypeMappingContexts.Contains(CharacterType))
		{
			// 향상된 입력 시스템에서 IMC는 중첩해서 적용 가능
			// 베이스 입력을 우선순위 0으로 두었으니 무기 입력은 1로 설정
			InputSystem->AddMappingContext(WeaponTypeMappingContexts[CharacterType], 1);
		}
	}

	UEnhancedInputComponent* EnhancedInputComponent = Cast<UEnhancedInputComponent>(PlayerInputComponent);
	if (EnhancedInputComponent)
	{
		EnhancedInputComponent->BindAction(
			RightAttackAction,
			ETriggerEvent::Started,
			this,
			&AWOMCharacterBow::RightAttackPressed
		);

		EnhancedInputComponent->BindAction(
			RightAttackAction,
			ETriggerEvent::Completed,
			this,
			&AWOMCharacterBow::RightAttackReleased
		);

		EnhancedInputComponent->BindAction(
			LeftAttackAction,
			ETriggerEvent::Started,
			this,
			&AWOMCharacterBow::LeftAttackPressed
		);

		EnhancedInputComponent->BindAction(
			LeftAttackAction,
			ETriggerEvent::Completed,
			this,
			&AWOMCharacterBow::LeftAttackReleased
		);

		EnhancedInputComponent->BindAction(
			CtrlAction,
			ETriggerEvent::Started,
			this,
			&AWOMCharacterBow::CtrlPressed
		);

		EnhancedInputComponent->BindAction(
			CtrlLeftClickAction,
			ETriggerEvent::Started,
			this,
			&AWOMCharacterBow::CtrlLeftClickPressed
		);

		EnhancedInputComponent->BindAction(
			DashAction,
			ETriggerEvent::Started,
			this,
			&AWOMCharacterBow::SpaceBarPressed
		);

		EnhancedInputComponent->BindAction(
			MoveAction,
			ETriggerEvent::Triggered,
			this,
			&AWOMCharacterBow::BowMove
		);

		EnhancedInputComponent->BindAction(
			MoveAction,
			ETriggerEvent::Completed,
			this,
			&AWOMCharacterBow::BowMove
		);
	}
}

void AWOMCharacterBow::ProcessComboCommand(EAttackInputType InputType)
{
	// 처음 공격을 시작하는 경우
	if (CurrentComboState == FName("Idle") || CurrentComboState == FName("State_Aim"))
	{
		
		const FComboNodeDataBow* CurrentNode = ComboActionData->ComboGraph.Find(CurrentComboState);
		if (!CurrentNode)
		{
			UE_LOG(LogTemp, Warning, TEXT("ProcessComboCommand failed: Current node not found. State = %s"),
			       *CurrentComboState.ToString());
			return;
		}

		for (const FComboTransitionBow& Transition : CurrentNode->NextTransitions)
		{
			if (Transition.InputType == InputType)
			{
				CurrentComboState = Transition.NextStateID;

				//공격할때 스테미나 없으면 실행 안하고 원래 상태로 되돌리기
				if (CurrentComboState == FName("State_Casting") || CurrentComboState == FName("State_Attack3_1"))
				{
					if (Stat->GetCurrentStamina() < 30.0f)
					{
						CurrentComboState = bIsAimming ? FName("State_Aim") : FName("Idle");
						UpdateComboUI();
						return;
					}
				}

				if (CurrentComboState == FName("State_Attack2"))
				{
					if (Stat->GetCurrentStamina() < 60.0f)
					{
						CurrentComboState = bIsAimming ? FName("State_Aim") : FName("Idle");
						UpdateComboUI();
						return;
					}
				}

				if (CurrentComboState == FName("State_Attack3_1"))
				{
					if (Stat->GetCurrentStamina() < 90.0f)
					{
						CurrentComboState = bIsAimming ? FName("State_Aim") : FName("Idle");
						UpdateComboUI();
						return;
					}
				}

				//대시할때 스테미나 없으면 실행안하고 원래 상태로 되돌리기
				if (CurrentComboState == FName("State_Dash"))
				{
					if (Stat->GetCurrentStamina() < 10.0f)
					{
						CurrentComboState = bIsAimming ? FName("State_Aim") : FName("Idle");
						UpdateComboUI();
						return;
					}
				}

				//casting으로 바꿀때 처리
				if (CurrentComboState == FName("State_Casting"))
				{
					bIsCasting = true;

					CastingStartTime = GetWorld()->GetTimeSeconds();

					UAnimInstance* AnimInstance = GetMesh()->GetAnimInstance();
					UWOMPlayerAnimationInstance* WOMAnimInstance = Cast<UWOMPlayerAnimationInstance>(AnimInstance);
					if (WOMAnimInstance)
					{
						WOMAnimInstance->SetBIsCasting(true);
					}
				}

				ExecuteComboState();
				UpdateComboUI();
				return;
			}
		}
	}
	else if (CurrentComboState == FName("State_Casting"))
	{
		const FComboNodeDataBow* CurrentNode = ComboActionData->ComboGraph.Find(CurrentComboState);
		if (!CurrentNode) return;

		for (const FComboTransitionBow& Transition : CurrentNode->NextTransitions)
		{
			// 캐스팅 중 마우스를 뗀 입력이 들어왔다면 예약 버퍼로 보내지 않고 즉시 실행합니다.
			if (Transition.InputType == InputType)
			{
				CurrentComboState = Transition.NextStateID; // 여기서 State_Attack1로 변경됨
				ExecuteComboState();
				UpdateComboUI();
				return;
			}
		}
	}

	// 이미 공격 중인 경우: 타이머가 살아있다면 입력 버퍼에 저장
	else if (ComboTimerHandle.IsValid())
	{
		bHasNextComboCommand = true;
		CurrentBufferedInput = InputType;
	}
}

void AWOMCharacterBow::ExecuteComboState()
{
	const FComboNodeDataBow* CurrentNode = ComboActionData->ComboGraph.Find(CurrentComboState);
	if (!CurrentNode || !CurrentNode->ComboMontage)
	{
		UE_LOG(LogTemp, Warning, TEXT("CurrentNode or ComboMontage is Null"));
		return;
	}

	if (CurrentComboState == FName("State_Casting") || CurrentComboState == FName("State_Attack3_2"))
	{
		if (SubWeapon)
		{
			SubWeapon->SetHiddenInGame(false);
		}
	}

	if (CurrentComboState == FName("State_Attack1"))
	{
		float CurrentStamina = Stat->GetCurrentStamina();;
		Stat->SetStamina(CurrentStamina - 30.0f);
		FireArrow();

	}

	if (CurrentComboState == FName("State_Attack2"))
	{
		float CurrentStamina = Stat->GetCurrentStamina();;
		Stat->SetStamina(CurrentStamina - 60.0f);
		FireArrow();

	}

	if (CurrentComboState == FName("State_Attack3_1"))
	{
		float CurrentStamina = Stat->GetCurrentStamina();;
		Stat->SetStamina(CurrentStamina - 90.0f);

	}

	if (CurrentComboState == FName("State_Dash"))
	{
		bIsInvincible = true;
		GetWorld()->GetTimerManager().SetTimer(
			DodgeTimer,
			this,
			&AWOMCharacterBow::Dodge,
			999.0f,
			false
		);

	}

	if (CurrentCompletedQuestNumber == 0 && CurrentQuestState == EQuestState::InProgress)
	{
		if (CurrentComboState == FName("State_Attack1"))
		{
			Comboflag[0] = true;
		}

		if (CurrentComboState == FName("State_Attack2"))
		{
			Comboflag[1] = true;
		}

		if (CurrentComboState == FName("State_Attack3_1"))
		{
			Comboflag[2] = true;
		}

		if (CurrentComboState == FName("State_Dash"))
		{
			Comboflag[3] = true;
		}
	}

	if (CurrentComboState == FName("State_Attack3_1") || CurrentComboState == FName("State_Attack3_2"))
	{
		PlayBowCameraShake(BowCommonShakeClass, true);
	}

	UAnimInstance* AnimInstance = GetMesh()->GetAnimInstance();
	if (AnimInstance)
	{
		// 해당 상태에 할당된 개별 몽타주 재생
		// 이미 다른 몽타주가 재생 중이더라도 자동으로 블렌딩되어 넘어감


		if (CurrentComboState == FName("State_Attack2") || CurrentComboState == FName("State_Attack3_1") ||
			CurrentComboState == FName("State_Attack3_2"))
		{
			GetCharacterMovement()->DisableMovement();
		}

		if (CurrentComboState == FName("State_Dash"))
		{
			AnimInstance->Montage_Play(CurrentNode->ComboMontage);
			FName TargetSection = CalculateInputDirectionSection();

			float CurrentStamina = Stat->GetCurrentStamina();
			Stat->SetStamina(CurrentStamina - 10.0f);
			AnimInstance->Montage_JumpToSection(TargetSection, CurrentNode->ComboMontage);
		}

		else
		{
			AnimInstance->Montage_Play(CurrentNode->ComboMontage, Stat->GetAttackSpeed());
		}
		// 몽타주 종료 델리게이트를 새로 재생된 몽타주에 맞춰 다시 등록
		FOnMontageEnded OnMontageEnded;
		OnMontageEnded.BindUObject(this, &AWOMCharacterBow::ComboActionEnd);
		AnimInstance->Montage_SetEndDelegate(OnMontageEnded, CurrentNode->ComboMontage);

		// 타이머 설정
		SetComboCheckTimer(CurrentNode->EffectiveFrameCount);
	}
}

void AWOMCharacterBow::ComboActionEnd(UAnimMontage* TargetMontage, bool bInterrupted)
{
	
	// 몽타주가 중간에 끊긴 거라면 (다음 콤보 진입으로 인해 덮어씌워짐)
	if (bInterrupted)
	{
		// 이미 ExecuteComboState에서 새로운 상태로 전이됨
		return;
	}

	if (CurrentComboState == FName("State_Attack3_1"))
	{
		CurrentComboState = FName("State_Attack3_2");
		ExecuteComboState();
		UpdateComboUI();
		return;
	}

	if (CurrentComboState == FName("State_Attack3_2"))
	{
		StopChargingShake();

		GetCharacterMovement()->bOrientRotationToMovement = true;
		GetCharacterMovement()->SetMovementMode(EMovementMode::MOVE_Walking);

		APlayerController* PC = Cast<APlayerController>(GetController());
		bool bIsRightClickDown = PC && PC->IsInputKeyDown(EKeys::RightMouseButton);

		if (bIsRightClickDown)
		{
			// 우클릭 유지 중이면 Aim 상태 유지
			CurrentComboState = FName("State_Aim");
			bIsAimming = true;

			TargetArmlength = 250.0f;
			TargetSpringArmLocation = FVector(10.0f, 150.0f, 100.0f);
		}
		else
		{
			// 우클릭을 뗐다면 Idle로 복귀
			CurrentComboState = FName("Idle");
			bIsAimming = false;

			RightAttackReleased();
		}


		if (SubWeapon)
		{
			SubWeapon->SetHiddenInGame(true);
		}
		bHasNextComboCommand = false;
		ComboTimerHandle.Invalidate();
		UpdateComboUI();
		return;
	}

	if (CurrentComboState == FName("State_Attack2"))
	{
		if (bIsAimming)
		{
			GetCharacterMovement()->bOrientRotationToMovement = false;
		}
		else
		{
			GetCharacterMovement()->bOrientRotationToMovement = true;	
		}
		
		GetCharacterMovement()->SetMovementMode(EMovementMode::MOVE_Walking);
	}

	if (CurrentComboState == FName("State_Dash"))
	{
		UE_LOG(LogTemp, Warning, TEXT("Dash State End"));
		bIsInvincible = false;
	}

	if (bIsAimming)
	{
		CurrentComboState = FName("State_Aim");
		bHasNextComboCommand = false;
		ComboTimerHandle.Invalidate();
	}

	else
	{
		// 방해받지 않고 모션이 끝까지 완료되었다면 (콤보가 완전히 종료됨)	
		CurrentComboState = FName("Idle");
		bHasNextComboCommand = false;
		ComboTimerHandle.Invalidate();
	}
	UpdateComboUI();
}

void AWOMCharacterBow::SetComboCheckTimer(float EffectiveFrame)
{
	ComboTimerHandle.Invalidate();

	//ensureAlways(EffectiveFrame > 0);

	// 타이머가 필요없는 상황이면 함수 종료 
	// 마지막 콤보 / 가드 중 + 해제
	if (EffectiveFrame <= 0.0f)
	{
		return;
	}

	// ToDone : 애니메이션 재생 속도
	const float AttackSpeedRate = 1.0f;
	float ComboEffectTime = (EffectiveFrame / ComboActionData->FrameRate) / AttackSpeedRate;

	// 타이머 설정
	GetWorld()->GetTimerManager().SetTimer(
		ComboTimerHandle,
		this,
		&AWOMCharacterBow::ComboCheck,
		ComboEffectTime,
		false
	);
}

void AWOMCharacterBow::ComboCheck()
{
	ComboTimerHandle.Invalidate();

	if (bHasNextComboCommand)
	{
		// 현재 상태에서 저장된 입력(CurrentBufferedInput)으로 갈 수 있는 다음 상태 탐색
		const FComboNodeDataBow* CurrentNode = ComboActionData->ComboGraph.Find(CurrentComboState);

		if (CurrentNode)
		{
			for (const FComboTransitionBow& Transition : CurrentNode->NextTransitions)
			{
				if (Transition.InputType == CurrentBufferedInput)
				{
					CurrentComboState = Transition.NextStateID;
					ExecuteComboState(); // 다음 콤보 실행
					UpdateComboUI();
					bHasNextComboCommand = false;
					return;
				}
			}
		}
	}

	// 다음 입력이 없거나 트랜지션을 못 찾았다면 콤보 지속 플래그 리셋
	bHasNextComboCommand = false;
}

void AWOMCharacterBow::ForceComboTransition(EAttackInputType InputType)
{
	// 현재 상태에서 해당 입력으로 갈 수 있는 트랜지션을 즉시 찾아 실행
	const FComboNodeDataBow* CurrentNode = ComboActionData->ComboGraph.Find(CurrentComboState);
	if (CurrentNode)
	{
		for (const FComboTransitionBow& Transition : CurrentNode->NextTransitions)
		{
			if (Transition.InputType == InputType)
			{
				CurrentComboState = Transition.NextStateID;
				ExecuteComboState(); // 새로운 몽타주(가드 종료)로 덮어씌우며 실행
				UpdateComboUI();
				return;
			}
		}
	}
}

void AWOMCharacterBow::RightAttackPressed()
{
	//aim중인지 확인하는 부울형
	bIsAimming = true;
	UAnimInstance* AnimInstance = GetMesh()->GetAnimInstance();

	UWOMPlayerAnimationInstance* WOMAnimInstance = Cast<UWOMPlayerAnimationInstance>(AnimInstance);
	if (WOMAnimInstance)
	{
		WOMAnimInstance->SetBIsAimming(true);
	}

	GetCharacterMovement()->bOrientRotationToMovement = false;
	bUseControllerRotationYaw = true;

	if (HUDWidget)
	{
		HUDWidget->UpdateAim(bIsAimming);
	}

	TargetSpringArmLocation = FVector(10.0f, 150.0f, 100.0f);
	TargetArmlength = 250.0f;


	ProcessComboCommand(EAttackInputType::RightPressed);
	UpdateComboUI();
}

void AWOMCharacterBow::RightAttackReleased()
{
	if (CurrentComboState == FName("State_Attack3_2") || CurrentComboState == FName("State_Attack3_1"))
	{
		return;
	}
	bIsAimming = false;
	GetCharacterMovement()->MaxWalkSpeed = 500.0f;
	UAnimInstance* AnimInstance = GetMesh()->GetAnimInstance();

	UWOMPlayerAnimationInstance* WOMAnimInstance = Cast<UWOMPlayerAnimationInstance>(AnimInstance);
	if (WOMAnimInstance)
	{
		WOMAnimInstance->SetBIsAimming(false);
	}

	GetCharacterMovement()->bOrientRotationToMovement = true;
	bUseControllerRotationYaw = false;

	if (HUDWidget)
	{
		HUDWidget->UpdateAim(bIsAimming);
	}

	TargetSpringArmLocation = OriginSpringArmLocation;
	TargetArmlength = OriginArmlength;

	ProcessComboCommand(EAttackInputType::RightReleased);
	UpdateComboUI();
}

void AWOMCharacterBow::LeftAttackPressed()
{
	ProcessComboCommand(EAttackInputType::LeftPressed);
}

void AWOMCharacterBow::LeftAttackReleased()
{
	StopChargingShake();
	bIsCasting = false;

	if (CurrentComboState == FName("State_Casting"))
	{
		float CurrentTime = GetWorld()->GetTimeSeconds();
		float ChargeDuration = CurrentTime - CastingStartTime;

		const float StartOffset = 0.5f;
		const float FullChargeDuration = 2.0f;

		// MaxChargeTime을 넘기지 않도록 Clamping (0.0 ~ 1.0 비율 계산)
		float ChargeRatio = FMath::Clamp((ChargeDuration - StartOffset) / MaxChargeTime, 0.0f, 1.0f);

		CurrentArrowMultiplier = FMath::Lerp(1.0f, 2.0f, ChargeRatio);

		UE_LOG(LogTemp, Log, TEXT("Arrow Charged for %f sec. Multiplier: %f"), ChargeDuration, CurrentArrowMultiplier);
	}
	else
	{
		CurrentArrowMultiplier = 1.0f;
	}

	UAnimInstance* AnimInstance = GetMesh()->GetAnimInstance();
	UWOMPlayerAnimationInstance* WOMAnimInstance = Cast<UWOMPlayerAnimationInstance>(AnimInstance);
	if (WOMAnimInstance)
	{
		WOMAnimInstance->SetBIsCasting(false);
	}

	if (SubWeapon)
	{
		SubWeapon->SetHiddenInGame(true);
	}

	ProcessComboCommand(EAttackInputType::LeftReleased);
}

void AWOMCharacterBow::CtrlPressed()
{
	// 현재 왼쪽 마우스 버튼(LMB)이 눌려 있는지 확인
	APlayerController* PC = Cast<APlayerController>(GetController());
	if (PC)
	{
		// LMB가 눌려 있다면 Ctrl 단독 액션은 실행하지 않고 종료
		if (PC->IsInputKeyDown(EKeys::LeftMouseButton))
		{
			return;
		}
	}

	ProcessComboCommand(EAttackInputType::CtrlPressed);
}

void AWOMCharacterBow::CtrlLeftClickPressed()
{
	ProcessComboCommand(EAttackInputType::CtrlLeftPressed);
}

void AWOMCharacterBow::SpaceBarPressed()
{
	ProcessComboCommand(EAttackInputType::SpaceBarPressed);
}

void AWOMCharacterBow::UpdateAimRotation()
{
	FRotator ControlRotation = GetControlRotation();
	FRotator ActorRotation = GetActorRotation();

	// 컨트롤러와 캐릭터 사이의 각도 차이 계산
	FRotator Delta = (ControlRotation - ActorRotation).GetNormalized();

	// Pitch 값을 저장 (위/아래 보기)
	AimPitch = Delta;
}

void AWOMCharacterBow::FireArrow()
{
	if (SubWeaponMesh.IsValid())
	{
		APlayerController* PlayerController = Cast<APlayerController>(GetController());

		if (PlayerController)
		{
			if (CurrentComboState == FName("State_Attack3_1") || CurrentComboState == FName("State_Attack3_2"))
			{
				CurrentArrowMultiplier = 4.0f;
			}

			FVector CameraLocation;
			FRotator CameraRotation;
			PlayerController->GetPlayerViewPoint(CameraLocation, CameraRotation);

			// 라인 트레이스 설정
			FVector TraceEnd = CameraLocation + CameraRotation.Vector() * 100000.0f;
			FVector TraceStart = CameraLocation;

			FHitResult HitResult;
			FCollisionQueryParams Params;
			//나빼고
			Params.AddIgnoredActor(this);

			//레이 캐스트 
			bool bHit = GetWorld()->LineTraceSingleByChannel(
				HitResult, TraceStart, TraceEnd, ECC_Visibility, Params);

			//목표지점 결정
			FVector TargetLocation = bHit ? HitResult.ImpactPoint : TraceEnd;

			//화살 스폰 위치
			FVector SpawnLocation = MainWeapon->GetSocketLocation(FName(BOW_MAINWEAPON_SOCKET));

			//스폰 위치에서 목표 지점을 바라보는 회전값 계산
			FRotator LaunchRotation = (TargetLocation - SpawnLocation).Rotation();

			//화살 스폰
			FActorSpawnParameters SpawnParams;
			SpawnParams.Owner = this;
			SpawnParams.Instigator = GetInstigator();

			AArrow* SpawnedArrow = GetWorld()->SpawnActor<AArrow>(ArrowClass, SpawnLocation, LaunchRotation,
			                                                      SpawnParams);

			if (SpawnedArrow)
			{
				SpawnedArrow->SetDamageMultiplier(CurrentArrowMultiplier);

				if (CurrentComboState == FName("State_Attack3_1") || CurrentComboState == FName("State_Attack3_2"))
				{
					SpawnedArrow->SetEnhancedArrow(2.0f, 1.8f, FLinearColor::Red);
					SpawnedArrow->SetMaxRange(3000.0f);
				}
			}

			if (CurrentComboState == FName("State_Attack2"))
			{
				AArrow* Arrow2 = GetWorld()->SpawnActor<AArrow>(
					ArrowClass, SpawnLocation, LaunchRotation + FRotator(0, 5, 0), SpawnParams);
				AArrow* Arrow3 = GetWorld()->SpawnActor<AArrow>(
					ArrowClass, SpawnLocation, LaunchRotation + FRotator(0, -5, 0), SpawnParams);
				if (Arrow2) Arrow2->SetDamageMultiplier(CurrentArrowMultiplier);
				if (Arrow3) Arrow3->SetDamageMultiplier(CurrentArrowMultiplier);
			}
			CurrentArrowMultiplier = 1.0f;
		}
	}
}

void AWOMCharacterBow::BowMove(const FInputActionValue& Value)
{
	CurrentBowMoveInput = Value.Get<FVector2D>();
}

void AWOMCharacterBow::Dodge()
{
}

FName AWOMCharacterBow::CalculateInputDirectionSection()
{
	// 💡 입력이 아예 없거나 거의 0에 가깝다면 무조건 정면(F) 대시/구르기 처리
	if (CurrentBowMoveInput.IsNearlyZero())
	{
		return FName("F");
	}

	// 1. 카메라(컨트롤러)가 바라보는 방향 기준으로 월드 입력 벡터 조립 (Move 함수 논리 적용)
	FRotator Rotation = GetControlRotation();
	FRotator YawRotation(0.0f, Rotation.Yaw, 0.0f);

	FVector ForwardVector = FRotationMatrix(YawRotation).GetUnitAxis(EAxis::X);
	FVector RightVector = FRotationMatrix(YawRotation).GetUnitAxis(EAxis::Y);

	// 플레이어가 가고자 하는 월드 기준 방향 공간 생성
	FVector DesiredWorldDirection = (ForwardVector * CurrentBowMoveInput.Y) + (RightVector * CurrentBowMoveInput.X);
	DesiredWorldDirection.Normalize();

	// 2. 부모의 피격 함수(GetHitSectionName)에서 썼던 명품 로컬 벡터 변환 공식 활용
	// 캐릭터가 어디를 보고 있든 내 중심 기준으로 상대적 입력 공간을 추출합니다.
	FVector LocalInputDirection = GetActorTransform().InverseTransformVectorNoScale(DesiredWorldDirection);

	// 3. Atan2를 통해 X, Y 벡터 성분을 각도(-180도 ~ 180도)로 환산
	float InputAngle = FMath::RadiansToDegrees(FMath::Atan2(LocalInputDirection.Y, LocalInputDirection.X));

	// 4. 각도에 따라 정확하게 4방향 쪼개기
	// Front: -45도 ~ 45도
	if (InputAngle >= -45.0f && InputAngle <= 45.0f)
	{
		return FName("F");
	}
	// Right: 45도 ~ 135도
	else if (InputAngle > 45.0f && InputAngle <= 135.0f)
	{
		return FName("R");
	}
	// Left: -135도 ~ -45도
	else if (InputAngle >= -135.0f && InputAngle < -45.0f)
	{
		return FName("L");
	}

	// Backward: 나머지 뒤쪽 공간
	return FName("B");
}

void AWOMCharacterBow::PlayBowCameraShake(TSubclassOf<UCameraShakeBase> ShakeClass, bool bIsLooping)
{
	if (!ShakeClass || ActiveBowShake) return;

	APlayerController* PC = Cast<APlayerController>(GetController());
	if (PC && PC->PlayerCameraManager)
	{
		UCameraShakeBase* SpawnedShake = PC->PlayerCameraManager->StartCameraShake(ShakeClass);

		if (bIsLooping)
		{
			ActiveBowShake = SpawnedShake;
		}
	}
}

void AWOMCharacterBow::StopChargingShake()
{
	if (ActiveBowShake)
	{
		APlayerController* PC = Cast<APlayerController>(GetController());
		if (PC && PC->PlayerCameraManager)
		{
			PC->PlayerCameraManager->StopCameraShake(ActiveBowShake, true);
		}
		ActiveBowShake = nullptr;
	}
}

void AWOMCharacterBow::PlayHitAnimation(const AActor* DamageCauser)
{
	Super::PlayHitAnimation(DamageCauser);

	StopChargingShake();

	if (CurrentComboState == FName("State_Attack2") || CurrentComboState == FName("State_Attack1"))
	{
		CurrentComboState = FName("State_Aim");
	}

	if (CurrentComboState == FName("State_Attack3_1") || CurrentComboState == FName("State_Attack3_2"))
	{
		GetCharacterMovement()->bOrientRotationToMovement = true;
		GetCharacterMovement()->SetMovementMode(EMovementMode::MOVE_Walking);

		APlayerController* PC = Cast<APlayerController>(GetController());
		bool bIsRightClickDown = PC && PC->IsInputKeyDown(EKeys::RightMouseButton);

		if (bIsRightClickDown)
		{
			// 우클릭 유지 중이면 Aim 상태 유지
			CurrentComboState = FName("State_Aim");
			bIsAimming = true;
			// HUD나 카메라 설정이 풀렸을 수 있으므로 다시 한번 호출해주면 안전합니다.
		}
		else
		{
			// 우클릭을 뗐다면 Idle로 복귀
			CurrentComboState = FName("Idle");
			bIsAimming = false;

			// 조준 해제 시 필요한 물리/애니메이션 변수 정리
			RightAttackReleased(); // 이미 위에서 막아둔 로직이 있으니 수동 정리 필요
		}
	}
	bHasNextComboCommand = false;
	ComboTimerHandle.Invalidate();

	UpdateComboUI();
}
