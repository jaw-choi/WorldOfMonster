// Fill out your copyright notice in the Description page of Project Settings.

#include "UI/WOMVolumeSettingWidget.h"
#include "Components/Slider.h"
#include "Components/TextBlock.h"

void UWOMVolumeSettingWidget::NativeConstruct()
{
	Super::NativeConstruct();

	// 설정 이름 초기화
	if (Txt_SettingName)
	{
		Txt_SettingName->SetText(SettingName);
	}

	// 슬라이더 초기값 및 이벤트 바인딩
	if (Slider_Volume)
	{
		Slider_Volume->SetValue(InitialValue);
		Slider_Volume->OnValueChanged.AddDynamic(this, &UWOMVolumeSettingWidget::OnSliderValueChanged);
	}

	// 초기 텍스트 업데이트
	OnSliderValueChanged(InitialValue);
}


void UWOMVolumeSettingWidget::OnSliderValueChanged(float InValue)
{
	Value = InValue;
	
	// 0.0 ~ 1.0 값을 0 ~ 100 퍼센트로 변환
	int32 Percentage = FMath::RoundToInt(Value * 100.0f);
    
	if (Txt_VolumeValue)
	{
		FString ValueString = FString::Printf(TEXT("%d%%"), Percentage);
		Txt_VolumeValue->SetText(FText::FromString(ValueString));
	}

	Slider_Volume->SetValue(Value);
	
	// TODO 해결: 슬라이더 값이 변경될 때마다 델리게이트를 통해 외부로 알림
	OnVolumeChanged.Broadcast(SettingName, Value);
}
