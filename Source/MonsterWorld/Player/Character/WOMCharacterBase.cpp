// Fill out your copyright notice in the Description page of Project Settings.


#include "WOMCharacterBase.h"

#include "EnhancedInputComponent.h"
#include "EnhancedInputSubsystems.h"
#include "Camera/CameraComponent.h"
#include "GameFramework/CharacterMovementComponent.h"
#include "Game/WOMGameMode.h"
#include "GameFramework/SpringArmComponent.h"

#include "InputAction.h"
#include "InputMappingContext.h"
#include "NiagaraFunctionLibrary.h"
#include "Components/SphereComponent.h"
#include "WOMPlayerCombatSystem.h"
#include "WOMPlayerController.h"
#include "Component/WOMNavGuideComponent.h"
#include "Engine/DamageEvents.h"
#include "Components/CapsuleComponent.h"
#include "Game/WOMGameInstance.h"

#include "GameData/WOMGameSingleton.h"
#include "Kismet/GameplayStatics.h"
#include "NPC/WOMNPCQuest.h"
#include "Player/GameData/WOMQuestData.h"
#include "Player/UI/WOMHUDWidget.h"
#include "Player/GameData/WOMCharacterUtil.h"
#include "Player/CharacterStat/WOMCharacterStatComponent.h"
#include "Player/Interface/WOMInteractableInterface.h"
#include "Player/Inventory/InventoryComponent.h"

