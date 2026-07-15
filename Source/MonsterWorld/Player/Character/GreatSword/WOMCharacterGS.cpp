// Fill out your copyright notice in the Description page of Project Settings.


#include "WOMCharacterGS.h"

#include "EnhancedInputComponent.h"
#include "EnhancedInputSubsystems.h"
#include "GameFramework/CharacterMovementComponent.h"
#include "GameFramework/RootMotionSource.h"
#include "Player/GameData/WOMCharacterUtil.h"
#include "WOM_GS_ComboActionData.h"
#include "GameData/WOMGameSingleton.h"
#include "Player/Character/WOMPlayerController.h"
#include "Player/GameData/WOMCharacterStat.h"


AWOMCharacterGS::AWOMCharacterGS()
{
	Comboflag.Init(false,6);
	
	//좌클릭 바인드
	static ConstructorHelpers::FObjectFinder<UInputAction> LeftAttackActionRef(
	TEXT("/Game/Player/Input/Actions/GreatSword/IA_LeftClickGS.IA_LeftClickGS")
	);

	if (LeftAttackActionRef.Succeeded())
	{
		LeftAttackAction = LeftAttackActionRef.Object;
	}
	
	//우클릭 바인드
	static ConstructorHelpers::FObjectFinder<UInputAction> RightAttackActionRef(
	TEXT("/Game/Player/Input/Actions/GreatSword/IA_RightClickGS.IA_RightClickGS")
	);

	if (RightAttackActionRef.Succeeded())
	{
		RightAttackAction = RightAttackActionRef.Object;
	}
	
	CharacterType = EWOMCharacterType::GreatSword;
	
	//콤보 액션 데이터 에셋
	static ConstructorHelpers::FObjectFinder<UWOM_GS_ComboActionData> ComboActionDataRef(
		TEXT("/Game/Player/GameData/GreatSword/WOMGreatSwordCombo.WOMGreatSwordCombo")
	);
	if (ComboActionDataRef.Succeeded())
	{
		ComboActionData = ComboActionDataRef.Object;
	}

	// 무기 매시 세팅
	FSoftObjectPath WeaponMeshPath(
		TEXT("/Game/Player/Dark_Knight/Weapon/GreatSword/SM_GreatSword.SM_GreatSword"));

	// 2. TSoftObjectPtr에 할당
	MainWeaponMesh = WeaponMeshPath;
	
	// 계층 설정
	MainWeapon->SetupAttachment(GetMesh(), GS_MAINWEAPON_SOCKET);
}

void AWOMCharacterGS::PlayAttackCameraShake()
{
	Super::PlayAttackCameraShake();
	
	AWOMPlayerController* PlayerController = Cast<AWOMPlayerController>(GetController());
	if (!PlayerController)
	{
		UE_LOG(LogTemp, Warning, TEXT("PlayerController is NULL"));
		return;
	}
	
	TSubclassOf<UCameraShakeBase> AttackCameraShake = 
		UWOMGameSingleton::Get().GetOrLoadClass<UCameraShakeBase>(CS_AttackPath);
	
	if (AttackCameraShake && CurrentComboState != FName("State_Attack1"))
	{
		PlayerController->ClientStartCameraShake(AttackCameraShake, 1.0f);
	}	
}

void AWOMCharacterGS::UpdateComboUI()
{
	Super::UpdateComboUI();
	
	UWOMGameSingleton::Get().ClearComboUIOnHUD();
	
	FString CUrrentStateStr = CurrentComboState.ToString();
	
	const FComboNodeDataGS* CurrentNode = ComboActionData->ComboGraph.Find(CurrentComboState);
	if (CurrentNode)
	{
		for (const FComboTransitionGS& Transition : CurrentNode->NextTransitions)
		{
			FString UIName= WOMComboUIHelper::GetStateUIName(Transition.NextStateID.ToString(),CharacterType);
			TSoftObjectPtr<UTexture2D> UIIcon = WOMComboUIHelper::GetInputIcon(Transition.InputType);
			
			UWOMGameSingleton::Get().AddComboUIOnHUD(UIIcon,UIName);
		}
	}
	
}

void AWOMCharacterGS::BeginPlay()
{
	Super::BeginPlay();
	
	// 무기 애셋이 로드 됐는지 확인
	if (MainWeaponMesh.IsPending())
	{
		// 로드 안됐다면 동기 방식으로 메시 애셋 로드
		MainWeaponMesh.LoadSynchronous();
	}
	
	MainWeapon->SetStaticMesh(MainWeaponMesh.Get());	
	MainWeapon->SetCollisionEnabled(ECollisionEnabled::NoCollision);
}

