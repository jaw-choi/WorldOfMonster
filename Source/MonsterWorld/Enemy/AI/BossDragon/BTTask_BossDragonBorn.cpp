// Fill out your copyright notice in the Description page of Project Settings.


#include "Enemy/AI/BossDragon/BTTask_BossDragonBorn.h"

#include "AIController.h"
#include "WOMBossDragonAI.h"
#include "BehaviorTree/BlackboardComponent.h"
#include "Enemy/Character/WOMBossDragon.h"
#include "Kismet/GameplayStatics.h"

EBTNodeResult::Type UBTTask_BossDragonBorn::ExecuteTask(UBehaviorTreeComponent& OwnerComp, uint8* NodeMemory)
{
	AAIController* Controller = OwnerComp.GetAIOwner();
	if (!Controller) return EBTNodeResult::Failed;

	AWOMBossDragon* BossDragon = Cast<AWOMBossDragon>(Controller->GetPawn());
	if (BossDragon && BossDragon->GetAnimInstance())
	{
		CachedBTC = &OwnerComp;

		BossDragon->PlayBornMontage();

		// Bind directly to the montage end
		FOnMontageEnded MontageEndDelegate;
		MontageEndDelegate.BindUObject(this, &UBTTask_BossDragonBorn::OnBornMontageEnd);
		BossDragon->GetAnimInstance()->Montage_SetEndDelegate(MontageEndDelegate, BossDragon->GetBornAnimMontage());

		return EBTNodeResult::InProgress;
	}

	return EBTNodeResult::Failed;
}

void UBTTask_BossDragonBorn::OnBornMontageEnd(UAnimMontage* Montage, bool bInterrupted)
{
	if (!CachedBTC.IsValid()) return;

	UBehaviorTreeComponent* BTC = CachedBTC.Get();
	AAIController* Controller = BTC->GetAIOwner();
	if (!Controller) return;

	AWOMBossDragon* BossDragon = Cast<AWOMBossDragon>(Controller->GetPawn());
	if (BossDragon)
	{
		// State changes moved here from AWOMBossDragon::OnBornMontageEnd
		UBlackboardComponent* BB = Controller->GetBlackboardComponent();
		APawn* PlayerPawn = UGameplayStatics::GetPlayerPawn(BossDragon->GetWorld(), 0);
		if (BB && PlayerPawn)
		{
			BB->SetValueAsObject(BBKEY_TARGETPLAYER, PlayerPawn);
			BossDragon->OnPlayerPossess(PlayerPawn);
		}
		BossDragon->SetBossDragonState(EBossDragonState::Chase);
		BossDragon->SetMovementState(EMovementState::Walk);
	}

	CachedBTC.Reset();
	FinishLatentTask(*BTC, EBTNodeResult::Succeeded);
}