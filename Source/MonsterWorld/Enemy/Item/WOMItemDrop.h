// Fill out your copyright notice in the Description page of Project Settings.

#pragma once

#include "CoreMinimal.h"
#include "GameFramework/Actor.h"
#include "Player/Item/WOMItemType.h"
#include "Player/Interface/WOMInteractableInterface.h"
#include "WOMItemDrop.generated.h"

UCLASS()
class MONSTERWORLD_API AWOMItemDrop 
	: public AActor, public IWOMInteractableInterface
{
	GENERATED_BODY()
	
public:	
	// Sets default values for this actor's properties
	AWOMItemDrop();

	virtual void Interact(class AWOMCharacterBase* PlayerCharacter) override;

	virtual void ToggleInteractionUI(uint32 bShow) override;
	
	virtual void SetHighlightInteractableUI(uint32 bShow) override;
	
	void SetOwnedItemInfo(const FName InItemID, const int32 InItemCount);
	
protected:
	virtual void BeginPlay() override;
		
protected:
	UPROPERTY(VisibleAnywhere, BlueprintReadOnly, Category = "Trigger")
	TObjectPtr<class USphereComponent> Trigger;
	
	UPROPERTY(VisibleAnywhere, BlueprintReadOnly, Category = "VFX")
	TObjectPtr<class UNiagaraComponent> DropEffect;
	
	UPROPERTY(VisibleAnywhere, BlueprintReadOnly, Category = "Widget")
	TObjectPtr<class UWidgetComponent> InteractionWidgetComponent;
	
	UPROPERTY(VisibleAnywhere, BlueprintReadOnly, Category = "Widget")
	TObjectPtr<class UWOMInteractionUI> UIWidget;
	
protected:
	UPROPERTY(VisibleAnywhere, BlueprintReadOnly, Category = "Item")
	FOwnedItemInfo ItemInfo; 
};
