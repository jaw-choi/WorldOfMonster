// Fill out your copyright notice in the Description page of Project Settings.


#include "Player/Character/SwordShield/WOMCharacterSS.h"

#include "EnhancedInputComponent.h"
#include "EnhancedInputSubsystems.h"
#include "Player/GameData/WOMCharacterUtil.h"
#include "WOM_SS_ComboActionData.h"
#include "GameData/WOMGameSingleton.h"
#include "GameFramework/CharacterMovementComponent.h"
#include "GameFramework/SpringArmComponent.h"
#include "Player/Character/WOMPlayerController.h"

AWOMCharacterSS::AWOMCharacterSS()
{
	Comboflag.Init(false,4);
	
	// 좌클릭 입력 액션 바인드
	static ConstructorHelpers::FObjectFinder<UInputAction> LeftAttackActionRef(
		TEXT("/Game/Player/Input/Actions/SwordShield/IA_LeftClickSS.IA_LeftClickSS")
	);

	if (LeftAttackActionRef.Succeeded())
	{
		LeftAttackAction = LeftAttackActionRef.Object;
	}

	// 우클릭 입력 액션 바인드
	static ConstructorHelpers::FObjectFinder<UInputAction> RightAttackActionRef(
		TEXT("/Game/Player/Input/Actions/SwordShield/IA_RightClickSS.IA_RightClickSS")
	);

	if (RightAttackActionRef.Succeeded())
	{
		RightAttackAction = RightAttackActionRef.Object;
	}

	// 가드 입력 액션 바인드
	static ConstructorHelpers::FObjectFinder<UInputAction> GuardActionRef(
		TEXT("/Game/Player/Input/Actions/SwordShield/IA_GuardSS.IA_GuardSS")
	);

	if (GuardActionRef.Succeeded())
	{
		GuardAction = GuardActionRef.Object;
	}

	// 콤보 액션 데이터 에셋
	static ConstructorHelpers::FObjectFinder<UWOM_SS_ComboActionData> ComboActionDataRef(
		TEXT("/Game/Player/GameData/SwordShield/WOMSwordShieldCombo.WOMSwordShieldCombo")
	);
	
	if (ComboActionDataRef.Succeeded())
	{
		ComboActionData = ComboActionDataRef.Object;
	}

	CharacterType = EWOMCharacterType::SwordShield;

	// 주무기 매시 세팅
	FSoftObjectPath MainWeaponMeshPath(
		TEXT("/Game/Player/Dark_Knight/Weapon/SwordShield/SM_DKF_Sword.SM_DKF_Sword"));

	// 2. TSoftObjectPtr에 할당
	MainWeaponMesh = MainWeaponMeshPath;

	// 계층 설정
	MainWeapon->SetupAttachment(GetMesh(), SS_MAINWEAPON_SOCKET);

	// 무기 매시 세팅
	FSoftObjectPath SubWeaponMeshPath(
		TEXT("/Game/Player/Dark_Knight/Weapon/SwordShield/SM_Shield.SM_Shield"));

	// 2. TSoftObjectPtr에 할당
	SubWeaponMesh = SubWeaponMeshPath;
	
}

void AWOMCharacterSS::PlayAttackCameraShake()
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
	
	if (AttackCameraShake)
	{
		PlayerController->ClientStartCameraShake(AttackCameraShake, 2.0f);
	}	
}

void AWOMCharacterSS::UpdateComboUI()
{
	Super::UpdateComboUI();
	
	UWOMGameSingleton::Get().ClearComboUIOnHUD();
	
	FString CUrrentStateStr = CurrentComboState.ToString();
	
	const FComboNodeData* CurrentNode = ComboActionData->ComboGraph.Find(CurrentComboState);
	if (CurrentNode)
	{
		for (const FComboTransition& Transition : CurrentNode->NextTransitions)
		{
			FString UIName= WOMComboUIHelper::GetStateUIName(Transition.NextStateID.ToString(),CharacterType);
			TSoftObjectPtr<UTexture2D> UIIcon = WOMComboUIHelper::GetInputIcon(Transition.InputType);
			
			UWOMGameSingleton::Get().AddComboUIOnHUD(UIIcon,UIName);
		}
	}
}