// Sets default values
AWOMCharacterBase::AWOMCharacterBase()
{
	// Set this character to call Tick() every frame.  You can turn this off to improve performance if you don't need it.
	PrimaryActorTick.bCanEverTick = true;

	bIsInCombat = false;

	// 스프링 암 컴포넌트 생성
	// 컨트롤러의 회전 값을 받아서 설정하는 옵션 비활성화.
	bUseControllerRotationPitch = false; // Y축 회전.
	bUseControllerRotationYaw = false; // Z축 회전.
	bUseControllerRotationRoll = false; // X축 회전.

	//퀘스트 초기화
	CurrentCompletedQuestNumber = 0;

	// 무브먼트 설정.
	// 캐릭터가 이동하는 방향에 맞게 회전을 해주는 옵션.
	GetCharacterMovement()->bOrientRotationToMovement = true;
	GetCharacterMovement()->RotationRate = FRotator(0.0f, 720.0f, 0.0f);

	// 메시 컴포넌트 설정.
	GetMesh()->SetRelativeLocationAndRotation(
		FVector(0.0f, 0.0f, -88.0f),
		FRotator(0.0f, -90.0f, 0.0f)
	);

	// 메시 애셋 지정 (검색 필요함).
	static ConstructorHelpers::FObjectFinder<USkeletalMesh> CharacterMesh(
		TEXT("/Game/Player/Dark_Knight/Dark_Knight_Female/Meshes/SKM_DKF_Full.SKM_DKF_Full")
	);

	// 로드 성공했으면 설정.
	if (CharacterMesh.Succeeded())
	{
		GetMesh()->SetSkeletalMesh(CharacterMesh.Object);
	}

	// 애님 블루프린트 클래스 정보 지정.
	static ConstructorHelpers::FClassFinder<UAnimInstance> CharacterAnim(
		TEXT("/Game/Player/Animation/ABP_WOMCharacter.ABP_WOMCharacter_C")
	);

	if (CharacterAnim.Succeeded())
	{
		GetMesh()->SetAnimInstanceClass(CharacterAnim.Class);
	}

	// 컴포넌트 생성.
	SpringArm = CreateDefaultSubobject<USpringArmComponent>(
		TEXT("SpringArm"));
	// 계층 설정 (루트 컴포넌트 아래로).
	SpringArm->SetupAttachment(RootComponent);
	SpringArm->TargetArmLength = 300.0f;
	// 컨트롤러의 회전 값을 사용할 지 여부.
	SpringArm->bUsePawnControlRotation = true;
	SpringArm->bDoCollisionTest = false;

	SpringArm->SetRelativeLocation(FVector(0.0f, 0.0f, 100.0f));

	TargetArmlength = SpringArm->TargetArmLength;
	TargetSpringArmLocation = SpringArm->GetRelativeLocation();


	GetCapsuleComponent()->SetCollisionObjectType(ECC_GameTraceChannel2);

	GetCapsuleComponent()->SetCollisionResponseToChannel(ECC_GameTraceChannel1, ECR_Ignore);
	GetCapsuleComponent()->SetCollisionResponseToChannel(ECC_GameTraceChannel2, ECR_Ignore);

	// 카메라 컴포넌트.
	Camera = CreateDefaultSubobject<UCameraComponent>(
		TEXT("Camera"));
	Camera->SetupAttachment(SpringArm);

	// 상호작용 대상을 감지할 구체 콜리전 생성
	InteractionTrigger = CreateDefaultSubobject<USphereComponent>(TEXT("InteractionTrigger"));
	InteractionTrigger->SetupAttachment(RootComponent);
	InteractionTrigger->SetSphereRadius(InteractDistance);

	// 이벤트 바인딩
	InteractionTrigger->OnComponentBeginOverlap.AddDynamic(
		this, &AWOMCharacterBase::OnInteractTriggerBeginOverlap);
	InteractionTrigger->OnComponentEndOverlap.AddDynamic(
		this, &AWOMCharacterBase::OnInteractTriggerEndOverlap);

	// 입력 관련 애셋 로드 및 설정.
	static ConstructorHelpers::FObjectFinder<UInputMappingContext> BaseMappingContextRef(
		TEXT("/Game/Player/Input/InputMappingContext/IMC_WOMCharacterBase.IMC_WOMCharacterBase")
	);

	if (BaseMappingContextRef.Succeeded())
	{
		BaseMappingContext = BaseMappingContextRef.Object;
	}

	static ConstructorHelpers::FObjectFinder<UInputMappingContext> GSMappingContextRef(
		TEXT("/Game/Player/Input/InputMappingContext/IMC_WOMCharacterGS.IMC_WOMCharacterGS")
	);

	if (GSMappingContextRef.Succeeded())
	{
		WeaponTypeMappingContexts.Add(
			EWOMCharacterType::GreatSword, GSMappingContextRef.Object);
	}

	static ConstructorHelpers::FObjectFinder<UInputMappingContext> SSMappingContextRef(
		TEXT("/Game/Player/Input/InputMappingContext/IMC_WOMCharacterSS.IMC_WOMCharacterSS")
	);

	if (SSMappingContextRef.Succeeded())
	{
		WeaponTypeMappingContexts.Add(
			EWOMCharacterType::SwordShield, SSMappingContextRef.Object);
	}

	static ConstructorHelpers::FObjectFinder<UInputMappingContext> BowMappingContextRef(
		TEXT("/Game/Player/Input/InputMappingContext/IMC_WOMCharacterBow.IMC_WOMCharacterBow")
	);

	if (BowMappingContextRef.Succeeded())
	{
		WeaponTypeMappingContexts.Add(
			EWOMCharacterType::Bow, BowMappingContextRef.Object);
	}

	static ConstructorHelpers::FObjectFinder<UInputAction> LookActionRef(
		TEXT("/Game/Player/Input/Actions/IA_Look.IA_Look")
	);

	if (LookActionRef.Succeeded())
	{
		LookAction = LookActionRef.Object;
	}

	static ConstructorHelpers::FObjectFinder<UInputAction> MoveActionRef(
		TEXT("/Game/Player/Input/Actions/IA_Move.IA_Move")
	);

	if (MoveActionRef.Succeeded())
	{
		MoveAction = MoveActionRef.Object;
	}

	static ConstructorHelpers::FObjectFinder<UInputAction> SprintActionRef(
		TEXT("/Game/Player/Input/Actions/IA_Sprint.IA_Sprint")
	);

	if (SprintActionRef.Succeeded())
	{
		SprintAction = SprintActionRef.Object;
	}

	static ConstructorHelpers::FObjectFinder<UInputAction> QuickSlotUseActionRef(
		TEXT("/Game/Player/Input/Actions/IA_QuickSlotItemUse.IA_QuickSlotItemUse")
	);

	if (QuickSlotUseActionRef.Succeeded())
	{
		QuickSlotUseAction = QuickSlotUseActionRef.Object;
	}

	static ConstructorHelpers::FObjectFinder<UInputAction> QuickSlotScrollActionRef(
		TEXT("/Game/Player/Input/Actions/IA_QuickSlotItemScroll.IA_QuickSlotItemScroll")
	);

	if (QuickSlotScrollActionRef.Succeeded())
	{
		QuickSlotScrollAction = QuickSlotScrollActionRef.Object;
	}

	static ConstructorHelpers::FObjectFinder<UInputAction> InteractActionRef(
		TEXT("/Game/Player/Input/Actions/IA_Interact.IA_Interact")
	);

	if (InteractActionRef.Succeeded())
	{
		InteractAction = InteractActionRef.Object;
	}

	// 죽음 몽타주 애셋 로드
	static ConstructorHelpers::FObjectFinder<UAnimMontage> DeadMontageRef(
		TEXT("/Game/Player/Animation/AM_Dead.AM_Dead")
	);

	if (DeadMontageRef.Succeeded())
	{
		DeadMontage = DeadMontageRef.Object;
	}

	// 피격 몽타주 애셋 로드
	static ConstructorHelpers::FObjectFinder<UAnimMontage> HitMontageRef(
		TEXT("/Game/Player/Animation/AM_Hit.AM_Hit")
	);

	if (HitMontageRef.Succeeded())
	{
		HitMontage = HitMontageRef.Object;
	}

	// 승리 몽타주 로드
	static ConstructorHelpers::FObjectFinder<UAnimMontage> WinMontageRef(
		TEXT("/Game/Player/Animation/AM_Win.AM_Win")
	);

	if (WinMontageRef.Succeeded())
	{
		WinMontage = WinMontageRef.Object;
	}

	// 스탯 컴포넌트 생성
	Stat = CreateDefaultSubobject<UWOMCharacterStatComponent>(TEXT("Stat"));

	// 인벤토리 컴포넌트 생성
	Inventory = CreateDefaultSubobject<UInventoryComponent>(TEXT("Inventory"));

	// 기본 캐릭터 타입은 대검
	CharacterType = EWOMCharacterType::GreatSword;

	// MainWeapon 컴포넌트
	MainWeapon = CreateDefaultSubobject<UStaticMeshComponent>(TEXT("MainWeapon"));

	// SubWeapon 컴포넌트
	SubWeapon = CreateDefaultSubobject<UStaticMeshComponent>(TEXT("SubWeapon"));

	// 계층 설정
	SubWeapon->SetupAttachment(GetMesh(), SUB_WEAPON_SOCKET);

	// 공격판정에 사용할 전투 컴포넌트
	CombatSystem = CreateDefaultSubobject<UWOMPlayerCombatSystem>(TEXT("CombatSystem"));

	// 네비게이션 가이드 컴포넌트 생성 및 부착
	NavGuide = CreateDefaultSubobject<UWOMNavGuideComponent>(TEXT("NavGuide"));

	static ConstructorHelpers::FObjectFinder<USoundBase> InteractSoundRef(
		TEXT("/Game/Player/Sounds/UI/Interaction.Interaction"));

	if (InteractSoundRef.Succeeded())
	{
		InteractSound = InteractSoundRef.Object;
	}
}

