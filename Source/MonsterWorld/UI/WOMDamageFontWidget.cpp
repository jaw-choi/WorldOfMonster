// Fill out your copyright notice in the Description page of Project Settings.

#include "UI/WOMDamageFontWidget.h"
#include "Components/TextBlock.h"

void UWOMDamageFontWidget::SetDamageText(float Damage)
{
	if (DamageText)
	{
		DamageText->SetText(FText::AsNumber(FMath::RoundToInt(Damage)));
	}
}
