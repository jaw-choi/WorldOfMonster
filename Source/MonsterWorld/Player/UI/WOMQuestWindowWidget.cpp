// Fill out your copyright notice in the Description page of Project Settings.


#include "Player/UI/WOMQuestWindowWidget.h"

#include "Components/TextBlock.h"
#include "GameData/WOMGameSingleton.h"
#include "Player/Character/WOMCharacterBase.h"

UWOMQuestWindowWidget::UWOMQuestWindowWidget(const FObjectInitializer& ObjectInitializer)
	: Super(ObjectInitializer)
{
}

void UWOMQuestWindowWidget::InitalizeWidget(AWOMCharacterBase* PlayerCharacter)
{
	if (!PlayerCharacter)
	{
		UE_LOG(LogTemp, Warning, TEXT("Player is Null"));
		return;
	}
	
	int32 CurrentCompletedQuestNumber = PlayerCharacter->GetCurrentCompletedQuestNumber();
	
	bool isSuccess = UWOMGameSingleton::Get().GetQuestData(CurrentCompletedQuestNumber, CurrentQuestData);
	
	if (!isSuccess)
	{
		UE_LOG(LogTemp, Warning, TEXT("Get Quest Data Failed"));
		return;
	}
	
	QuestTitleText->SetText(FText::FromString(CurrentQuestData.QuestName));
	FString TargetText = CurrentQuestData.QuestTarget + TEXT(" (0 / 1)");
	QuestTargetText->SetText(FText::FromString(TargetText));
}

void UWOMQuestWindowWidget::UpdateQuestProcess()
{
	FString TargetText = CurrentQuestData.QuestTarget + TEXT(" (1 / 1)");
	QuestTargetText->SetText(FText::FromString(TargetText));
}

void UWOMQuestWindowWidget::UpdateQuestSuccess()
{
	FString TargetText = TEXT("(완료) ") + CurrentQuestData.QuestName;
	QuestTitleText->SetText(FText::FromString(TargetText));
}

void UWOMQuestWindowWidget::NativeConstruct()
{
	Super::NativeConstruct();
	
	QuestTitleText = Cast<UTextBlock>(GetWidgetFromName(TEXT("QuestTitle")));
	
	ensureAlways(QuestTitleText);

	QuestTargetText = Cast<UTextBlock>(GetWidgetFromName(TEXT("QuestTarget")));
	
	ensureAlways(QuestTargetText);
}