// Called when the game starts or when spawned
void AWOMCharacterBase::BeginPlay()
{
	Super::BeginPlay();

	if (UWorld* World = GetWorld())
	{
		if (AWOMGameMode* GM = Cast<AWOMGameMode>(World->GetAuthGameMode()))
		{
			GM->OnMonsterKilled.AddDynamic(this, &AWOMCharacterBase::HandleOnMonsterKilled);
			UE_LOG(LogTemp, Warning, TEXT("플레이어가 게임모드의 OnMonsterKilled 델리게이트를 성공적으로 구독했습니다!"));
		}
		else
		{
			UE_LOG(LogTemp, Error, TEXT("플레이어 BeginPlay: AWOMGameMode를 찾을 수 없어 델리게이트 구독 실패!"));
		}
	}

	// TEST
	//CurrentCompletedQuestNumber = 4;
}

void AWOMCharacterBase::Tick(float DeltaTime)
{
	Super::Tick(DeltaTime);

	//FString QuestState = UEnum::GetValueAsString(CurrentQuestState);
	//UE_LOG(LogPlayerInput, Log, TEXT("CurrentQuestState: %s, CurrentKillCount: %d"),*QuestState , CurrentKillCount);

	// 특별한 경우를 제외하면 Idle 상태에만 스태미나 변동
	if (CurrentComboState == FName("Idle"))
	{
		float CurrentStamina = Stat->GetCurrentStamina();
		float MaxStamina = Stat->GetMaxStamina();

		// 달리기 중인 경우 스태미나 감소
		if (bIsSprint && GetMovementComponent()->Velocity.Size() > 0.0f)
		{
			float NewStamina = FMath::Clamp<float>(CurrentStamina - (30.0f * DeltaTime), 0.0f, MaxStamina);

			// 달리기 중에 스태미나가 0이 된다면
			if (NewStamina <= 0.0f)
			{
				// 달리기 종료
				SprintEnd();

				// 탈진 상태 돌입
				bIsExhausted = true;
			}

			Stat->SetStamina(NewStamina);
		}
		else
		{
			float NewStamina = FMath::Clamp<float>(CurrentStamina + (120.0f * DeltaTime), 0.0f, MaxStamina);

			if (NewStamina >= MaxStamina)
			{
				// 탈진 상태라면 탈진 상태 회복
				if (bIsExhausted)
				{
					bIsExhausted = false;
				}
			}

			Stat->SetStamina(NewStamina);
		}
	}

	FindBestInteractableActor();

	if (ExInteractableActor)
	{
		IWOMInteractableInterface* InteractActor = Cast<IWOMInteractableInterface>(ExInteractableActor);
		InteractActor->SetHighlightInteractableUI(false);
	}

	if (BestInteractableActor)
	{
		IWOMInteractableInterface* InteractActor = Cast<IWOMInteractableInterface>(BestInteractableActor);
		InteractActor->SetHighlightInteractableUI(true);
	}
}

void AWOMCharacterBase::EnddingPlay()
{
	AWOMPlayerController* PC = Cast<AWOMPlayerController>(GetController());
	if (!PC)
	{
		UE_LOG(LogTemp, Warning, TEXT("AWOMCharacterBase::SetEnding() 1"));
		return;
	}
	
	PC->SetIgnoreMoveInput(true);
	ConsumeMovementInputVector();
	
	if (GetMovementComponent())
	{
		GetMovementComponent()->StopMovementImmediately();
	}
	
	// 입력 모드를 다시 게임 전용으로 변환하고 마우스 커서 숨기기
	FInputModeUIOnly InputMode;
	PC->SetInputMode(InputMode);
	PC->bShowMouseCursor = true;

	// 플레이어 몽타주 재생
	PlayAnimMontage(WinMontage, 1.0f);

	// 엔딩 위젯
	PC->SetEnding();
}

