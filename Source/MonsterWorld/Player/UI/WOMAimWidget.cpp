// Fill out your copyright notice in the Description page of Project Settings.


#include "Player/UI/WOMAimWidget.h"

#include "Constraint.h"

UWOMAimWidget::UWOMAimWidget(const FObjectInitializer& ObjectInitializer)
	: Super(ObjectInitializer)
{
	
}

void UWOMAimWidget::NativeConstruct()
{
	Super::NativeConstruct();
	SetVisibility(ESlateVisibility::Hidden);
}

void UWOMAimWidget::UpdateAim(bool bIsAiming)
{
	//UE_LOG(LogTemp,Log,TEXT("UpdateAim00"));
	if (bIsAiming)
	{
		SetVisibility(ESlateVisibility::Visible);
	}
	else
	{
		SetVisibility(ESlateVisibility::Hidden);
	}
	
}
