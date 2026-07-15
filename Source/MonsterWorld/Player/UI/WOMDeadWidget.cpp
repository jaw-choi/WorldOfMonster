// Fill out your copyright notice in the Description page of Project Settings.


#include "Player/UI/WOMDeadWidget.h"

#include "Components/Button.h"
#include "Game/WOMGameInstance.h"
#include "Kismet/GameplayStatics.h"
#include "Player/Character/WOMCharacterBase.h"

UWOMDeadWidget::UWOMDeadWidget(const FObjectInitializer& ObjectInitializer)
	: Super(ObjectInitializer)
{
}

void UWOMDeadWidget::NativeConstruct()
{
	Super::NativeConstruct();
	
	MainMenuButtonBlock = Cast<UButton>(GetWidgetFromName(TEXT("MainMenuButton")));
	ensureAlways(MainMenuButtonBlock);
	
	RespawnButtonBlock = Cast<UButton>(GetWidgetFromName(TEXT("RespawnButton")));
	ensureAlways(RespawnButtonBlock);
	
	if (MainMenuButtonBlock)
	{
		MainMenuButtonBlock->OnClicked.AddDynamic(this, &UWOMDeadWidget::OnMainMenuButtonClicked);
	}
	
	if (RespawnButtonBlock)
	{
		RespawnButtonBlock->OnClicked.AddDynamic(this, &UWOMDeadWidget::OnRespawnButtonClicked);
	}
	
	if (OnWidgetStart)
	{
		PlayAnimation(OnWidgetStart, 0.0f, 1, EUMGSequencePlayMode::Forward, 1.0f);
	}
}

void UWOMDeadWidget::OnMainMenuButtonClicked()
{
	UWOMGameInstance* GameInstance = Cast<UWOMGameInstance>(GetGameInstance());

	if (GameInstance)
	{
		GameInstance->SetRestoreState(EWOMCharacterRestoreState::None);
	}
	
	UGameplayStatics::OpenLevel(GetWorld(), TEXT("LV_WorldOfMonster_MainMenu"));
}

void UWOMDeadWidget::OnRespawnButtonClicked()
{
	AWOMCharacterBase* Character = Cast<AWOMCharacterBase>(GetOwningPlayerPawn());
	if (Character)
	{
		Character->RespawnPlayer();
	}
	
	RemoveFromParent();
}