// Called to bind functionality to input
void AWOMCharacterBase::SetupPlayerInputComponent(UInputComponent* PlayerInputComponent)
{
	Super::SetupPlayerInputComponent(PlayerInputComponent);

	// 입력 매핑 컨텍스트 설정.
	APlayerController* PlayerController = Cast<APlayerController>(GetController());
	if (PlayerController)
	{
		UEnhancedInputLocalPlayerSubsystem* InputSystem
			= ULocalPlayer::GetSubsystem<UEnhancedInputLocalPlayerSubsystem>(PlayerController->GetLocalPlayer());

		if (InputSystem)
		{
			InputSystem->AddMappingContext(BaseMappingContext, 0);
		}
	}

	// 바인딩 - 향상된 입력 시스템 컴포넌트를 활용해서 설정.
	UEnhancedInputComponent* EnhancedInputComponent = Cast<UEnhancedInputComponent>(PlayerInputComponent);
	if (EnhancedInputComponent)
	{
		// 입력 바인딩 -> 이벤트와 실행 함수를 연결하는 과정.
		EnhancedInputComponent->BindAction(
			MoveAction,
			ETriggerEvent::Triggered,
			this,
			&AWOMCharacterBase::Move
		);

		EnhancedInputComponent->BindAction(
			LookAction,
			ETriggerEvent::Triggered,
			this,
			&AWOMCharacterBase::Look
		);

		EnhancedInputComponent->BindAction(
			SprintAction,
			ETriggerEvent::Started,
			this,
			&AWOMCharacterBase::SprintStart
		);

		EnhancedInputComponent->BindAction(
			SprintAction,
			ETriggerEvent::Completed,
			this,
			&AWOMCharacterBase::SprintEnd
		);

		EnhancedInputComponent->BindAction(
			QuickSlotUseAction,
			ETriggerEvent::Started,
			this,
			&AWOMCharacterBase::UseCurrentQuickSlot
		);

		EnhancedInputComponent->BindAction(
			QuickSlotScrollAction,
			ETriggerEvent::Triggered,
			this,
			&AWOMCharacterBase::ScrollQuickSlot
		);

		EnhancedInputComponent->BindAction(
			InteractAction,
			ETriggerEvent::Started,
			this,
			&AWOMCharacterBase::TryInteract
		);
	}
}

void AWOMCharacterBase::PostInitializeComponents()
{
	Super::PostInitializeComponents();

	// 스탯 컴포넌트의 죽음 델리게이트에 함수 연결
	Stat->OnHPZero.AddUObject(this, &AWOMCharacterBase::SetDead);
}

void AWOMCharacterBase::AttackDamageCheck(const float Damage, AActor* DamageCauser)
{
	// 방어력 고려 대미지 처리
	// 캐릭터의 방어력 / 최대 방어력 만큼 감소된 대미지
	float ApplyDamageRatio = 1 - (Stat->GetDefense() / CHARACTER_MAX_DEFENSE);
	ApplyDamageRatio = FMath::Clamp<float>(ApplyDamageRatio, 0.0f, 1.0f);

	const float ApplyDamageAmount = Damage * ApplyDamageRatio;

	//UE_LOG(LogTemp, Log, TEXT("origin Damage : %f, Defense Damage : %f"), Damage, ApplyDamageAmount);

	FDamageEvent DamageEvent;

	TakeDamage(ApplyDamageAmount, DamageEvent, GetController(), DamageCauser);
}

float AWOMCharacterBase::TakeDamage(
	float DamageAmount,
	struct FDamageEvent const& DamageEvent,
	class AController* EventInstigator,
	AActor* DamageCauser)
{
	if (bIsInvincible)
	{
		float elapsedTime = GetWorld()->GetTimerManager().GetTimerElapsed(DodgeTimer);
		if (elapsedTime < 0.1f)
		{
			Stat->SetStamina(Stat->GetCurrentStamina() + 60.0f);
		}

		return 0.0f;
	}

	Super::TakeDamage(DamageAmount, DamageEvent, EventInstigator, DamageCauser);

	// 죽음 설정

	//SetDead();
	Stat->ApplyDamage(DamageAmount);

	// 플레이어가 죽지 않았고 
	// ToDone : 특정 대미지 이상 피격 애니메이션 재생 / 피격시 넉백 등 상의 필요
	// ToDone : 피격 사운드, 이펙트 필요
	if (Stat->GetCurrentHP() >= KINDA_SMALL_NUMBER)
	{
		PlayHitAnimation(DamageCauser);
	}

	return DamageAmount;
}

void AWOMCharacterBase::Move(const FInputActionValue& Value)
{
	// 입력 값 읽어오기 ( 입력에 지정된 타입으로 변환 ).
	FVector2D Movement = Value.Get<FVector2D>();

	// 이동할 방향 만들기.
	// 카메라가 바라보는 방향 (컨트롤러의 방향)를 기준으로 방향 만들기.
	FRotator Rotation = GetControlRotation();
	FRotator YawRotation(0.0f, Rotation.Yaw, 0.0f);

	// 앞방향.
	FVector ForwardVector
		= FRotationMatrix(YawRotation).GetUnitAxis(EAxis::X);

	// 오른쪽 방향.
	FVector RightVector
		= FRotationMatrix(YawRotation).GetUnitAxis(EAxis::Y);

	// 무브먼트 컴포넌트에 입력 전달하기.
	AddMovementInput(ForwardVector, Movement.Y);
	AddMovementInput(RightVector, Movement.X);
}