void AWOMCharacterGS::SetupPlayerInputComponent(UInputComponent* PlayerInputComponent)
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
	
	UEnhancedInputComponent* EnhancedInputComponent
	= Cast<UEnhancedInputComponent>(PlayerInputComponent);
	
	if (EnhancedInputComponent)
	{
		EnhancedInputComponent->BindAction(
		LeftAttackAction,
		ETriggerEvent::Started,
		this,
		&AWOMCharacterGS::LeftAttackPressed
		);
		
		EnhancedInputComponent->BindAction(
		LeftAttackAction,
		ETriggerEvent::Completed,
		this,
		&AWOMCharacterGS::LeftAttackReleased
		);
		
		EnhancedInputComponent->BindAction(
		RightAttackAction,
		ETriggerEvent::Started,
		this,
		&AWOMCharacterGS::RightAttackPressed
		);
	}
}

void AWOMCharacterGS::ProcessComboCommand(EAttackInputType InputType)
{
	
	if (!ComboActionData)
	{
		UE_LOG(LogTemp, Warning, TEXT("ProcessComboCommand failed: ComboActionData is null."));
		return;
	}
	
	if (CurrentComboState == FName("Idle")||CurrentComboState == FName("State_Casting1")||CurrentComboState == FName("State_Casting2")||CurrentComboState == FName("State_Casting3"))
	{
		const FComboNodeDataGS* CurrentNode = ComboActionData->ComboGraph.Find(CurrentComboState);
		if (!CurrentNode)
		{
			UE_LOG(LogTemp, Warning, TEXT("ProcessComboCommand failed: Current node not found. State = %s"),
				*CurrentComboState.ToString());
			return;
		}

		for (const FComboTransitionGS& Transition : CurrentNode->NextTransitions)
		{
		

			if (Transition.InputType == InputType)
			{
				CurrentComboState = Transition.NextStateID;
				
				if (CurrentComboState.ToString().Contains("Casting"))
				{
					CastingStartTime = GetWorld()->GetTimeSeconds();
					
					CurrentDamageMultiplier = 1.0f;
				}
				
				ExecuteComboState();
				UpdateComboUI();
				return;
			}
		}
	}
	
	else
	{
		CurrentBufferedInput = InputType;
		bHasNextComboCommand = true;
	}
	
	
}

