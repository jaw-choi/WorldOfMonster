// Fill out your copyright notice in the Description page of Project Settings.


#include "UI/WOMSettingRowWidget.h"

#include "AnimNodes/AnimNode_RandomPlayer.h"
#include "Components/TextBlock.h"
#include "Components/Button.h"

void UWOMSettingRowWidget::NativeConstruct()
{
	Super::NativeConstruct();
	
	// 위젯 이름 초기화
	if (Txt_SettingName)
	{
		Txt_SettingName->SetText(SettingName);
	}
	
	// 버튼 이벤트 연결
	if (Btn_Left)
	{
		Btn_Left->OnClicked.AddDynamic(this, &UWOMSettingRowWidget::OnLeftClicked);
	}
	if (Btn_Right)
	{
		Btn_Right->OnClicked.AddDynamic(this, &UWOMSettingRowWidget::OnRightClicked);
	}
	
	// 초기값 텍스트 설정
	UpdateValueText();
}

void UWOMSettingRowWidget::OnLeftClicked()
{
	if (Options.Num() == 0)
	{
		return;
	}
	
	// 인덱스 감소
	CurrentIndex = FMath::Max(0, CurrentIndex - 1);
	UpdateValueText();
}

void UWOMSettingRowWidget::OnRightClicked()
{
	if (Options.Num() == 0)
	{
		return;
	}
	
	// 인덱스 증가
	CurrentIndex = FMath::Min(Options.Num() - 1, CurrentIndex + 1);
	UpdateValueText();
}

void UWOMSettingRowWidget::UpdateValueText()
{
	if (Txt_SettingValue && Options.IsValidIndex(CurrentIndex))
	{
		Txt_SettingValue->SetText(FText::FromString(Options[CurrentIndex]));
	}
}
