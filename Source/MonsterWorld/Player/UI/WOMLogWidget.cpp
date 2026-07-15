// Fill out your copyright notice in the Description page of Project Settings.


#include "Player/UI/WOMLogWidget.h"

#include "Components/TextBlock.h"

UWOMLogWidget::UWOMLogWidget(const FObjectInitializer& ObjectInitializer)
	: Super(ObjectInitializer)
{
}

void UWOMLogWidget::InitializeWidgetData(const FString& LogMessage, const FLinearColor InLogColor)
{
	LogTextMessage = FText::FromString(LogMessage);
	
	LogColor = InLogColor;	
}

void UWOMLogWidget::InitializeWidget()
{
	LogTextBlock->SetText(LogTextMessage);
	LogTextBlock->SetColorAndOpacity(LogColor);
	
	PlayAnimation(AppearAnimation, 0.0f, 1, EUMGSequencePlayMode::Forward, 1.0f);
	
	// 3초 뒤에 자신을 지우는 타이머 설정
	if (GetWorld())
	{
		GetWorld()->GetTimerManager().SetTimer(
			DestroyTimerHandle,          // 사용할 타이머 핸들
			this,                        // 함수를 실행할 객체 (나 자신)
			&UWOMLogWidget::DestroyWidget, // 3초 뒤에 실행할 함수
			3.0f,                        // 지연 시간 (초 단위)
			false                        // 반복 여부 (한 번만 실행하므로 false)
		);
	}
}

void UWOMLogWidget::DestroyWidget()
{
	PlayAnimation(AppearAnimation, 0.0f, 1, EUMGSequencePlayMode::Reverse, 1.0f);

	if (GetWorld())
	{
		GetWorld()->GetTimerManager().SetTimer(
			DestroyTimerHandle,          // 사용할 타이머 핸들
			this,                        // 함수를 실행할 객체 (나 자신)
			&UUserWidget::RemoveFromParent, // 3초 뒤에 실행할 함수
			0.7f,                        // 지연 시간 (초 단위)
			false                        // 반복 여부 (한 번만 실행하므로 false)
		);
	}
}

void UWOMLogWidget::NativeConstruct()
{
	Super::NativeConstruct();
	
	LogTextBlock = Cast<UTextBlock>(GetWidgetFromName(TEXT("LogText")));
	
	ensureAlways(LogTextBlock);
	
	InitializeWidget();
}
