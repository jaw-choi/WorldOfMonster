// Fill out your copyright notice in the Description page of Project Settings.

#pragma once

#include "CoreMinimal.h"
#include "Blueprint/UserWidget.h"
#include "WOMLogWidget.generated.h"

/**
 * 
 */
UCLASS()
class MONSTERWORLD_API UWOMLogWidget : public UUserWidget
{
	GENERATED_BODY()
	
	
public:
	// UserWidget은 기본 생성자가 아닌 FObjectInitializer 를 파라미터로 받는 생성자를 사용함 
	UWOMLogWidget(const FObjectInitializer& ObjectInitializer);

	void InitializeWidgetData(const FString& LogMessage, const FLinearColor InLogColor = FLinearColor::White);
	
	void InitializeWidget();
	
	UFUNCTION()
	void DestroyWidget();
	
protected:
	// UMG 가 초기화될 때 호출되는 함수
	virtual void NativeConstruct() override;
	
protected:
	
	UPROPERTY()
	TObjectPtr<class UTextBlock> LogTextBlock;
	
	UPROPERTY(Transient, meta = (BindWidgetAnim))
	TObjectPtr<class UWidgetAnimation> AppearAnimation;
	
	// 타이머를 기억해둘 핸들 변수
	FTimerHandle DestroyTimerHandle;
	
	FText LogTextMessage;
	
	FLinearColor LogColor;
};