void AWOMCharacterBase::Look(const FInputActionValue& Value)
{
	// 입력 값 가져오기.
	FVector2D RotationValue = Value.Get<FVector2D>();

	// 회전 처리 (카메라 회전).
	// 컨트롤러를 회전 시키면 스프링 암 컴포넌트가 회전 함.
	AddControllerYawInput(RotationValue.X);
	AddControllerPitchInput(-RotationValue.Y);
}

void AWOMCharacterBase::SprintStart()
{
	// 탈진 상태이거나 스태미나가 0이면 달리기 불가
	if (bIsExhausted || Stat->GetCurrentStamina() <= 0.0f)
	{
		return;
	}

	// 캐릭터의 최대 걷기 속도를 달리기 속도로 변경
	GetCharacterMovement()->MaxWalkSpeed = SprintSpeed;
	bIsSprint = true;
}

void AWOMCharacterBase::SprintEnd()
{
	// 캐릭터의 최대 걷기 속도를 달리기 속도로 변경
	GetCharacterMovement()->MaxWalkSpeed = WalkSpeed;
	bIsSprint = false;
}

void AWOMCharacterBase::UseCurrentQuickSlot()
{
	if (Inventory)
	{
		Inventory->UseQuickSlot();
	}
}

void AWOMCharacterBase::ScrollQuickSlot(const FInputActionValue& Value)
{
	// Axis1D에서 float 값 가져오기
	float ScrollDirection = Value.Get<float>();

	if (Inventory)
	{
		Inventory->CycleQuickSlot(ScrollDirection > 0.0f);
	}
}

void AWOMCharacterBase::TryInteract()
{
	if (!BestInteractableActor)
	{
		UE_LOG(LogTemp, Warning, TEXT("BestTarget is Empty"));
		return;
	}

	IWOMInteractableInterface* InteractActor = Cast<IWOMInteractableInterface>(BestInteractableActor);
	if (InteractActor)
	{
		InteractActor->Interact(this);

		// 사운드 애샛 로드해오기
		USoundBase* SoundAsset = UWOMGameSingleton::Get().GetOrLoadObject<USoundBase>(
			FName(InteractSound.ToSoftObjectPath().GetAssetPathString()));

		if (SoundAsset)
		{
			UGameplayStatics::PlaySound2D(GetWorld(), SoundAsset);
		}

		BestInteractableActor = nullptr;
	}
}

void AWOMCharacterBase::SetDead()
{
	// 죽었을 때 필요한 작업

	// 현재 적용 중인 버프 모두 해제
	Stat->RemoveAllBuffs();

	// 무브먼트 끄기
	GetCharacterMovement()->SetMovementMode(MOVE_None);

	// 죽는 모션 재생 (몽타주 재생 요청)
	PlayDeadAnimation();

	// 콜리전 끄기
	SetActorEnableCollision(false);

	// 플레이어 입력 막기
	AWOMPlayerController* PC = Cast<AWOMPlayerController>(GetController());
	if (PC)
	{
		// 사망 UI 처리
		PC->PlayerDeadUIProcess();
	}
}

void AWOMCharacterBase::PlayDeadAnimation()
{
	// 몽타주 재생을 위해 애님 인스턴스 가져오기
	UAnimInstance* AnimInstance = GetMesh()->GetAnimInstance();
	if (AnimInstance)
	{
		// 재생 중일 수 있는 몽타주 모두 종료
		AnimInstance->StopAllMontages(0.0f);

		// 죽음 몽타주 재생
		AnimInstance->Montage_Play(DeadMontage);
	}
}

void AWOMCharacterBase::PlayHitAnimation(const AActor* DamageCauser)
{
	const FName SectionName = GetHitSectionName(DamageCauser);

	if (!HitMontage)
	{
		UE_LOG(LogTemp, Log, TEXT("HitMontage is Null"));
		return;
	}

	float AnimDuration = PlayAnimMontage(HitMontage, 1.5f, SectionName);

	if (AnimDuration > 0.0f)
	{
		//UE_LOG(LogTemp, Log, TEXT("[%s] 방향 피격 애니메이션 재생 성공!"), *SectionName.ToString());
	}
}

