// Fill out your copyright notice in the Description page of Project Settings.


#include "Enemy/Character/WOMBossDragon.h"

#include "AIController.h"
#include "BehaviorTree/BehaviorTree.h"
#include "BehaviorTree/BlackboardComponent.h"
#include "Components/CapsuleComponent.h"
#include "Enemy/AI/WOMAI.h"
#include "Enemy/Animation/WOMEnemyAnimInstance.h"
#include "Enemy/AI/BossDragon/WOMBossDragonAI.h"
#include "Enemy/AI/BossDragon/WOMBossDragonAIController.h"
#include "Enemy/Component/AC_BossDragonAttack.h"
#include "Enemy/Data/BossDragonAttackData.h"
#include "Enemy/Item/WOMItemDrop.h"
#include "Game/WOMGameInstance.h"
#include "Game/WOMGameMode.h"
#include "GameFramework/CharacterMovementComponent.h"
#include "Kismet/GameplayStatics.h"
#include "Perception/AIPerceptionTypes.h"
#include "Player/Character/WOMCharacterBase.h"

AWOMBossDragon::AWOMBossDragon()
{
	AIControllerClass = AWOMBossDragonAIController::StaticClass();
	AutoPossessAI = EAutoPossessAI::PlacedInWorldOrSpawned;
	MonsterType = EMonsterType::BossDragon;
	
	// PerceptionComponent = CreateDefaultSubobject<UAIPerceptionComponent>("PerceptionComponent");
	// SightConfig = CreateDefaultSubobject<UAISenseConfig_Sight>("SightConfig");
	//
	// if (SightConfig != nullptr)
	// {
	// 	
	// 	SightConfig->SightRadius = 3000.f;
	// 	SightConfig->LoseSightRadius = 3500.f;
	// 	SightConfig->PeripheralVisionAngleDegrees = 90.f;
	// 	
	// 	SightConfig->DetectionByAffiliation.bDetectEnemies = true;
	// 	SightConfig->DetectionByAffiliation.bDetectFriendlies = true;
	// 	SightConfig->DetectionByAffiliation.bDetectNeutrals = true;
	// 	
	// 	PerceptionComponent->ConfigureSense(*SightConfig);
	// 	PerceptionComponent->SetDominantSense(SightConfig->GetSenseImplementation());
	// }
	//
	// PerceptionComponent->OnTargetPerceptionUpdated.AddDynamic(this, &AWOMBossDragon::OnTargetDetected);
	
	UCapsuleComponent* RootCapsule = GetCapsuleComponent();
	if (RootCapsule)
	{
		RootCapsule->SetCollisionProfileName(TEXT("Boss"));
		RootCapsule->SetGenerateOverlapEvents(true);
	}
	
	HitboxCapsule = CreateDefaultSubobject<UCapsuleComponent>(TEXT("HitboxCapsule"));
	HitboxCapsule->SetupAttachment(RootCapsule);
	HitboxCapsule->SetCollisionEnabled(ECollisionEnabled::QueryOnly);
	HitboxCapsule->SetCollisionProfileName(TEXT("BossHitbox"));
	HitboxCapsule->SetGenerateOverlapEvents(true);
	
	
	//enable orientation to movement
	GetCharacterMovement()->bOrientRotationToMovement = true;
	
	//set a slow, heavy rotation rate (Degrees per second)
	//180 is majestic/slow, 360 is responsive
	GetCharacterMovement()->RotationRate = FRotator(0.f, 200.f, 0.f);
	
	//Disable Controller Yaw (so the capsule doesn't snap to the controller)
	bUseControllerRotationYaw = false;
}

UAC_BossDragonAttack* AWOMBossDragon::GetAttackComponent(TSubclassOf<UAC_BossDragonAttack> ComponentClass)
{
	if (!ComponentClass) return nullptr;

	UAC_BossDragonAttack* NewComp = nullptr;
	
	if (MapAttackComponents.Contains(ComponentClass))
		NewComp = MapAttackComponents.FindRef(ComponentClass);
	else
	{//create one if not in the map
		NewComp = NewObject<UAC_BossDragonAttack>(this, ComponentClass);
		if (NewComp)
		{
			NewComp->Init(this);
			NewComp->RegisterComponent();
			MapAttackComponents.Add(ComponentClass, NewComp);
		}
	}
	
	if (NewComp)
		NewComp->InitializeFromClassDefaults(ComponentClass);
	
	return NewComp;
}

void AWOMBossDragon::BeginPlay()
{
	Super::BeginPlay();
	
	AIController =  Cast<AAIController>(GetController());
	if (!AIController)
	{
		UE_LOG(LogTemp, Warning, TEXT("AIController is null"));
	}

	AnimInstance = GetMesh()->GetAnimInstance();
	if (!AnimInstance)
	{
		UE_LOG(LogTemp, Warning, TEXT("AnimInstance is null"));
	}
	
	SetBossDragonState(EBossDragonState::Born);
	CurHealth = MaxHealth;
	
	//bind to player onposess
	if (UWorld* World = GetWorld())
	{
		if (AWOMGameMode* GM = Cast<AWOMGameMode>(World->GetAuthGameMode()))
		{
			GM->OnPlayerSpawned.BindUObject(this, &AWOMBossDragon::OnPlayerPossess);
		}
	}
}

