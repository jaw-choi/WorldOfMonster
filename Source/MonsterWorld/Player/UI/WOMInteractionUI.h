// Fill out your copyright notice in the Description page of Project Settings.

#pragma once

#include "CoreMinimal.h"
#include "Blueprint/UserWidget.h"
#include "WOMInteractionUI.generated.h"

/**
 * 
 */
UCLASS()
class MONSTERWORLD_API UWOMInteractionUI : public UUserWidget
{
	GENERATED_BODY()
	
public:	
	// UserWidget은 기본 생성자가 아닌 FObjectInitializer 를 파라미터로 받는 생성자를 사용함 
	UWOMInteractionUI(const FObjectInitializer& ObjectInitializer);
	
	void SetInteractionText(FText InInteractionText);

	void SetBorderHighlight(bool bShow);
	
protected:
	// 위젯 객체가 메모리에 최초로 생성될 때 1번만 호출되는 함수
	virtual void NativeOnInitialized() override;

	UPROPERTY()
	TObjectPtr<class UTextBlock> InteractionText;
	
	UPROPERTY()
	TObjectPtr<class UTextBlock> InteractionKeyText;

	UPROPERTY()
	TObjectPtr<class UBorder> BGBorder1;

	UPROPERTY()
	TObjectPtr<class UBorder> BGBorder2;

};
