// Fill out your copyright notice in the Description page of Project Settings.

#pragma once

#include "CoreMinimal.h"
#include "Blueprint/UserWidget.h"
#include "WOMComboAttackWidget.generated.h"

/**
 * 
 */
UCLASS()
class MONSTERWORLD_API UWOMComboAttackWidget : public UUserWidget
{
	GENERATED_BODY()
	
public:
	UWOMComboAttackWidget(const FObjectInitializer& ObjectInitializer);
	
	void InitializeWidgetData(TSoftObjectPtr<UTexture2D> KeyIcon ,const FString& AttackName);
	
	void DestroyWidget();
	
protected:
	virtual void NativeConstruct() override;
	
protected:
	UPROPERTY()
	TObjectPtr<class UTextBlock> AttackNameBlock;
	
	UPROPERTY()
	TObjectPtr<class UImage> KeyIconBlock;
};