FName AWOMCharacterBase::GetHitSectionName(const AActor* DamageCauser)
{
	if (!DamageCauser)
	{
		UE_LOG(LogTemp, Warning, TEXT("Damage Causer is NULL"));
		return FName();
	}

	// 나를 향해 날아오는 피격 방향 벡터 계산 (월드 좌표 기준)
	FVector HitDirection = (DamageCauser->GetActorLocation() - GetActorLocation()).GetSafeNormal();

	// 월드 방향 벡터를 캐릭터의 로컬 공간으로 변환
	// (캐릭터가 어느 방향을 보고 있든, 정면이 X축, 오른쪽이 Y축이 되도록 만듭니다)
	FVector LocalHitDirection = GetActorTransform().InverseTransformVectorNoScale(HitDirection);

	// Atan2 함수를 사용하여 X, Y 좌표를 각도(-180도 ~ 180도)로 변환
	// 언리얼의 FMath::Atan2는 (Y, X) 순서로 인자를 받습니다.
	float HitAngle = FMath::RadiansToDegrees(FMath::Atan2(LocalHitDirection.Y, LocalHitDirection.X));

	// 💡 4방향: 90도씩 공간을 쪼갭니다.
	// Front: -45도 ~ 45도
	if (HitAngle >= -45.0f && HitAngle <= 45.0f)
	{
		return FName(CHARACTER_AM_SECTION_HIT_FORWARD);
	}
	// Right: 45도 ~ 135도
	else if (HitAngle > 45.0f && HitAngle <= 135.0f)
	{
		return FName(CHARACTER_AM_SECTION_HIT_RIGHT);
	}
	// Left: -135도 ~ -45도
	else if (HitAngle >= -135.0f && HitAngle < -45.0f)
	{
		return FName(CHARACTER_AM_SECTION_HIT_LEFT);
	}

	// 나머지 뒤쪽: 135도 초과 또는 -135도 미만
	return FName(CHARACTER_AM_SECTION_HIT_BACKWARD);
}

