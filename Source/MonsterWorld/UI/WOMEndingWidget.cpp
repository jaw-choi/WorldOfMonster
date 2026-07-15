// Fill out your copyright notice in the Description page of Project Settings.


#include "UI/WOMEndingWidget.h"

#include "Game/WOMGameInstance.h"
#include "Kismet/GameplayStatics.h"

UWOMEndingWidget::UWOMEndingWidget(const FObjectInitializer& ObjectInitializer)
	: Super(ObjectInitializer)
{
}

void UWOMEndingWidget::NativeConstruct()
{
	Super::NativeConstruct();
	
	if (OnStart)
	{
		// 1. 혹시 모를 기존 바인딩을 깨끗하게 청소 (크래시 및 무한루프 예방)
		UnbindAllFromAnimationFinished(OnStart);

		// 2. 델리게이트 생성 및 함수 연결
		FWidgetAnimationDynamicEvent AnimFinishedDelegate;
		AnimFinishedDelegate.BindDynamic(this, &UWOMEndingWidget::OnOnStartAnimationFinished);

		// 3. 애니메이션 종료 이벤트에 바인딩
		BindToAnimationFinished(OnStart, AnimFinishedDelegate);
		PlayAnimation(OnStart, 0.0f, 1, EUMGSequencePlayMode::Forward, 1.0f, false);
	}
	
	UWOMGameInstance* GameInstance = Cast<UWOMGameInstance>(GetGameInstance());
	if (GameInstance)
	{
		GameInstance->PlayEndingBGM();
	}
}

void UWOMEndingWidget::OnOnStartAnimationFinished()
{
	UWOMGameInstance* GameInstance = Cast<UWOMGameInstance>(GetGameInstance());

	if (GameInstance)
	{
		GameInstance->SetRestoreState(EWOMCharacterRestoreState::None);
		GameInstance->StopBGM();
	}
	
	UGameplayStatics::OpenLevel(GetWorld(), TEXT("LV_WorldOfMonster_MainMenu"));
}