void AWOMCharacterSS::BeginPlay()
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

	// 보조무기 애셋이 로드 됐는지 확인
	if (SubWeaponMesh.IsPending())
	{
		// 로드 안됐다면 동기 방식으로 메시 애셋 로드
		SubWeaponMesh.LoadSynchronous();
	}

	SubWeapon->SetStaticMesh(SubWeaponMesh.Get());
	SubWeapon->SetCollisionEnabled(ECollisionEnabled::NoCollision);
}

void AWOMCharacterSS::Tick(float DeltaTime)
{
	Super::Tick(DeltaTime);
	
	// 카메라 위치 부드럽게 이동
	FVector CurrentLoc = SpringArm->GetRelativeLocation();
	if (!SpringArm->GetRelativeLocation().Equals(TargetSpringArmLocation, 0.1f))
	{
		//FVector NewLoc = FMath::VInterpTo(SpringArm->GetRelativeLocation(), TargetSpringArmLocation, DeltaSeconds, CameraInterpSpeed);
		//SpringArm->SetRelativeLocation(NewLoc);
		FVector NewLoc = FMath::VInterpTo(CurrentLoc, TargetSpringArmLocation, DeltaTime, CameraInterpSpeed);
		SpringArm->SetRelativeLocation(NewLoc);
	}

	// 카메라 길이 부드럽게 조절
	float CurrentLength = SpringArm->TargetArmLength;
	if (!FMath::IsNearlyEqual(SpringArm->TargetArmLength, TargetArmlength, 0.1f))
	{
		//float NewLength = FMath::FInterpTo(SpringArm->TargetArmLength, TargetArmlength, DeltaSeconds, CameraInterpSpeed);
		//SpringArm->TargetArmLength = NewLength;
		float NewLength = FMath::FInterpTo(CurrentLength, TargetArmlength, DeltaTime, CameraInterpSpeed);
		SpringArm->TargetArmLength = NewLength;
	}
	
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

void AWOMCharacterSS::SetupPlayerInputComponent(UInputComponent* PlayerInputComponent)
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
			&AWOMCharacterSS::RightAttackPressed
		);
		
		EnhancedInputComponent->BindAction(
			LeftAttackAction,
			ETriggerEvent::Started,
			this,
			&AWOMCharacterSS::LeftAttackPressed
		);
		
		EnhancedInputComponent->BindAction(
			GuardAction,
			ETriggerEvent::Started,
			this,
			&AWOMCharacterSS::GuardPressed
		);
		
		EnhancedInputComponent->BindAction(
			GuardAction,
			ETriggerEvent::Completed,
			this,
			&AWOMCharacterSS::GuardReleased
		);
	}
}

void AWOMCharacterSS::ProcessComboCommand(EAttackInputType InputType)
{
	// 처음 공격을 시작하는 경우 (Idle 상태)
	if (CurrentComboState == FName("Idle"))
	{
		ComboActionBegin(InputType);
		return;
	}

	// 이미 공격 중인 경우: 타이머가 살아있다면 입력 버퍼에 저장
	if (ComboTimerHandle.IsValid())
	{
		bHasNextComboCommand = true;
		CurrentBufferedInput = InputType;
	}
}

void AWOMCharacterSS::ComboActionBegin(EAttackInputType FirstInput)
{
	if (!ComboActionData)
	{
		UE_LOG(LogTemp, Warning, TEXT("ComboActionData is null."));
		return;
	}

	// "Idle" 상태에서 들어온 입력에 맞는 트랜지션 찾기
	const FComboNodeData* IdleNode = ComboActionData->ComboGraph.Find(FName("Idle"));
	if (!IdleNode)
	{
		UE_LOG(LogTemp, Warning, TEXT("ComboData hasn't Idle State"));
		return;
	}

	for (const FComboTransition& Transition : IdleNode->NextTransitions)
	{
		if (Transition.InputType == FirstInput)
		{
			// 상태 전이 및 애니메이션 재생
			CurrentComboState = Transition.NextStateID;
			ExecuteComboState();
			UpdateComboUI();
			return;
		}
	}
}

