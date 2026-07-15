#pragma once

#include "CoreMinimal.h"
#include "Animation/AnimNotifies/AnimNotifyState.h"
#include "ANS_DisablePawnCollision.generated.h"

UCLASS()
class MONSTERWORLD_API UANS_DisablePawnCollision : public UAnimNotifyState
{
	GENERATED_BODY()

public:
	virtual void NotifyBegin(USkeletalMeshComponent* MeshComp, UAnimSequenceBase* Animation,
		float TotalDuration, const FAnimNotifyEventReference& EventReference) override;

	virtual void NotifyEnd(USkeletalMeshComponent* MeshComp, UAnimSequenceBase* Animation,
		const FAnimNotifyEventReference& EventReference) override;

	UPROPERTY(EditAnywhere, Category = "Collision")
	FName OriginalProfileName = TEXT("CharacterMesh");

private:
	void SetPawnCollision(USkeletalMeshComponent* MeshComp, bool bEnable);
};
