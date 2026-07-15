// Fill out your copyright notice in the Description page of Project Settings.

#pragma once

#include "CoreMinimal.h"
#include "NPC/WOMNPCBase.h"
#include "WOMNPCQuest.generated.h"

/**
 * 
 */
UCLASS()
class MONSTERWORLD_API AWOMNPCQuest : public AWOMNPCBase
{
	GENERATED_BODY()
	
public:
	AWOMNPCQuest();
	
	
public:
	virtual void Interact(class AWOMCharacterBase* PlayerCharacter) override;
	
	virtual void ToggleInteractionUI(uint32 bShow) override;
	
	virtual void SetHighlightInteractableUI(uint32 bShow) override;
	
	void SetRagDoll();
	
protected:
	UPROPERTY(VisibleAnywhere, BlueprintReadOnly)
	TObjectPtr<class AWOMCharacterBase> PlayerCharacterRef;
};
