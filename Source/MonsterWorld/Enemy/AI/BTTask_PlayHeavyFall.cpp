#include "Enemy/AI/BTTask_PlayHeavyFall.h"
#include "Enemy/Interface/WOMEnemyAIInterface.h"
#include "BehaviorTree/BlackboardComponent.h"
#include "Enemy/AI/WOMAI.h"
#include "AIController.h"

UBTTask_PlayHeavyFall::UBTTask_PlayHeavyFall()
{
	NodeName = TEXT("PlayHeavyFall");
}

EBTNodeResult::Type UBTTask_PlayHeavyFall::ExecuteTask(
	UBehaviorTreeComponent& OwnerComp, uint8* NodeMemory)
{
	Super::ExecuteTask(OwnerComp, NodeMemory);

	IWOMEnemyAIInterface* AIPawn = Cast<IWOMEnemyAIInterface>(OwnerComp.GetAIOwner()->GetPawn());
	if (!AIPawn) return EBTNodeResult::Failed;

	FAICharacterAttackFinished OnFinished;
	OnFinished.BindLambda([this, &OwnerComp]()
	{
		OwnerComp.GetBlackboardComponent()->SetValueAsBool(BBKEY_IS_PARRIED, false);
		FinishLatentTask(OwnerComp, EBTNodeResult::Succeeded);
	});

	AIPawn->PlayHeavyFallByAI(OnFinished);
	return EBTNodeResult::InProgress;
}
