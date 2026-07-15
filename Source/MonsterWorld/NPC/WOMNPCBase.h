// Fill out your copyright notice in the Description page of Project Settings.

#pragma once

#include "CoreMinimal.h"
#include "GameFramework/Character.h"
#include "Player/Interface/WOMInteractableInterface.h"
#include "WOMNPCBase.generated.h"

UCLASS()
class MONSTERWORLD_API AWOMNPCBase : public ACharacter, public IWOMInteractableInterface
{
	GENERATED_BODY()

public:
	// Sets default values for this character's properties
	AWOMNPCBase();

protected:
	// Called when the game starts or when spawned
	virtual void BeginPlay() override;
	
	virtual void Interact(class AWOMCharacterBase* PlayerCharacter) override;
	
	virtual void ToggleInteractionUI(uint32 bShow) override;
	
	virtual void SetHighlightInteractableUI(uint32 bShow) override;
	
protected:
	UPROPERTY(VisibleAnywhere, BlueprintReadOnly, Category = "Widget")
	TObjectPtr<class UWidgetComponent> InteractionWidgetComponent;
	
	UPROPERTY(VisibleAnywhere, BlueprintReadOnly, Category = "Widget")
	TObjectPtr<class UWOMInteractionUI> UIWidget;
};
