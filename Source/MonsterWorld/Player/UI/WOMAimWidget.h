// Fill out your copyright notice in the Description page of Project Settings.

#pragma once

#include "CoreMinimal.h"
#include "Blueprint/UserWidget.h"
#include "WOMAimWidget.generated.h"

/**
 * 
 */
UCLASS()
class MONSTERWORLD_API UWOMAimWidget : public UUserWidget
{
	GENERATED_BODY()
public:
	UWOMAimWidget(const FObjectInitializer& ObjectInitializer);
	
protected:
	virtual void NativeConstruct() override;
	
public:	
	void UpdateAim(bool bIsAiming);
};
