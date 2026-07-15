// Fill out your copyright notice in the Description page of Project Settings.


#include "Enemy/AI/BossDragon/BTTask_BossDragonAttack.h"

#include "AIController.h"
#include "WOMBossDragonAI.h"
#include "BehaviorTree/BlackboardComponent.h"
#include "Enemy/Character/WOMBossDragon.h"
#include "Enemy/Component/AC_BossDragonAttack.h"

UBTTask_BossDragonAttack::UBTTask_BossDragonAttack()
{
	NodeName = TEXT("Boss Dragon Attack");
	bNotifyTick = true;
}

EBTNodeResult::Type UBTTask_BossDragonAttack::ExecuteTask(UBehaviorTreeComponent& OwnerComp, uint8* NodeMemory)
{
	AAIController* Controller = OwnerComp.GetAIOwner();
	if (!Controller) return EBTNodeResult::Failed;

	AWOMBossDragon* BossDragon = Cast<AWOMBossDragon>(Controller->GetPawn());
	if (!BossDragon || !BossDragon->GetMesh() || !BossDragon->GetMesh()->GetAnimInstance()) return EBTNodeResult::Failed;
	
	CachedBTC = &OwnerComp;
	
	// Get the component for this attack
	FName RandomAttackName = BossDragon->SelectRandomAttack();
	if (RandomAttackName.IsNone()) return EBTNodeResult::Failed;
	
	//set blackboard value
	OwnerComp.GetBlackboardComponent()->SetValueAsName(BBKEY_NEXTATTACKNAME, RandomAttackName);
	BossDragon->PlayAttackMontageByName(RandomAttackName);

	FBossAttackData AttackData = BossDragon->GetCurrentAttackData();
	
	//bind end of montage delegate
	FOnMontageEnded MontageEndDelegate;
	MontageEndDelegate.BindUObject(this, &UBTTask_BossDragonAttack::OnAttackFinished);
	BossDragon->GetMesh()->GetAnimInstance()->Montage_SetEndDelegate(MontageEndDelegate, BossDragon->GetCurrentAttackMontage());
	
	//if is an animation with sections
	if (AttackData.MontageType == EAttackMontageType::Sectioned)
	{
		//control how long boss stays in the loop section
		GetWorld()->GetTimerManager().SetTimer(
			ChargeTimerHandle,
			this,
			&UBTTask_BossDragonAttack::OnChargeComplete,
			AttackData.SectionedAttackEndDelay,
			false);
	}
	
	return EBTNodeResult::InProgress;
}

void UBTTask_BossDragonAttack::TickTask(UBehaviorTreeComponent& OwnerComp, uint8* NodeMemory, float DeltaSeconds)
{
	if (CurrentAttackComponent)
	{
		CurrentAttackComponent->TickAttack(DeltaSeconds);
	}
}

void UBTTask_BossDragonAttack::OnAttackFinished(UAnimMontage* Montage, bool bInterrupted)
{
	GetWorld()->GetTimerManager().ClearTimer(ChargeTimerHandle);
	
	if (!CachedBTC.IsValid()) return;

    UBehaviorTreeComponent* BTC = CachedBTC.Get();
    AAIController* Controller = BTC->GetAIOwner();
    if (!Controller) return;

    AWOMBossDragon* BossDragon = Cast<AWOMBossDragon>(Controller->GetPawn());
    if (BossDragon)
    {
        BossDragon->SetBossDragonState(EBossDragonState::Chase);
        BossDragon->SetMovementState(EMovementState::Walk);
    }

    CachedBTC.Reset();
	
	if (CurrentAttackComponent)
	{
		CurrentAttackComponent->EndAttack();
		CurrentAttackComponent = nullptr;
	}
    FinishLatentTask(*BTC, EBTNodeResult::Succeeded);
}

void UBTTask_BossDragonAttack::OnChargeComplete()
{
	if (!CachedBTC.IsValid()) return;
	
	UBehaviorTreeComponent* BTC = CachedBTC.Get();
	AAIController* Controller = BTC->GetAIOwner();
	if (!Controller) return;
	
	AWOMBossDragon* BossDragon = Cast<AWOMBossDragon>(Controller->GetPawn());
	if (BossDragon)
	{
		BossDragon->GetMesh()->GetAnimInstance()->Montage_JumpToSection(FName("End"), BossDragon->GetCurrentAttackMontage());
	}
}