void AWOMBossDragon::Tick(float DeltaTime)
{
	Super::Tick(DeltaTime);
	//UpdateMovementState();
}

void AWOMBossDragon::PostInitializeComponents()
{
	Super::PostInitializeComponents();
}

void AWOMBossDragon::EndPlay(const EEndPlayReason::Type EndPlayReason)
{
	for (auto& comp : MapAttackComponents)
	{
		if (comp.Value && comp.Value->IsValidLowLevel())
		{
			comp.Value->UnregisterComponent();
			comp.Value->DestroyComponent();
		}
	}
	MapAttackComponents.Empty();
	Super::EndPlay(EndPlayReason);
}

void AWOMBossDragon::AttackDamageCheck(const float Damage, AActor* DamageCauser)
{
	if (DamageCauser == this) return;
	
	if (BossDragonState == EBossDragonState::Born || BossDragonState == EBossDragonState::Death || ActionState == EActionState::Death)
		return;
	
	CurHealth -= Damage;
	//GEngine->AddOnScreenDebugMessage(-1, 2.f, FColor::Yellow, FString::Printf(TEXT("Boss Current Health: %f"), CurHealth));
	PlayHitFlash();
	SpawnDamageFont(Damage);
	
	if (CurHealth < 0.f)
	{
		ActionState = EActionState::Death;
		SetBossDragonState(EBossDragonState::Death);

		if (AWOMBossDragonAIController* BossAICtrl = Cast<AWOMBossDragonAIController>(GetController()))
		{
			if (UBlackboardComponent* BB = BossAICtrl->GetBlackboardComponent())
			{
				BB->SetValueAsBool(BBKEY_IS_DEAD, true);
			}
          
			BossAICtrl->StopMovement();
			
			if (UBehaviorTreeComponent* BTComp = Cast<UBehaviorTreeComponent>(BossAICtrl->BrainComponent))
			{
				BTComp->StopTree(EBTStopMode::Forced);
			}
			// BossAICtrl->UnPossess();
			BossAICtrl->Destroy();
		}
		
		GetCharacterMovement()->StopMovementImmediately();
		GetCharacterMovement()->DisableMovement();
		GetCapsuleComponent()->SetCollisionEnabled(ECollisionEnabled::NoCollision);
		//GetMesh()->SetCollisionEnabled(ECollisionEnabled::NoCollision);
		
		if (HitboxCapsule) HitboxCapsule->SetCollisionEnabled(ECollisionEnabled::NoCollision);

		if (DropClass)
		{
			// 라인트레이스를 통해 땅에 붙여야하지만 시간이 없으므로 하드 코딩
			FVector SpawnLocation = GetActorLocation();
			SpawnLocation.Z = 100.0f;
			
			AWOMItemDrop* DropItem = GetWorld()->
			SpawnActor<AWOMItemDrop>(DropClass, SpawnLocation, FRotator::ZeroRotator);
			
			if (DropItem)
			{
				//UE_LOG(LogTemp, Log, TEXT("DropItem ok"));
				DropItem->SetOwnedItemInfo(BONE_SIBLING, 1);
			}
			else
			{
				UE_LOG(LogTemp, Log, TEXT("DropItem no"));
			}
		}

		
		
		if (AnimInstance)
		{
			AnimInstance->StopAllMontages(0.1f);
          
			if (DeathAnimMontage) 
			{
				PlayAnimMontage(DeathAnimMontage);
			}
		}
	}
}

bool AWOMBossDragon::RequestParry(float Damage, AActor* DamageCauser)
{
	return ICombatInterface::RequestParry(Damage, DamageCauser);
}

void AWOMBossDragon::SetDead()
{
	Super::SetDead();
	if (UWOMGameInstance* GI = Cast<UWOMGameInstance>(GetGameInstance()))
	{
		GI->RegisterKilledMonster(GetFName());
	}
	GetMesh()->SetCollisionEnabled(ECollisionEnabled::NoCollision);
	Destroy();//remove from memory
}

void AWOMBossDragon::NotifyMonsterDeath()
{
	Super::NotifyMonsterDeath();
	StartDissolve();
	
	GetWorldTimerManager().SetTimer(DissolveTimerHandle, this, &AWOMBossDragon::OnDissolveComplete, 2.f, false);
}

