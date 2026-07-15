// Fill out your copyright notice in the Description page of Project Settings.

#pragma once

#include "CoreMinimal.h"
#include "Blueprint/UserWidget.h"
#include "WOMEndingWidget.generated.h"

/**
 * 
 */
UCLASS()
class MONSTERWORLD_API UWOMEndingWidget : public UUserWidget
{
	GENERATED_BODY()
	
public:
	UWOMEndingWidget(const FObjectInitializer& ObjectInitializer);

protected:
	// UMG가 초기화 될때 호출되는 함수
	virtual void NativeConstruct() override;

	UFUNCTION()
	void OnOnStartAnimationFinished();
	
protected:
	UPROPERTY(Transient, meta = (BindWidgetAnim))
	TObjectPtr<class UWidgetAnimation> OnStart;

};
