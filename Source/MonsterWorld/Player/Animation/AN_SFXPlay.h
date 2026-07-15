// Fill out your copyright notice in the Description page of Project Settings.

#pragma once

#include "CoreMinimal.h"
#include "Animation/AnimNotifies/AnimNotify.h"
#include "AN_SFXPlay.generated.h"

/**
 * 
 */
UCLASS()
class MONSTERWORLD_API UAN_SFXPlay : public UAnimNotify
{
	GENERATED_BODY()
	
public:
	virtual void Notify(
		USkeletalMeshComponent* MeshComp,
		UAnimSequenceBase* Animation,
		const FAnimNotifyEventReference& EventReference) override;
	
protected:
	UPROPERTY(EditAnywhere, BlueprintReadWrite, Category="SFX")
	TSoftObjectPtr<class USoundBase> SoundAsset;

	UPROPERTY(EditAnywhere, Category = "SFX")
	FName SocketName;
};