void AWOMCharacterBase::HandleOnMonsterKilled(EMonsterType MonsterType)
{
	// 몬스터가 죽었으므로 일단 전투 모드 해제 (단순화된 로직)
	SetCombatMode(false);

	FWOMQuestData CachedQuestData;
	bool isSuccess = UWOMGameSingleton::Get().GetQuestData(CurrentCompletedQuestNumber, CachedQuestData);

	if (CurrentQuestState != EQuestState::InProgress)
	{
		return;
	}

	if (MonsterType == CachedQuestData.TargetMonsterType)
	{
		CurrentKillCount++;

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
	
	if (MonsterType == EMonsterType::Scorpion)
	{
		if (NavGuide)
		{

			NavGuide->TargetLocation = FVector(3900.0f,-3941.0f,1931.0f);


			NavGuide->RequestNewPath();
		}
	}
}

void AWOMCharacterBase::PlayAttackCameraShake()
{
}

void AWOMCharacterBase::UpdateComboUI()
{
}

void AWOMCharacterBase::SetCombatMode(bool bInCombat)
{
	bIsInCombat = bInCombat;
	//UE_LOG(LogTemp, Log, TEXT("Player Combat Mode: %s"), bInCombat ? TEXT("ON") : TEXT("OFF"));
}

void AWOMCharacterBase::PlayWeaponUpgradeVFX(int32 Index)
{
	static const FName ChargeVFXPath = FName("/Game/Player/Particles/NS_Upgrade_Charging.NS_Upgrade_Charging");
	static const FName ReleaseVFXPath = FName("/Game/Player/Particles/NS_Upgrade_Release.NS_Upgrade_Release");

	if (Index == 0)
	{
		UNiagaraSystem* ChargeVFX = UWOMGameSingleton::Get().GetOrLoadObject<UNiagaraSystem>(ChargeVFXPath);

		if (ChargeVFX)
		{
			UNiagaraFunctionLibrary::SpawnSystemAttached(
				ChargeVFX,
				GetMesh(),
				NAME_None, //FName(TEXT("ik_foot_root")),
				FVector::ZeroVector,
				FRotator::ZeroRotator,
				EAttachLocation::SnapToTarget,
				true // 끝나면 자동 파괴
			);
		}
		
		FTimerHandle MyTimerHandle;
		FTimerDelegate TimerDelegate;
		TimerDelegate.BindUObject(this, &AWOMCharacterBase::PlayWeaponUpgradeVFX, 1);

		// 타이머 실행 (3초 뒤에 MyCustomFunction("Hello World!", 5)가 호출됨)
		GetWorld()->GetTimerManager().SetTimer(
			MyTimerHandle,
			TimerDelegate,
			0.3f,
			false
		);
	}
	else
	{
		UNiagaraSystem* ReleaseVFX = UWOMGameSingleton::Get().GetOrLoadObject<UNiagaraSystem>(ReleaseVFXPath);

		if (ReleaseVFX)
		{
			UNiagaraFunctionLibrary::SpawnSystemAttached(
				ReleaseVFX,
				GetMesh(),
				NAME_None, //FName(TEXT("ik_foot_root")),
				FVector::ZeroVector,
				FRotator::ZeroRotator,
				EAttachLocation::SnapToTarget,
				true // 끝나면 자동 파괴
			);
		}
	}
}

void AWOMCharacterBase::RespawnPlayer()
{
	// 필요한 정보 저장하기
	UWOMGameInstance* GameInstance = Cast<UWOMGameInstance>(GetGameInstance());

	if (GameInstance)
	{
		GameInstance->SaveCurrentPlayerData(this);
	}

	AWOMPlayerController* PC = Cast<AWOMPlayerController>(GetController());
	if (PC)
	{
		PC->SetRestoreState(EWOMCharacterRestoreState::Respawn);
		PC->RespawnPlayer();
	}
}

void AWOMCharacterBase::AddBaseSetting()
{
	if (!Inventory)
	{
		UE_LOG(LogTemp, Warning, TEXT("Inventory is NULL"));
		return;
	}
	Inventory->AddBasicItems();

	if (!Stat)
	{
		UE_LOG(LogTemp, Warning, TEXT("Stat is NULL"));
		return;
	}
	Stat->SetBaseStat(CharacterType);
}

void AWOMCharacterBase::LoadCharacterSavedData(const EWOMCharacterRestoreState& CurState,
                                               const FCharacterSaveData& SaveData)
{
	WeaponLevel = SaveData.SavedWeaponLevel;

	CurrentCompletedQuestNumber = SaveData.CurrentCompletedQuestNumber;
	CurrentQuestState = SaveData.CurrentQuestState;
	CurrentKillCount = SaveData.CurrentKillCount;

	Inventory->LoadSavedItems(CurState, SaveData.SavedInventorySlots, SaveData.SavedQuickSlots);

	// 우선 기본 스탯 로드
	Stat->SetBaseStat(CharacterType);

	// 맵 이동 중이었다면 기존 스탯 로드
	if (CurState == EWOMCharacterRestoreState::MoveLevel)
	{
		if (!Stat)
		{
			UE_LOG(LogTemp, Warning, TEXT("Stat is NULL"));
			return;
		}

		Stat->SetLoadedStat(SaveData);
	}
}

void AWOMCharacterBase::SetEnding()
{
	AWOMPlayerController* PC = Cast<AWOMPlayerController>(GetController());
	if (!PC)
	{
		UE_LOG(LogTemp, Warning, TEXT("AWOMCharacterBase::SetEnding() 1"));
		return;
	}

	// 입력 모드를 다시 게임 전용으로 변환하고 마우스 커서 숨기기
	FInputModeGameOnly InputMode;
	PC->SetInputMode(InputMode);
	PC->bShowMouseCursor = false;

	// 상호작용 안뜨게 변경
	CurrentQuestState = EQuestState::InProgress;

	// 글레이시아 렉돌 상태
	AActor* NPC = UGameplayStatics::GetActorOfClass(GetWorld(), AWOMNPCQuest::StaticClass());
	if (!NPC)
	{
		UE_LOG(LogTemp, Warning, TEXT("AWOMCharacterBase::SetEnding() 2"));
		return;
	}

	AWOMNPCQuest* Gla = Cast<AWOMNPCQuest>(NPC);
	if (!Gla)
	{
		UE_LOG(LogTemp, Warning, TEXT("AWOMCharacterBase::SetEnding() 3"));
		return;
	}

	Gla->SetRagDoll();

	// 타이머 매니저를 호출하여 3초 뒤에 EndPlay 함수를 실행하도록 예약합니다.
	FTimerHandle MyTimerHandle;
	GetWorld()->GetTimerManager().SetTimer(
		MyTimerHandle, // 리모컨 (핸들)
		this, // 함수를 실행할 객체
		&AWOMCharacterBase::EnddingPlay, // 실행할 함수 포인터
		3.0f, // 대기 시간 (3초)
		false // 반복 여부 (false면 한 번만, true면 3초마다 계속 실행)
	);
}

// void AWOMCharacterBase::LoadCharacterSavedData(FCharacterSaveData SaveData)
// {
// 	// 🌟 1. 성장 및 퀘스트 정보 복구
// 	WeaponLevel = SaveData.SavedWeaponLevel;
// 	CurrentCompletedQuestNumber = SaveData.CurrentCompletedQuestNumber;
// 	CurrentQuestState = SaveData.CurrentQuestState;
// 	CurrentKillCount = SaveData.CurrentKillCount;
// 
// 	// 🌟 2. 인벤토리 복구
// 	if (Inventory)
// 	{
// 		Inventory->LoadSavedItems(SaveData.SavedInventorySlots, SaveData.SavedQuickSlots);
// 	}
// 
// 	// 🌟 3. 현재 상태(HP) 복구
// 	if (Stat && SaveData.CurrentHP > 0.0f)
// 	{
// 		Stat->SetHP(SaveData.CurrentHP);
// 	}
// 
// 	// 🌟 4. 위치 및 회전 복구 (저장된 위치가 있을 때만)
// 	if (!SaveData.PlayerLocation.IsZero())
// 	{
// 		SetActorLocationAndRotation(SaveData.PlayerLocation, SaveData.PlayerRotation, false, nullptr, ETeleportType::TeleportPhysics);
// 	}
// }

// DI (Dependency Injection)
void AWOMCharacterBase::SetupHUDWidget(UWOMHUDWidget* InHUDWidget)
{
	if (InHUDWidget)
	{
		// HP 정보도 UI에 전달
		InHUDWidget->UpdateStat(Stat->GetCharacterStat());
		InHUDWidget->UpdateHPBar(Stat->GetCurrentHP());
		InHUDWidget->UpdateStaminaBar(Stat->GetCurrentStamina());

		// 인벤토리 컴포넌트에게 퀵슬롯 초기화
		Inventory->SetupHUDWidget(InHUDWidget);

		// 전달받은 위젯의 함수를 스탯 컴포넌트가 발생하는 델리게이트에 연결(바인딩).
		Stat->OnHPChanged.AddUObject(InHUDWidget, &UWOMHUDWidget::UpdateHPBar);
		Stat->OnStaminaChanged.AddUObject(InHUDWidget, &UWOMHUDWidget::UpdateStaminaBar);

		Stat->OnMaxHPChanged.AddUObject(InHUDWidget, &UWOMHUDWidget::UpdateMaxHPBar);
		Stat->OnMaxStaminaChanged.AddUObject(InHUDWidget, &UWOMHUDWidget::UpdateMaxStaminaBar);
	}
}

void AWOMCharacterBase::OnInteractTriggerBeginOverlap(
	UPrimitiveComponent* OverlappedComponent,
	AActor* OtherActor,
	UPrimitiveComponent* OtherComp,
	int32 OtherBodyIndex,
	bool bFromSweep,
	const FHitResult& SweepResult)
{
	// 부딪힌 대상이 존재하고, 자기 자신이 아닐때
	if (OtherActor && OtherActor != this)
	{
		// 부딪힌 대상이 상호작용 인터페이스를 가지고 있는지 확인
		if (OtherActor->Implements<UWOMInteractableInterface>())
		{
			// 배열에 추가
			InteractableActors.Add(OtherActor);

			IWOMInteractableInterface* InteractActor = Cast<IWOMInteractableInterface>(OtherActor);
			if (InteractActor)
			{
				InteractActor->ToggleInteractionUI(true);
			}
		}
	}
}

void AWOMCharacterBase::OnInteractTriggerEndOverlap(
	UPrimitiveComponent* OverlappedComponent,
	AActor* OtherActor,
	UPrimitiveComponent* OtherComp,
	int32 OtherBodyIndex)
{
	// 나가는 대상이 존재하고, 자기 자신이 아닐때
	if (OtherActor && OtherActor != this)
	{
		// 나가는 대상이 상호작용 인터페이스를 가지고 있는지 확인
		if (OtherActor->Implements<UWOMInteractableInterface>())
		{
			IWOMInteractableInterface* InteractActor = Cast<IWOMInteractableInterface>(OtherActor);
			if (InteractActor)
			{
				InteractActor->ToggleInteractionUI(false);
			}

			// 범위에서 벗어나면 배열에서 제거
			InteractableActors.Remove(OtherActor);
		}
	}
}

void AWOMCharacterBase::FindBestInteractableActor()
{
	// 배열 정리
	InteractableActors.RemoveAll(
		[](AActor* Actor)
		{
			return !IsValid(Actor);
		}
	);

	// 배열에 아무것도 저장되지 않았다면 패스
	if (InteractableActors.IsEmpty())
	{
		//UE_LOG(LogTemp, Warning, TEXT("InteractableActors is Empty"));
		return;
	}

	// 상호작용할 액터를 저장할 변수
	AActor* BestTarget = nullptr;

	// 거리 값과 내적 값을 통해 점수 책정
	float HighestScore = -1.0f;

	// 플레이어의 위치와 카메라가 바라보는 방향
	FVector PlayerLocation = GetActorLocation();
	FVector CameraForward = Camera->GetForwardVector();

	// 위 / 아래 쳐다보는 각도 무시
	CameraForward.Z = 0.0f;

	// 길이가 변했으므로 다시 정규화
	CameraForward.Normalize();

	// 배열을 순회하여 어떤 액터가 내 시선 정면에 있는지 검사
	for (AActor* InteractableActor : InteractableActors)
	{
		// 예외처리
		if (!IsValid(InteractableActor))
		{
			continue;
		}

		IWOMInteractableInterface* InteractActor = Cast<IWOMInteractableInterface>(InteractableActor);
		if (InteractActor)
		{
			InteractActor->ToggleInteractionUI(true);
		}

		// 플레이어 -> 타겟을 향하는 방향 벡터
		FVector TargetLocation = InteractableActor->GetActorLocation();
		FVector DirectionToTarget = TargetLocation - PlayerLocation;
		// 타겟 방향 벡터도 Z축 무시
		DirectionToTarget.Z = 0.0f;

		// 거리 점수 계산 : 거리를 구하고 최대 상호작용 반경으로 나누어 비율 구함
		// 1.0에서 빼주면 - 가까울 수록 1.0, 멀수록 0.0에 가까워짐
		float Distance = DirectionToTarget.Size();
		float DistanceScore = 1.0f - FMath::Clamp<float>(
			Distance / InteractDistance, 0.0f, 1.0f);

		// 각도 점수 계산 : 내적 값
		// 카메라의 정면 벡터와 타겟 방향 벡터를 내적 (Dot Product)
		DirectionToTarget.Normalize();
		float AngleScore = FVector::DotProduct(CameraForward, DirectionToTarget);

		// CurrentDot > 0.5f -> 내 시야각 기준 좌우 약 60도 부채꼴 안에 있다는 뜻
		if (AngleScore > 0.5f)
		{
			// 각도와 거리에 가중치 곱해서 더하기
			float TotalScore = (AngleScore * 0.6f) + (DistanceScore * 0.4f);

			// 가장 높은 종합 점수를 가진 대상 갱신
			if (TotalScore > HighestScore)
			{
				HighestScore = TotalScore;
				BestTarget = InteractableActor;
			}
		}
	}

	// 이전에 활성화한 액터 저장
	ExInteractableActor = BestInteractableActor;
	// 활성화 액터 갱신
	BestInteractableActor = BestTarget;
}