void AWOMBossDragon::OnBornMontageEnd(UAnimMontage* Montage, bool bInterrupted)
{
	//set targetplayer
	UBlackboardComponent* BB = AIController->GetBlackboardComponent();
	if (!BB) return;
	
	APawn* PlayerPawn = UGameplayStatics::GetPlayerPawn(GetWorld(), 0);
	if (!PlayerPawn) return;
	BB->SetValueAsObject(BBKEY_TARGETPLAYER, PlayerPawn);
	TargetPlayer = PlayerPawn;
	
	SetBossDragonState(EBossDragonState::Chase);
	SetMovementState(EMovementState::Walk);
	
	if (OnBornEnd.IsBound())
	{
		OnBornEnd.Broadcast();
	}
}

void AWOMBossDragon::OnAttackMontageEnd(UAnimMontage* Montage, bool bInterrupted)
{
	SetBossDragonState(EBossDragonState::Chase);
	SetMovementState(EMovementState::Walk);
	
	if (OnAttackEnd.IsBound())
	{
		OnAttackEnd.Broadcast();
	}
}

void AWOMBossDragon::UpdateMovementState()
{
	Speed = GetVelocity().Size2D();

	if (Speed > 5.f && Speed <= 300.f)
	{
		MovementState = EMovementState::Walk;
	}
	else if (Speed > 300.f)
	{
		MovementState = EMovementState::Run;
	}
	else
	{
		MovementState = EMovementState::Idle;
	}
	
}

void AWOMBossDragon::HandleDamage(float Damage, bool bFromParry)
{
	
}

void AWOMBossDragon::OnDissolveComplete()
{
	SetDead();
}

void AWOMBossDragon::OnPlayerPossess(AActor* Character)
{
	TargetPlayer = Cast<AActor>(Character);
	UBlackboardComponent* BB = AIController->GetBlackboardComponent();
	if (!BB) return;
	BB->SetValueAsObject(BBKEY_TARGETPLAYER, TargetPlayer);
}

FName AWOMBossDragon::SelectRandomAttack()
{
	//return TEXT("Roar");
	// return TEXT("Breath");
	
 	if (!AttackDataTable) return NAME_None;
	
	if (!TargetPlayer) return NAME_None;
	
	TArray<FName> RowNames = AttackDataTable->GetRowNames();
	
	float DistanceToTarget = FVector::Dist2D(GetActorLocation(), TargetPlayer->GetActorLocation());
	TArray<FName> ValidAttackNames;
	static const FString ContextString(TEXT("Attack Selection"));
	
	for (const FName& Name : RowNames)
	{
		FBossAttackData* RowData = AttackDataTable->FindRow<FBossAttackData>(Name, ContextString);
		if (!RowData) continue;
		
		// 거리 조건 및 쿨타임 체크 (데이터 테이블에 정의된 값 기준)
		if (DistanceToTarget >= RowData->MinAttackRange && DistanceToTarget <= RowData->MaxAttackRange)
		{
			ValidAttackNames.Add(Name);
		}
	}
	
	if (ValidAttackNames.Num() > 0)
	{
		int32 RandomIndex = FMath::RandRange(0, ValidAttackNames.Num() - 1);
		return ValidAttackNames[RandomIndex];
	}
	
	return NAME_None;
}

void AWOMBossDragon::PlayBornMontage()
{
	SetBossDragonState(EBossDragonState::Born);
	SetMovementState(EMovementState::Idle);
	
	if (AnimInstance)
	{
		PlayAnimMontage(BornAnimMontage);
	}
}

void AWOMBossDragon::PlayAttackMontageByName(const FName& AttackName)
{
	if (!AttackDataTable) return;
	
	static const FString ContextString(TEXT("Attack Selection Context"));
	FBossAttackData* AttackData = AttackDataTable->FindRow<FBossAttackData>(AttackName, ContextString);
	if (AttackData && AttackData->AttackMontage)
	{
		CurrentAttackData = *AttackData;
		
		SetBossDragonState(EBossDragonState::Combat);
		SetMovementState(EMovementState::Idle);
		
		if (AnimInstance)
		{
			PlayAnimMontage(AttackData->AttackMontage);
		}
	}
}

void AWOMBossDragon::DebugPlayCurrentMontage()
{
	if (AttackAnimMontages.IsValidIndex(0))
	{
		PlayAnimMontage(AttackAnimMontages[0]);
	}
}

void AWOMBossDragon::SetBossDragonState(EBossDragonState State)
{
	BossDragonState = State;
	
	if (AIController)
	{
		if (UBlackboardComponent* BB = AIController->GetBlackboardComponent())
		{
			BB->SetValueAsEnum(BBKEY_BOSSDRAGONSTATE, static_cast<uint8>(State));
		}
	}
	
	UWOMEnemyAnimInstance* EnemyAnimInst = Cast<UWOMEnemyAnimInstance>(GetMesh()->GetAnimInstance());
	if (EnemyAnimInst)
	{
		EnemyAnimInst->SetBossDragonState(State);
	}
}

