// Fill out your copyright notice in the Description page of Project Settings.

#pragma once

#include "CoreMinimal.h"
#include "Blueprint/UserWidget.h"
#include "WOMDamageFontWidget.generated.h"

UCLASS()
class MONSTERWORLD_API UWOMDamageFontWidget : public UUserWidget
{
	GENERATED_BODY()

public:
	void SetDamageText(float Damage);

	UPROPERTY(BlueprintReadWrite, meta = (BindWidget))
	class UTextBlock* DamageText;
};
