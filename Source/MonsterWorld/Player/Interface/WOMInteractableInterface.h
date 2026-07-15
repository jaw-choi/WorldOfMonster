// Fill out your copyright notice in the Description page of Project Settings.

#pragma once

#include "CoreMinimal.h"
#include "UObject/Interface.h"
#include "WOMInteractableInterface.generated.h"

// This class does not need to be modified.
UINTERFACE(MinimalAPI, BlueprintType)
class UWOMInteractableInterface : public UInterface
{
	GENERATED_BODY()
};

/**
 * 
 */
class MONSTERWORLD_API IWOMInteractableInterface
{
	GENERATED_BODY()

	// Add interface functions to this class. This is the class that will be inherited to implement this interface.
public:
	UFUNCTION()
	virtual void Interact(class AWOMCharacterBase* PlayerCharacter) = 0;
	
	UFUNCTION()
	virtual void ToggleInteractionUI(uint32 bShow) = 0;
	
	UFUNCTION()
	virtual void SetHighlightInteractableUI(uint32 bShow) = 0;
	
public:
	//===
	/** 이 물체를 조사했을 때 다음 목적지가 어디인지 알려줍니다. 길찾기가 필요 없는 물체는 nullptr을 반환합니다. */
	// virtual AActor* GetNavigationTarget() const {return nullptr;}
};
