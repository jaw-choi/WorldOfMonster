// Fill out your copyright notice in the Description page of Project Settings.


#include "UI/WOMEnsureWidget.h"

#include "Components/Button.h"
#include "UI/WOMMainMenuWidget.h"

UWOMEnsureWidget::UWOMEnsureWidget(const FObjectInitializer& ObjectInitializer)
	: Super(ObjectInitializer)
{
}

void UWOMEnsureWidget::SetParentRef(UWOMMainMenuWidget* InParentRef)
{
	ParentRef = InParentRef;
}

void UWOMEnsureWidget::BindButtons()
{
	if (Btn_Yes)
	{
		Btn_Yes->OnClicked.AddDynamic(ParentRef, &UWOMMainMenuWidget::ResetToDefaultKeyBindings);
		Btn_Yes->OnClicked.AddDynamic(this, &UUserWidget::RemoveFromParent);
	}
	
	if (Btn_No)
	{
		Btn_No->OnClicked.AddDynamic(this, &UUserWidget::RemoveFromParent);
	}
}
