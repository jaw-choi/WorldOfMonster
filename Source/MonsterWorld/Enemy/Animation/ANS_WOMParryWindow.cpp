#include "Enemy/Animation/ANS_WOMParryWindow.h"
#include "AIController.h"
#include "BehaviorTree/BlackboardComponent.h"
#include "Enemy/AI/WOMAI.h"

void UANS_WOMParryWindow::NotifyBegin(USkeletalMeshComponent* MeshComp, UAnimSequenceBase* Animation,
	float TotalDuration, const FAnimNotifyEventReference& EventReference)
{
	Super::NotifyBegin(MeshComp, Animation, TotalDuration, EventReference);
	SetParryable(MeshComp, true);
}

void UANS_WOMParryWindow::NotifyEnd(USkeletalMeshComponent* MeshComp, UAnimSequenceBase* Animation,
	const FAnimNotifyEventReference& EventReference)
{
	Super::NotifyEnd(MeshComp, Animation, EventReference);
	SetParryable(MeshComp, false);
}

void UANS_WOMParryWindow::SetParryable(USkeletalMeshComponent* MeshComp, bool bParryable)
{
	if (!MeshComp) return;

	APawn* OwnerPawn = Cast<APawn>(MeshComp->GetOwner());
	if (!OwnerPawn) return;

	AAIController* AICtrl = Cast<AAIController>(OwnerPawn->GetController());
	if (!AICtrl) return;

	UBlackboardComponent* BB = AICtrl->GetBlackboardComponent();
	if (!BB) return;

	BB->SetValueAsBool(BBKEY_IS_PARRYABLE, bParryable);
}
