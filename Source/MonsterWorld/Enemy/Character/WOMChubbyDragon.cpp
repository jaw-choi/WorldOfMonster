// Fill out your copyright notice in the Description page of Project Settings.


#include "Enemy/Character/WOMChubbyDragon.h"

#include "AIController.h"
#include "BehaviorTree/BlackboardComponent.h"
#include "Components/CapsuleComponent.h"
#include "Enemy/AI/WOMAI.h"
#include "Enemy/AI/WOMChubbyDragonAIController.h"
#include "Enemy/Animation/WOMEnemyAnimInstance.h"
#include "GameFramework/CharacterMovementComponent.h"
#include "Perception/AIPerceptionComponent.h"
#include "Perception/AISenseConfig_Sight.h"

AWOMChubbyDragon::AWOMChubbyDragon()
{
	PerceptionComponent = CreateDefaultSubobject<UAIPerceptionComponent>("PerceptionComponent");
	SightConfig = CreateDefaultSubobject<UAISenseConfig_Sight>("SightConfig");
	
	if (SightConfig != nullptr)
	{
		
		SightConfig->SightRadius = GetAIDetectRange();
		SightConfig->LoseSightRadius = GetAIDetectRange() + 500.f;
		SightConfig->PeripheralVisionAngleDegrees = 90.f;
		
		SightConfig->DetectionByAffiliation.bDetectEnemies = true;
		SightConfig->DetectionByAffiliation.bDetectFriendlies = true;
		SightConfig->DetectionByAffiliation.bDetectNeutrals = true;
		
		PerceptionComponent->ConfigureSense(*SightConfig);
		PerceptionComponent->SetDominantSense(SightConfig->GetSenseImplementation());
	}
	
	PerceptionComponent->OnTargetPerceptionUpdated.AddDynamic(this, &AWOMChubbyDragon::OnTargetDetected);
	
	// AIController �래�정.
	AIControllerClass = AWOMChubbyDragonAIController::StaticClass();
	
	
	AutoPossessAI = EAutoPossessAI::PlacedInWorldOrSpawned;
}

void AWOMChubbyDragon::OnTargetDetected(AActor* Actor, FAIStimulus Stimulus)
{
	APawn* TempPawn = Cast<APawn>(Actor);
	if (Stimulus.WasSuccessfullySensed() && AIController && TempPawn && TempPawn->IsPlayerControlled())
	{
		//set target and targetpos
		//UE_LOG(LogTemp, Warning, TEXT("Perception Updated for: %s"), *Actor->GetName());

		ActionState = EActionState::Chase;
		
		AIController->GetBlackboardComponent()->SetValueAsObject(BBKEY_TARGET, Actor);
		AIController->GetBlackboardComponent()->SetValueAsVector(BBKEY_TARGETPOS, Actor->GetActorLocation());
		AIController->GetBlackboardComponent()->SetValueAsEnum(BBKEY_ACTIONSTATE, static_cast<uint8>(EActionState::Chase));
	}
}

void AWOMChubbyDragon::PostInitializeComponents()
{
	Super::PostInitializeComponents();
	
	AnimInstance = Cast<UWOMEnemyAnimInstance>(GetMesh()->GetAnimInstance());
	if (!AnimInstance)
		return;
}

void AWOMChubbyDragon::BeginPlay()
{
	Super::BeginPlay();
	AIController =  Cast<AAIController>(GetController());
	if (!AIController)
	{
		UE_LOG(LogTemp, Warning, TEXT("AIController is null"));
	}

	CurrentHp = MaxHp;
}

void AWOMChubbyDragon::AttackDamageCheck(const float Damage, AActor* DamageCauser)
{
	if (Cast<AWOMChubbyDragon>(DamageCauser)) return;
	HandleDamage(Damage);
}

bool AWOMChubbyDragon::RequestParry(float Damage, AActor* DamageCauser)
{
	return false;
}

void AWOMChubbyDragon::HandleDamage(float Damage)
{
	if (ActionState == EActionState::Death || ActionState == EActionState::Spawning) return;

	CurrentHp = FMath::Max(0.f, CurrentHp - Damage);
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
		SetDead();
	}
}

void AWOMChubbyDragon::Tick(float DeltaSeconds)
{
	Super::Tick(DeltaSeconds);
	
	UpdateState();
}

float AWOMChubbyDragon::GetAIPatrolRadius() const
{
	return 3000.f;
}

float AWOMChubbyDragon::GetAIDetectRange() const
{
	return 2000.f;
}

float AWOMChubbyDragon::GetAIAttackRange() const
{
	return 600.f;
}

float AWOMChubbyDragon::GetAIRotateSpeed() const
{
	return 2.f;
}

void AWOMChubbyDragon::AttackByAI()
{
	ActionState = EActionState::Combat;
	if (AnimInstance && AttackMontage)
	{
		AnimInstance->OnMontageEnded.RemoveDynamic(this, &AWOMChubbyDragon::OnAttackMontageEnded);
		AnimInstance->OnMontageEnded.AddDynamic(this, &AWOMChubbyDragon::OnAttackMontageEnded);
		AnimInstance->Montage_Play(AttackMontage);
	}
}

void AWOMChubbyDragon::UpdateState()
{
	float MovementSpeed = GetVelocity().Length();

	if (!AnimInstance)
		return;
	
	AnimInstance->SetMovementSpeed(MovementSpeed);
	if (MovementSpeed <= 5.f)
	{
		MovementState = EMovementState::Idle;
	}
	else if (MovementSpeed > 5.f && MovementSpeed <= 300.f)
	{
		MovementState = EMovementState::Walk;
	}
	else if (MovementSpeed > 300.f)
	{
		MovementState = EMovementState::Run;
	}
	AnimInstance->SetMovementState(MovementState);
}

void AWOMChubbyDragon::SetAIAttackDelegate(const FAICharacterAttackFinished& InOnAttackFinished)
{
	OnAttackFinished = InOnAttackFinished;
}

void AWOMChubbyDragon::NotifyComboActionEnd()
{
	Super::NotifyComboActionEnd();
	OnAttackFinished.ExecuteIfBound();
}

void AWOMChubbyDragon::OnAttackMontageEnded(UAnimMontage* Montage, bool bInterrupted)
{
	if (Montage == AttackMontage)
	{
		if (AIController)
		{
			AIController->GetBlackboardComponent()->SetValueAsEnum(BBKEY_ACTIONSTATE, static_cast<uint8>(ActionState));
		}
		GetMesh()->GetAnimInstance()->OnMontageEnded.RemoveDynamic(this, &AWOMChubbyDragon::OnAttackMontageEnded);
		NotifyComboActionEnd();
	}
}
