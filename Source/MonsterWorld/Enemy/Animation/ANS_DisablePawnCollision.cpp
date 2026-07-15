#include "Enemy/Animation/ANS_DisablePawnCollision.h"
#include "Enemy/Character/WOMEnemyBase.h"

void UANS_DisablePawnCollision::NotifyBegin(USkeletalMeshComponent* MeshComp, UAnimSequenceBase* Animation,
	float TotalDuration, const FAnimNotifyEventReference& EventReference)
{
	Super::NotifyBegin(MeshComp, Animation, TotalDuration, EventReference);
	SetPawnCollision(MeshComp, false);
}

void UANS_DisablePawnCollision::NotifyEnd(USkeletalMeshComponent* MeshComp, UAnimSequenceBase* Animation,
	const FAnimNotifyEventReference& EventReference)
{
	Super::NotifyEnd(MeshComp, Animation, EventReference);
	SetPawnCollision(MeshComp, true);
}

void UANS_DisablePawnCollision::SetPawnCollision(USkeletalMeshComponent* MeshComp, bool bEnable)
{
	if (!MeshComp) return;

	if (bEnable)
	{
		AWOMEnemyBase* Owner = Cast<AWOMEnemyBase>(MeshComp->GetOwner());
		if (Owner && Owner->GetActionState() == EActionState::Death) return;

		MeshComp->SetCollisionProfileName(OriginalProfileName);
	}
	else
	{
		MeshComp->SetCollisionResponseToAllChannels(ECR_Overlap);
	}
}
