// Fill out your copyright notice in the Description page of Project Settings.

#include "UI/WOMDamageFont.h"
#include "UI/WOMDamageFontWidget.h"
#include "Components/WidgetComponent.h"

AWOMDamageFont::AWOMDamageFont()
{
	PrimaryActorTick.bCanEverTick = true;

	WidgetComp = CreateDefaultSubobject<UWidgetComponent>(TEXT("WidgetComp"));
	RootComponent = WidgetComp;
	WidgetComp->SetWidgetSpace(EWidgetSpace::Screen);
	WidgetComp->SetDrawSize(FVector2D(120.f, 60.f));
}

void AWOMDamageFont::Tick(float DeltaTime)
{
	Super::Tick(DeltaTime);

	AddActorWorldOffset(FVector(0.f, 0.f, FloatSpeed * DeltaTime));

	// 투명도 조절 로직 추가
	if (WidgetComp) // 위젯 컴포넌트 변수 이름에 맞게 수정하세요
	{
		// 남은 수명 비율 계산 (1.0에서 0.0으로 감소)
		float AlphaRatio = 1.0f - (ElapsedTime / LifeTime);

		// 위젯 컴포넌트 안에 있는 실제 유저 위젯 객체를 가져옵니다.
		if (UUserWidget* UserWidget = WidgetComp->GetUserWidgetObject())
		{
			// SetColorAndOpacity 괄호 안에 FLinearColor를 넣어줍니다. 
			// 흰색(1,1,1)을 유지하면서 알파값만 비율에 맞춰 줄여줍니다.
			UserWidget->SetColorAndOpacity(FLinearColor(1.f, 1.f, 1.f, AlphaRatio));
		}
	}
	
	ElapsedTime += DeltaTime;
	if (ElapsedTime >= LifeTime)
	{
		Destroy();
	}
}

void AWOMDamageFont::Init(float Damage)
{
	UWOMDamageFontWidget* Widget = Cast<UWOMDamageFontWidget>(WidgetComp->GetUserWidgetObject());
	if (Widget)
	{
		Widget->SetDamageText(Damage);
		UE_LOG(LogTemp, Log, TEXT("[DamageFont] Init 성공 - Damage=%.1f, Widget=%s"), Damage, *Widget->GetName());
	}
	else
	{
		UE_LOG(LogTemp, Warning, TEXT("[DamageFont] Init 실패 - Widget 없음 (BP에서 Widget Class 지정 확인)"));
	}
}
