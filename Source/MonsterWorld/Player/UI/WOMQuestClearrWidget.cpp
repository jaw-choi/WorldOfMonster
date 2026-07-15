// Fill out your copyright notice in the Description page of Project Settings.


#include "Player/UI/WOMQuestClearrWidget.h"

#include "Components/Button.h"
#include "Components/TextBlock.h"
#include "Components/Image.h"
#include "Player/Character/WOMCharacterBase.h"
#include "Player/Character/WOMPlayerController.h"
#include "Player/GameData/WOMQuestData.h"
#include "GameData/WOMGameSingleton.h"
#include "Player/Inventory/InventoryComponent.h"

UWOMQuestClearrWidget::UWOMQuestClearrWidget(const FObjectInitializer& ObjectInitializer)
	:Super(ObjectInitializer)
{
	SetIsFocusable(true);
}

void UWOMQuestClearrWidget::QuestOpen(class AWOMCharacterBase* PlayerCharacter)
{
	if (!PlayerCharacter)
	{
		UE_LOG(LogTemp, Warning, TEXT("Player is Null"));
		return;
	}
	
	AWOMPlayerController* PC = Cast<AWOMPlayerController>(GetOwningPlayer());
	if (!PC)
	{
		UE_LOG(LogTemp, Warning, TEXT("Player Controller is Null"));
		return;
	}
	
	//뷰포트에 띄우기
	AddToViewport();
	
	// 입력모드를 UI전용으로 전환하고 마우스 커서 활성화
	FInputModeUIOnly InputMode;
	InputMode.SetWidgetToFocus(TakeWidget());	//이 위젯에 포커스 맞춤
	InputMode.SetLockMouseToViewportBehavior(EMouseLockMode::DoNotLock);
	
	PC->SetInputMode(InputMode);
	PC->bShowMouseCursor = true;
	
	InitializeWidgetSetting(PlayerCharacter);
}

void UWOMQuestClearrWidget::QuestClose()
{
	AWOMPlayerController* PC = Cast<AWOMPlayerController>(GetOwningPlayer());
	if (!PC)
	{
		UE_LOG(LogTemp, Warning, TEXT("Player Controller is Null"));
		return;
	};

	// 일시정지 해제
	PC->SetPause(false);

	// 입력 모드를 다시 게임 전용으로 변환하고 마우스 커서 숨기기
	FInputModeGameOnly InputMode;
	PC->SetInputMode(InputMode);
	PC->bShowMouseCursor = false;
	
	PC->QuestProcessOff();
	
	PlayerCharacterRef->SetCurrentCompletedQuestNumber(PlayerCharacterRef->GetCurrentCompletedQuestNumber() + 1);
	
	//마지막 퀘스트 예외 처리
	if (PlayerCharacterRef->GetCurrentCompletedQuestNumber() >= 5)
	{
		PlayerCharacterRef->SetQuestState(EQuestState::InProgress);
	}
	
	else
	{
		PlayerCharacterRef->SetQuestState(EQuestState::NotStarted);	
	}
	
	UInventoryComponent* Inventory = PlayerCharacterRef->GetInventory();
	if (!Inventory)
	{
		UE_LOG(LogTemp, Warning, TEXT("Inventory is Null"));
		return;
	}
	
	
	Inventory->AddItem(CachedQuestData.ItemIndex, CachedQuestData.ItemCount);
	
	// 화면에서 제거
	RemoveFromParent();
}

void UWOMQuestClearrWidget::NativeConstruct()
{
	Super::NativeConstruct();
	
	QuestNameBlock = Cast<UTextBlock>(GetWidgetFromName(TEXT("QuestName")));
	ensureAlways(QuestNameBlock);
	
	QuestDescriptionBlock = Cast<UTextBlock>(GetWidgetFromName(TEXT("QuestDescription")));
	ensureAlways(QuestDescriptionBlock);
	
	AcceptButtonBlock = Cast<UButton>(GetWidgetFromName(TEXT("ReceiveButton")));
	ensureAlways(AcceptButtonBlock);
	
	QuestRewardIndexBlock = Cast<UTextBlock>(GetWidgetFromName(TEXT("RewardIndex")));
	ensureAlways(QuestRewardIndexBlock);
	
	QuestRewardCountBlock = Cast<UTextBlock>(GetWidgetFromName(TEXT("RewardCount")));
	ensureAlways(QuestRewardCountBlock);
	
	QuestRewardImageBlock = Cast<UImage>(GetWidgetFromName(TEXT("RewardImage")));
	
	AcceptButtonBlock->OnClicked.RemoveDynamic(this, &UWOMQuestClearrWidget::QuestClose);
	AcceptButtonBlock->OnClicked.AddDynamic(this, &UWOMQuestClearrWidget::QuestClose);
}

void UWOMQuestClearrWidget::InitializeWidgetSetting(class AWOMCharacterBase* PlayerCharacter)
{
	if (!PlayerCharacter)
	{
		UE_LOG(LogTemp, Warning, TEXT("Player is Null"));
		return;
	}
	
	PlayerCharacterRef = PlayerCharacter;
	int32 CurrentCompletedQuestNumber = PlayerCharacter->GetCurrentCompletedQuestNumber();
	
	
	
	bool isSuccess = UWOMGameSingleton::Get().GetQuestData(CurrentCompletedQuestNumber, CachedQuestData);
	
	if (!isSuccess)
	{
		UE_LOG(LogTemp, Warning, TEXT("Get Quest Data Failed"));
		return;
	}
	
	QuestNameBlock->SetText(FText::FromString(CachedQuestData.QuestName));
	
	FString DescriptionText = CachedQuestData.QuestDescription;
	FString ParsedString = DescriptionText.Replace(TEXT("\\n"), TEXT("\n"));

	QuestDescriptionBlock->SetText(FText::FromString(ParsedString));
	
	FWOMItemData ItemData = UWOMGameSingleton::Get().GetItemData(CachedQuestData.ItemIndex);
	QuestRewardIndexBlock->SetText(ItemData.ItemName);
	
	QuestRewardCountBlock->SetText(FText::AsNumber(CachedQuestData.ItemCount));
	QuestRewardImageBlock->SetBrushFromSoftTexture(ItemData.ItemIcon);
}