void AWOMCharacterSS::ExecuteComboState()
{
	const FComboNodeData* CurrentNode = ComboActionData->ComboGraph.Find(CurrentComboState);
	if (!CurrentNode || !CurrentNode->ComboMontage)
	{
		UE_LOG(LogTemp, Warning, TEXT("CurrentNode or ComboMontage is Null"));
		return;
	}

	if (CurrentComboState == FName("State_Guard") && !bIsGuard)
	{
		bIsGuard = true;
		Stat->AddDefense(GuardDefense);
		UE_LOG(LogTemp, Warning, TEXT("Guard On"));
	}
	// else
	// {
	// 	bIsGuard = false;
	// 	Stat->SubDefense(GuardDefense);
	// 	UE_LOG(LogTemp, Warning, TEXT("Guard Off"));
	// }
	
	UAnimInstance* AnimInstance = GetMesh()->GetAnimInstance();
	if (AnimInstance)
	{
		// 가드 피격시 몽타주 섹션 재생
		if (CurrentComboState == TEXT("State_GuardHit"))
		{
			// ToDone : 피격자 쪽으로 회전
			AnimInstance->Montage_Play(CurrentNode->ComboMontage);
			AnimInstance->Montage_JumpToSection(CHARACTER_AM_SECTION_GUARD_HIT, CurrentNode->ComboMontage);
		}
		else if (CurrentComboState == TEXT("State_Guard") && bIsGuardHit)
		{
			bIsGuardHit = false;
			AnimInstance->Montage_Play(CurrentNode->ComboMontage);
			AnimInstance->Montage_JumpToSection(CHARACTER_AM_SECTION_GUARD_LOOP, CurrentNode->ComboMontage);
		}
		else if (bIsParrying)
		{
			AnimInstance->Montage_Play(CurrentNode->ComboMontage, 1.0f);
		}
		else
		{
			// 해당 상태에 할당된 개별 몽타주 재생
			// 이미 다른 몽타주가 재생 중이더라도 자동으로 블렌딩되어 넘어감			
			const float AttackSpeed = Stat->GetAttackSpeed();
			AnimInstance->Montage_Play(CurrentNode->ComboMontage, AttackSpeed);
		}
        
		// 몽타주 종료 델리게이트를 새로 재생된 몽타주에 맞춰 다시 등록
		FOnMontageEnded OnMontageEnded;
		OnMontageEnded.BindUObject(this, &AWOMCharacterSS::ComboActionEnd);
		AnimInstance->Montage_SetEndDelegate(OnMontageEnded, CurrentNode->ComboMontage);
        
		// 타이머 설정
		SetComboCheckTimer(CurrentNode->EffectiveFrameCount);
	}
	if (CurrentCompletedQuestNumber==0&&CurrentQuestState==EQuestState::InProgress)
	{
		if (CurrentComboState == FName("State_R_R_R"))
		{
			Comboflag[0]=true;
		}
	
		if (CurrentComboState == FName("State_L_L_R"))
		{
			Comboflag[1]=true;
		}
	
		if (CurrentComboState == FName("State_L_L_L_L_L"))
		{
			Comboflag[2]=true;
		}
	
		if (CurrentComboState == FName("State_Guard"))
		{
			Comboflag[3]=true;
		}
	}
}

void AWOMCharacterSS::ComboActionEnd(UAnimMontage* TargetMontage, bool bInterrupted)
{
	// 몽타주가 중간에 끊긴 거라면 (다음 콤보 진입으로 인해 덮어씌워짐)
	if (bInterrupted)
	{
		// 이미 ExecuteComboState에서 새로운 상태로 전이됨
		return; 
	}
		
	// 방해받지 않고 모션이 끝까지 완료되었다면 (콤보가 완전히 종료됨)	
	CurrentComboState = FName("Idle");
	bHasNextComboCommand = false;
	ComboTimerHandle.Invalidate();
	
	bIsParrying = false;
	bIsInvincible = false;
	
	TargetArmlength = OriginArmlength;
	TargetSpringArmLocation = OriginSpringArmLocation;
	
	UpdateComboUI();
}

