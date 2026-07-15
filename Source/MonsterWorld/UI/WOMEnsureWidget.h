// Fill out your copyright notice in the Description page of Project Settings.

#pragma once

#include "CoreMinimal.h"
#include "Blueprint/UserWidget.h"
#include "WOMEnsureWidget.generated.h"

/**
 * 
 */
UCLASS()
class MONSTERWORLD_API UWOMEnsureWidget : public UUserWidget
{
	GENERATED_BODY()
	
public:
	UWOMEnsureWidget(const FObjectInitializer& ObjectInitializer);

	UFUNCTION(BlueprintCallable)
	void SetParentRef(class UWOMMainMenuWidget* InParentRef);
	
	UFUNCTION(BlueprintCallable)
	void BindButtons();
	
protected:
	UPROPERTY(meta = (BindWidget))
	TObjectPtr<class UButton> Btn_Yes;

	UPROPERTY(meta = (BindWidget))
	TObjectPtr<class UButton> Btn_No;

	UPROPERTY()
	TObjectPtr<class UWOMMainMenuWidget> ParentRef;
};
