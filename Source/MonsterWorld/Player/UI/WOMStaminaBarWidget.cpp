// Fill out your copyright notice in the Description page of Project Settings.


#include "WOMStaminaBarWidget.h"
#include "Components/ProgressBar.h"

UWOMStaminaBarWidget::UWOMStaminaBarWidget(const FObjectInitializer& ObjectInitializer)
	: Super(ObjectInitializer)
{
	// 캐릭터 스탯을 전달 받아야하기 때문에 초기값은 오류를 알 수 있게 음수로 설정
	MaxStamina = -1.0f;
}

void UWOMStaminaBarWidget::UpdateStaminaBar(float NewCurrentStamina)
{
	// 값 검증
	ensureAlways(NewCurrentStamina >= 0.0f);
	
	// 프로그레스 바 위젯이 유효한지 확인
	if (StaminaProgressBar)
	{
		// 퍼센트 계산 후 설정
		StaminaProgressBar->SetPercent(NewCurrentStamina / MaxStamina);
	}
}

void UWOMStaminaBarWidget::NativeConstruct()
{
	Super::NativeConstruct();
	
	// NativeConstruct 가 호출되면 UI에 대한 초기화가 끝났다고 생각할 수 있음
	StaminaProgressBar = Cast<UProgressBar>(GetWidgetFromName(TEXT("PbStaminaBar")));
	
	// 값이 제대로 설정됐는 지 확인
	ensureAlways(StaminaProgressBar);

}