void AWOMCharacterSS::SetComboCheckTimer(float EffectiveFrame)
{
	ComboTimerHandle.Invalidate();

	//ensureAlways(EffectiveFrame > 0);

	// 타이머가 필요없는 상황이면 함수 종료 
	// 마지막 콤보 / 가드 중 + 해제
	if (EffectiveFrame <= 0.0f)
	{
		return;
	}
	
	// 애니메이션 재생 속도
	const float AttackSpeed = Stat->GetAttackSpeed();
	float ComboEffectTime = (EffectiveFrame / ComboActionData->FrameRate) / AttackSpeed;

	// 타이머 설정
	GetWorld()->GetTimerManager().SetTimer(
		ComboTimerHandle,
		this,
		&AWOMCharacterSS::ComboCheck,
		ComboEffectTime,
		false
	);
}

void AWOMCharacterSS::ComboCheck()
{
	ComboTimerHandle.Invalidate();

	if (bHasNextComboCommand)
	{
		// 현재 상태에서 저장된 입력(CurrentBufferedInput)으로 갈 수 있는 다음 상태 탐색
		const FComboNodeData* CurrentNode = ComboActionData->ComboGraph.Find(CurrentComboState);
		
		if (CurrentNode)
		{
			for (const FComboTransition& Transition : CurrentNode->NextTransitions)
			{
				if (Transition.InputType == CurrentBufferedInput)
				{
					CurrentComboState = Transition.NextStateID;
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

void AWOMCharacterSS::ForceComboTransition(EAttackInputType InputType)
{
	// 현재 상태에서 해당 입력으로 갈 수 있는 트랜지션을 즉시 찾아 실행
	const FComboNodeData* CurrentNode = ComboActionData->ComboGraph.Find(CurrentComboState);
	if (CurrentNode)
	{
		for (const FComboTransition& Transition : CurrentNode->NextTransitions)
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

void AWOMCharacterSS::PlayHitAnimation(const AActor* DamageCauser)
{
	//Super::PlayHitAnimation(DamageCauser);
		
	if (!HitMontage)
	{
		UE_LOG(LogTemp, Log, TEXT("HitMontage is Null"));
		return;
	}
	
	if (bIsParrying)
	{
		UE_LOG(LogTemp, Log, TEXT("쉿! 패링 중"));
		return;
	}

	if (bIsGuard)
	{
		// 공격자를 향해 회전 및 넉백
		if (DamageCauser)
		{
			// 나와 공격자의 위치를 가져옵니다.
			FVector MyLocation = GetActorLocation();
			FVector AttackerLocation = DamageCauser->GetActorLocation();

			// 방향 벡터 계산 (도착점 - 시작점)
			FVector DirectionToAttacker = AttackerLocation - MyLocation;

			// Z축(높낮이) 차이를 0으로 만들어 캐릭터가 위아래로 기울어지는 것을 방지합니다.
			DirectionToAttacker.Z = 0.0f;

			// 방향 벡터를 기반으로 회전값(Yaw)을 구합니다.
			FRotator TargetRotation = DirectionToAttacker.Rotation();

			// 액터의 회전값을 즉시 변경합니다.
			SetActorRotation(TargetRotation);
			
			// 넉백
			FVector KnockbackDirection = MyLocation - AttackerLocation;
			
			KnockbackDirection.Z = 0.0f;
			KnockbackDirection.Normalize(); // 방향만 남기기

			// 밀려날 힘(속도)을 설정합니다. (수치는 테스트하며 조절)
			float KnockbackForce = 1000.0f; 
			FVector LaunchVelocity = KnockbackDirection * KnockbackForce;

			// 캐릭터를 밀어냅니다.
			// bXYOverride, bZOverride를 true로 주면 기존에 이동하던 관성을 무시하고 칼같이 밀어냅니다.
			LaunchCharacter(LaunchVelocity, true, true);
			
			RootMotionSwitch(true);			
		}
		
		bIsGuardHit = true;
		ForceComboTransition(EAttackInputType::GuardSuccess);		
		
		// 가드 피격 카메라 쉐이크 적용
		AWOMPlayerController* PlayerController = Cast<AWOMPlayerController>(GetController());
		if (PlayerController)
		{
			TSubclassOf<UCameraShakeBase> HitCameraShake = UWOMGameSingleton::Get().GetOrLoadClass<UCameraShakeBase>(CS_HitPath);
			if (HitCameraShake)
			{
				PlayerController->ClientStartCameraShake(HitCameraShake, 0.5f);
			}
		}
	}
	else
	{
		const FName SectionName = GetHitSectionName(DamageCauser);
		
		PlayAnimMontage(HitMontage, 1.5f, SectionName);
		
		CurrentComboState = FName("Idle");
		bHasNextComboCommand = false;
		ComboTimerHandle.Invalidate();
		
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
		
		UpdateComboUI();
	}	
}

void AWOMCharacterSS::RootMotionSwitch(bool IsOn)
{
	if (IsOn)
	{
		if (GetMesh() && GetMesh()->GetAnimInstance())
		{
			GetMesh()->GetAnimInstance()->SetRootMotionMode(ERootMotionMode::IgnoreRootMotion);
        
			FTimerHandle MyTimerHandle;
			FTimerDelegate TimerDelegate;
			TimerDelegate.BindUObject(this, &AWOMCharacterSS::RootMotionSwitch, false);

			// 타이머 실행 (3초 뒤에 MyCustomFunction("Hello World!", 5)가 호출됨)
			GetWorld()->GetTimerManager().SetTimer(
				MyTimerHandle,
				TimerDelegate,
				0.5f,
				false
			);
		}
	}
	else
	{
		if (GetMesh() && GetMesh()->GetAnimInstance())
		{
			GetMesh()->GetAnimInstance()->SetRootMotionMode(ERootMotionMode::RootMotionFromMontagesOnly);
		}
	}
}

void AWOMCharacterSS::RightAttackPressed()
{
	ProcessComboCommand(EAttackInputType::RightPressed);
}

void AWOMCharacterSS::LeftAttackPressed()
{
	ProcessComboCommand(EAttackInputType::LeftPressed);
}

void AWOMCharacterSS::GuardPressed()
{
	ProcessComboCommand(EAttackInputType::CtrlPressed);
}

void AWOMCharacterSS::GuardReleased()
{
	if (bIsGuard)
	{
		bIsGuard = false;
		Stat->SubDefense(GuardDefense);
		UE_LOG(LogTemp, Warning, TEXT("Guard Off"));
	}
	
	// 가드 피격 상태 일때는 피격 애니메이션 종류 후에 Idle로 전환
	if (!bIsGuardHit)
	{
		ForceComboTransition(EAttackInputType::CtrlReleased);
	}
}

void AWOMCharacterSS::GuardHitEnd()
{
	// 가드 피격 애니메이션 재생 후
	if (CurrentComboState == TEXT("State_GuardHit"))
	{
		// 아직 Ctrl 키를 누르고 있다면 가드 상태로 전환
		if (bIsGuard)
		{
			ForceComboTransition(EAttackInputType::ReturnToGuard);
			return;
		}
		// 피격 중에 Ctrl 키를 뗏다면 Idle 상태로 전환
		else
		{
			bIsGuardHit = false;
		}
	}
}

void AWOMCharacterSS::ParrySucceed()
{
	bIsParrying = true;
	bIsInvincible = true;
	
	TargetArmlength = 150.f;
	TargetSpringArmLocation = FVector(0.0f, 0.0f, 50.0f);
	
	ForceComboTransition(EAttackInputType::ParrySuccess);
}
