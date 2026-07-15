#pragma once

#include "CoreMinimal.h"
#include "BehaviorTree/BTTaskNode.h"
#include "BTTask_PlayHeavyFall.generated.h"

UCLASS()
class MONSTERWORLD_API UBTTask_PlayHeavyFall : public UBTTaskNode
{
	GENERATED_BODY()
public:
	UBTTask_PlayHeavyFall();

protected:
	virtual EBTNodeResult::Type ExecuteTask(
		UBehaviorTreeComponent& OwnerComp, uint8* NodeMemory) override;
};