void AWOMCharacterGS::ExecuteComboState()
{
	
	GetWorld()->GetTimerManager().ClearTimer(ComboTimerHandle);
	ComboTimerHandle.Invalidate();
	
	if (!ComboActionData)
	{
		UE_LOG(LogTemp, Warning, TEXT("ExecuteComboState failed: ComboActionData is null."));
		return;
	}
	
	const FComboNodeDataGS* CurrentNode = ComboActionData->ComboGraph.Find(CurrentComboState);
	if (!CurrentNode)
	{
		return;
	}

	if (!CurrentNode->ComboMontage)
	{
		UE_LOG(LogTemp, Warning, TEXT("ExecuteComboState failed: ComboMontage is null. State = %s"),
			*CurrentComboState.ToString());
		return;
	}
	
	if (CurrentComboState.ToString().Contains("Attack")&&!CurrentComboState.ToString().Contains("R"))
	{
		if (CastingStartTime > 0.0f)
		{
			float CurrentTime = GetWorld()->GetTimeSeconds();
			float Elapsed = CurrentTime - CastingStartTime;
        
			// 0.5초부터 차징 인정, 최대 2.0초까지
			const float StartOffset = 0.5f;
			if (Elapsed >= StartOffset)
			{
				float ChargeRatio = FMath::Clamp((Elapsed - StartOffset) / MaxChargeTime, 0.0f, 1.0f);
				// 최소 1배 ~ 최대 3배 (수치는 조절 가능)
				CurrentDamageMultiplier = FMath::Lerp(1.0f, 3.0f, ChargeRatio);
			}
			else
			{
				CurrentDamageMultiplier = 1.0f;
			}
        
			UE_LOG(LogTemp, Log, TEXT("GS Charge Multiplier: %f"), CurrentDamageMultiplier);
		
			CastingStartTime = 0.0f;
		}
	}
	
	if (CurrentComboState != FName("State_Tackle1") && CurrentComboState != FName("State_Tackle2"))
	{
		if (bIsTackle)
		{
			Stat->SubDefense(1.2);
			bIsTackle = false;
		}
	}

	if (CurrentComboState == FName("State_Tackle1")||CurrentComboState == FName("State_Tackle2"))
	{
		bIsTackle = true;
		
		Stat->AddDefense(1.2);
		ApplyAttackDash(0.3f, 200.0f);
		CastingStartTime = 0.0f;
		
		CurrentDamageMultiplier = 1.0f;
	}
	UAnimInstance* AnimInstance = GetMesh() ? GetMesh()->GetAnimInstance() : nullptr;
	if (!AnimInstance)
	{
		UE_LOG(LogTemp, Warning, TEXT("ExecuteComboState failed: AnimInstance is null."));
		return;
	}

	const float AttackSpeed = Stat->GetAttackSpeed();
	float PlayResult = 0.0f;
	if (CurrentComboState == FName("State_Attack1")||
		CurrentComboState == FName("State_Tackle1")||
		CurrentComboState == FName("State_Tackle2"))
	{
		PlayResult = AnimInstance->Montage_Play(CurrentNode->ComboMontage);
	}
	else
	{
		PlayResult = AnimInstance->Montage_Play(CurrentNode->ComboMontage, AttackSpeed);
	}
		
	if (PlayResult > 0.f)
	{
		// 몽타주 종료 델리게이트 설정
		FOnMontageEnded EndDelegate;
		EndDelegate.BindUObject(this, &AWOMCharacterGS::ComboActionEnd);
		AnimInstance->Montage_SetEndDelegate(EndDelegate, CurrentNode->ComboMontage);
	}
	
	if (CurrentCompletedQuestNumber==0&&CurrentQuestState==EQuestState::InProgress)
	{
		if (CurrentComboState==FName("State_Attack1"))
		{
			Comboflag[0]=true;
		}
		if (CurrentComboState==FName("State_Attack2"))
		{
			Comboflag[1]=true;
		}
		if (CurrentComboState==FName("State_Attack3"))
		{
			Comboflag[2]=true;
		}
		if (CurrentComboState==FName("State_Tackle1")||CurrentComboState==FName("State_Tackle2"))
		{
			Comboflag[3]=true;
		}
		if (CurrentComboState==FName("State_RAttack1"))
		{
			Comboflag[4]=true;
		}
		if (CurrentComboState==FName("State_RAttack2"))
		{
			Comboflag[5]=true;
		}
	}
	
	
	SetComboCheckTimer(CurrentNode->EffectiveFrameCount);
	
}

void AWOMCharacterGS::ComboActionEnd(UAnimMontage* TargetMontage, bool bInterrupted)
{
	
	if (bIsTackle)
	{
		
		Stat->SubDefense(1.2);
		bIsTackle = false;
	}
	
	// 몽타주가 중간에 끊긴 거라면 (다음 콤보 진입으로 인해 덮어씌워짐)
	if (bInterrupted)
	{
		// 이미 ExecuteComboState에서 새로운 상태로 전이됨
		return; 
	}
	

	if (CurrentComboState != FName("Attack3_1"))
	{
		CurrentDamageMultiplier = 1.0f;
		CastingStartTime = 0.0f;		
	}

	
	
	// 방해받지 않고 모션이 끝까지 완료되었다면 (콤보가 완전히 종료됨)	
	CurrentComboState = FName("Idle");
	bHasNextComboCommand = false;
	
	CurrentBufferedInput = EAttackInputType::None;
	
	ComboTimerHandle.Invalidate();
	
	UpdateComboUI();
}

void AWOMCharacterGS::SetComboCheckTimer(float EffectiveFrame)
{
	ComboTimerHandle.Invalidate();

	ensureAlways(EffectiveFrame > 0);

	// 애니메이션 재생 속도
	const float AttackSpeed = Stat->GetAttackSpeed();
	float ComboEffectTime = (EffectiveFrame / ComboActionData->FrameRate) / AttackSpeed;

	// 타이머 설정
	GetWorld()->GetTimerManager().SetTimer(
		ComboTimerHandle,
		this,
		&AWOMCharacterGS::ComboCheck,
		ComboEffectTime,
		false
	);
}

