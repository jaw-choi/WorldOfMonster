// Fill out your copyright notice in the Description page of Project Settings.

#pragma once

#include "CoreMinimal.h"
#include "Blueprint/UserWidget.h"
#include "Player/GameData/WOMTutorialData.h"
#include "WOMTutorialWidget.generated.h"

/**
 * 
 */
UCLASS()
class MONSTERWORLD_API UWOMTutorialWidget : public UUserWidget
{
	GENERATED_BODY()
	
public:
	UWOMTutorialWidget(const FObjectInitializer& ObjectInitializer);
	
	void TutorialOpen(int32 TutorialIndex);
	
	UFUNCTION()
	void TutorialClose();
	
protected:
	virtual void NativeConstruct() override;
	
	void initializeWidgetSetting(int32 TutorialIndex);
	
protected:
	// UPROPERTY(VisibleAnywhere, BlueprintReadOnly)
	// TObjectPtr<class AWOMCharacterBase> PlayerCharacterRef;
	
	UPROPERTY(VisibleAnywhere, BlueprintReadOnly)
	TObjectPtr<class UTextBlock> TutorialIndexBlock;
	
	UPROPERTY(VisibleAnywhere, BlueprintReadOnly)
	TObjectPtr<class UTextBlock> TutorialNameBlock;
	
	UPROPERTY(VisibleAnywhere, BlueprintReadOnly)
	TObjectPtr<class UTextBlock> TutorialContentBlock;
	
	UPROPERTY(VisibleAnywhere, BlueprintReadOnly)
	TObjectPtr<class UImage> TutorialImageBlock;
	
	UPROPERTY(VisibleAnywhere, BlueprintReadOnly)
	TObjectPtr<class UButton> OKButtonBlock;
	
	UPROPERTY()
	FWOMTutorialData CachedTutorialData;
};	
