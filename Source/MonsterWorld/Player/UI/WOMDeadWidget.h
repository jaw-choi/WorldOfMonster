// Fill out your copyright notice in the Description page of Project Settings.

#pragma once

#include "CoreMinimal.h"
#include "Blueprint/UserWidget.h"
#include "WOMDeadWidget.generated.h"

/**
 * 
 */
UCLASS()
class MONSTERWORLD_API UWOMDeadWidget : public UUserWidget
{
	GENERATED_BODY()
	
public:
	// 생성자.
	UWOMDeadWidget(const FObjectInitializer& ObjectInitializer);

protected:
	// AddToViewport 함수 호출 이후에 호출되는 초기화 함수.
	virtual void NativeConstruct() override;

	UPROPERTY()	
	TObjectPtr<class UButton> MainMenuButtonBlock;
	
	UPROPERTY()	
	TObjectPtr<class UButton> RespawnButtonBlock;
	
	UFUNCTION()
	void OnMainMenuButtonClicked();
	
	UFUNCTION()
	void OnRespawnButtonClicked();
	
	// UI 애니메이션
	UPROPERTY(Transient, meta = (BindWidgetAnim))
	TObjectPtr<class UWidgetAnimation> OnWidgetStart;

};