void AWOMCharacterGS::ComboCheck()
{
	
	ComboTimerHandle.Invalidate();

	//마우스를 꾹 누르는 경우                      
	if (bIsLeftAttackHeld && !bHasNextComboCommand)
	{
		
		CurrentBufferedInput = EAttackInputType::LeftReleased;
		bHasNextComboCommand = true; // 아래 로직을 태우기 위해 true로 설정
	}
	
	
	//예약된 입력 있는경우
	if (bHasNextComboCommand)
	{
		// 현재 상태에서 저장된 입력(CurrentBufferedInput)으로 갈 수 있는 다음 상태 탐색
		const FComboNodeDataGS* CurrentNode = ComboActionData->ComboGraph.Find(CurrentComboState);
		
		if (CurrentNode)
		{
			
			for (const FComboTransitionGS& Transition : CurrentNode->NextTransitions)
			{
				if (Transition.InputType == CurrentBufferedInput)
				{
					
					CurrentComboState = Transition.NextStateID;
					
					if (CurrentComboState.ToString().Contains("Casting"))
					{
						CastingStartTime = GetWorld()->GetTimeSeconds();
						CurrentDamageMultiplier = 1.0f;
						//UE_LOG(LogTemp, Log, TEXT("Casting Started via Buffer. Time Recorded: %f"), CastingStartTime);
					}
					
					ExecuteComboState(); // 다음 콤보 실행
					bHasNextComboCommand = false;
					UpdateComboUI();
					return;
				}
			}
		}
	}

    
	// 다음 입력이 없거나 트랜지션을 못 찾았다면 콤보 지속 플래그 리셋
	bHasNextComboCommand = false;
	UpdateComboUI();
}

void AWOMCharacterGS::Tick(float DeltaSeconds)
{
	Super::Tick(DeltaSeconds);
	
	if (!Comboflag.Contains(false)&&CurrentCompletedQuestNumber==0)
	{
		FWOMQuestData CachedQuestData;
		bool isSuccess = UWOMGameSingleton::Get().GetQuestData(CurrentCompletedQuestNumber, CachedQuestData);

		if (CurrentQuestState != EQuestState::InProgress)
		{
			return;
		}
		
		AWOMPlayerController* PC = Cast<AWOMPlayerController>(GetController());
		if (PC)
		{
			PC->UpdateQuestProcess();
		}

		if (CurrentKillCount >= CachedQuestData.TargetNumber)
		{
			CurrentQuestState = EQuestState::ObjectiveMet;

			UWOMGameSingleton::Get().AddLogOnHUD(TEXT("Quest Clear!"));

			if (PC)
			{
				PC->UpdateQuestSuccess();
			}
		}
	}
}


void AWOMCharacterGS::LeftAttackPressed()
{
	bIsLeftAttackHeld = true;
	ProcessComboCommand(EAttackInputType::LeftPressed);
}

void AWOMCharacterGS::LeftAttackReleased()
{
	bIsLeftAttackHeld = false;
	ProcessComboCommand(EAttackInputType::LeftReleased);
}

void AWOMCharacterGS::RightAttackPressed()
{
	ProcessComboCommand(EAttackInputType::RightPressed);
}

void AWOMCharacterGS::ApplyAttackDash(float Duration, float Distance)
{
	if (Duration <= 0.0f) return;

	// 1. Root Motion Source 생성
	TSharedPtr<FRootMotionSource_ConstantForce> ConstantForce = MakeShared<FRootMotionSource_ConstantForce>();
	ConstantForce->InstanceName = FName("TackleDash");
	ConstantForce->AccumulateMode = ERootMotionAccumulateMode::Override;
	ConstantForce->Priority = 5;
    
	// 2. 방향과 속도 설정
	ConstantForce->Force = GetActorForwardVector() * (Distance / Duration);
	ConstantForce->Duration = Duration;
    
	// 3. 종료 시 속도 설정 (오류 해결 핵심)
	// 변수에 직접 접근하는 대신 아래처럼 Enum 값을 할당합니다.
	ConstantForce->FinishVelocityParams.Mode = ERootMotionFinishVelocityMode::SetVelocity;
	ConstantForce->FinishVelocityParams.SetVelocity = FVector::ZeroVector;

	if (GetCharacterMovement())
	{
		GetCharacterMovement()->ApplyRootMotionSource(ConstantForce);
	}
}

void AWOMCharacterGS::PlayHitAnimation(const AActor* DamageCauser)
{
	if (bIsTackle)
	{
		return;
	}
	Super::PlayHitAnimation(DamageCauser);
	
	// 피격 카메라 쉐이크 적용
	AWOMPlayerController* PlayerController = Cast<AWOMPlayerController>(GetController());
	if (PlayerController)
	{
		TSubclassOf<UCameraShakeBase> HitCameraShake = UWOMGameSingleton::Get().GetOrLoadClass<UCameraShakeBase>(CS_HitPath);
		if (HitCameraShake)
		{
			PlayerController->ClientStartCameraShake(HitCameraShake, 1.0f);
		}
	}
	
	CurrentComboState = FName("Idle");
	bHasNextComboCommand = false;
	ComboTimerHandle.Invalidate();
	
	UpdateComboUI();
}
