// Fill out your copyright notice in the Description page of Project Settings.


#include "WOMQuickSlotWidget.h"

#include "WOMInventorySlotWidget.h"
#include "Components/CanvasPanel.h"
#include "Components/TextBlock.h"
#include "GameData/WOMGameSingleton.h"
#include "Kismet/GameplayStatics.h"
#include "Player/Item/WOMItemData.h"

UWOMQuickSlotWidget::UWOMQuickSlotWidget(const FObjectInitializer& ObjectInitializer)
	: Super(ObjectInitializer)
{
}

void UWOMQuickSlotWidget::UpdateQuickSlots(TArray<FOwnedItemInfo>& InQuickSlots, int32 CurrentSlotIndex)
{
	// 퀵슬롯에 아이템이 없는 경웅
	if (InQuickSlots.Num() == 0)
	{
		// 위젯 끄기
		SetVisibility(ESlateVisibility::Hidden);
		return;
	}

	// 위젯이 꺼져있었다면
	if (!IsVisible())
	{
		// 위젯 키기
		SetVisibility(ESlateVisibility::Visible);
	}
	
	if (InQuickSlots.Num() >= 3)
	{
		// 좌측 슬롯 인덱스 가져오기
		int32 LeftSlotIndex = CurrentSlotIndex - 1;
		if (LeftSlotIndex < 0)
		{
			LeftSlotIndex = InQuickSlots.Num() - 1;
		}
		// 좌측 슬롯 설정
		LeftSlot->UpdateSlot(InQuickSlots[LeftSlotIndex].ItemID);
		
		// 우측 슬롯 인덱스 가져오기
		int32 RightSlotIndex = CurrentSlotIndex + 1;
		if (RightSlotIndex >= InQuickSlots.Num())
		{
			RightSlotIndex = 0;
		}
		// 우측 슬롯 설정
		RightSlot->UpdateSlot(InQuickSlots[RightSlotIndex].ItemID);
		
		if (InQuickSlots.Num() == 3)
		{
			// 최우측 슬롯도 좌측 슬롯과 똑같이 설정
			FarRightSlot->UpdateSlot(InQuickSlots[LeftSlotIndex].ItemID);

			// 최좌측 슬롯도 우측 슬롯과 똑같이 설정
			FarLeftSlot->UpdateSlot(InQuickSlots[RightSlotIndex].ItemID);
		}
		else
		{
			// 최좌측 슬롯 인덱스 가져오기
			int32 FarLeftSlotIndex = LeftSlotIndex - 1;
			if (FarLeftSlotIndex < 0)
			{
				FarLeftSlotIndex = InQuickSlots.Num() - 1;
			}
			// 최좌측 슬롯 설정
			FarLeftSlot->UpdateSlot(InQuickSlots[FarLeftSlotIndex].ItemID);
		
			// 최우측 슬롯 인덱스 가져오기
			int32 FarRightSlotIndex = RightSlotIndex + 1;
			if (FarRightSlotIndex >= InQuickSlots.Num())
			{
				FarRightSlotIndex = 0;
			}
			// 최우측 슬롯 설정
			FarRightSlot->UpdateSlot(InQuickSlots[FarRightSlotIndex].ItemID);
		}
		
		// 중앙 슬롯 설정
		UpdateCenterSlot(InQuickSlots[CurrentSlotIndex]);
	}
	// 퀵슬롯에 아이템이 2가지 남은 경우 
	else if (InQuickSlots.Num() == 2)
	{
		int32 NonCenterSlotIndex = 1 - CurrentSlotIndex;
		LeftSlot->UpdateSlot(InQuickSlots[NonCenterSlotIndex].ItemID);
		RightSlot->UpdateSlot(InQuickSlots[NonCenterSlotIndex].ItemID);

		FarLeftSlot->UpdateSlot(InQuickSlots[CurrentSlotIndex].ItemID);
		FarRightSlot->UpdateSlot(InQuickSlots[CurrentSlotIndex].ItemID);
		
		// 중앙 슬롯 설정
		UpdateCenterSlot(InQuickSlots[CurrentSlotIndex]);
	}
	else if (InQuickSlots.Num() == 1)
	{
		FarLeftSlot->UpdateSlot(InQuickSlots[CurrentSlotIndex].ItemID);
		FarRightSlot->UpdateSlot(InQuickSlots[CurrentSlotIndex].ItemID);
		
		LeftSlot->UpdateSlot(InQuickSlots[CurrentSlotIndex].ItemID);
		RightSlot->UpdateSlot(InQuickSlots[CurrentSlotIndex].ItemID);
		
		UpdateCenterSlot(InQuickSlots[CurrentSlotIndex]);
	}
}

bool UWOMQuickSlotWidget::CanChangeQuickSlot()
{
	// 애니메이션이 재생하지 않아야 True
	// 슬롯이 변하는 중이거나 / 아이템 사용 중이라면 False
	return !(IsAnimationPlaying(OnSlotCycleRight) || 
		IsAnimationPlaying(OnSlotCycleLeft) || 
		IsAnimationPlaying(OnItemUse));
}

void UWOMQuickSlotWidget::ChangeSlotRequested(bool CycleDirection, TArray<FOwnedItemInfo>& InQuickSlots,
                                              int32 CurrentSlotIndex)
{
	if (InQuickSlots.Num() == 0)
	{
		return;
	}
	
	if (CycleDirection)
	{
		PlayAnimation(OnSlotCycleLeft, 0.0f, 1, EUMGSequencePlayMode::Forward, 1.0f, true);
	}
	else
	{
		PlayAnimation(OnSlotCycleRight, 0.0f, 1, EUMGSequencePlayMode::Forward, 1.0f, true);
	}
	
	if (ItemCycleSoundAsset || GetWorld())
	{
		USoundBase* SoundAsset = UWOMGameSingleton::Get().GetOrLoadObject<USoundBase>(
			FName(ItemCycleSoundAsset.ToSoftObjectPath().GetAssetPathString()));

		if (SoundAsset)
		{
			UGameplayStatics::PlaySound2D(GetWorld(), SoundAsset);
		}
	}
	
	CachedCurrentQuickSlotIndex = CurrentSlotIndex;
	CachedQuickSlots = &InQuickSlots;
}

void UWOMQuickSlotWidget::PlayItemUseAnimation()
{
	PlayAnimation(OnItemUse, 0.0f, 1, EUMGSequencePlayMode::Forward, 1.0f);
	
	if (ItemUseSoundAsset || GetWorld())
	{
		USoundBase* SoundAsset = UWOMGameSingleton::Get().GetOrLoadObject<USoundBase>(
			FName(ItemUseSoundAsset.ToSoftObjectPath().GetAssetPathString()));

		if (SoundAsset)
		{
			UGameplayStatics::PlaySound2D(GetWorld(), SoundAsset);
		}
	}
}

void UWOMQuickSlotWidget::UpdateCenterSlot(FOwnedItemInfo& CenterItemSlot)
{
	// 중앙 슬롯 설정
	FName CenterItemID = CenterItemSlot.ItemID;
	CenterSlot->UpdateSlot(CenterItemID);

	// 중앙 슬롯의 아이템 갯수 설정
	ItemCount->SetText(FText::AsNumber(CenterItemSlot.ItemCount));

	// 중앙 슬롯의 아이템 이름 설정
	FWOMItemData CenterItemData = UWOMGameSingleton::Get().GetItemData(CenterItemID);
	ItemName->SetText(CenterItemData.ItemName);
}

void UWOMQuickSlotWidget::OnSlotChangeAnimationEnd()
{
	// 애니메이션으로 이동한 슬롯 이미지 업데이트
	UpdateQuickSlots(*CachedQuickSlots, CachedCurrentQuickSlotIndex);
}

void UWOMQuickSlotWidget::NativeConstruct()
{
	Super::NativeConstruct();

	// NativeConstruct 가 호출되면 UI에 대한 초기화가 끝났다고 생각할 수 있음
	CenterSlot = Cast<UWOMInventorySlotWidget>(GetWidgetFromName(TEXT("Slot_Center")));

	// 값이 제대로 설정됐는 지 확인
	ensureAlways(CenterSlot);

	LeftSlot = Cast<UWOMInventorySlotWidget>(GetWidgetFromName(TEXT("Slot_Left1")));
	ensureAlways(LeftSlot);

	RightSlot = Cast<UWOMInventorySlotWidget>(GetWidgetFromName(TEXT("Slot_Right1")));
	ensureAlways(RightSlot);
	
	FarLeftSlot = Cast<UWOMInventorySlotWidget>(GetWidgetFromName(TEXT("Slot_Left2")));
	ensureAlways(FarLeftSlot);
	
	FarRightSlot = Cast<UWOMInventorySlotWidget>(GetWidgetFromName(TEXT("Slot_Right2")));
	ensureAlways(FarRightSlot);

	ItemCount = Cast<UTextBlock>(GetWidgetFromName(TEXT("ItemCountText")));
	ensureAlways(ItemCount);

	ItemName = Cast<UTextBlock>(GetWidgetFromName(TEXT("ItemNameText")));
	ensureAlways(ItemName);

	SlotContainerCanvas = Cast<UCanvasPanel>(GetWidgetFromName(TEXT("SlotContainer")));
	ensureAlways(SlotContainerCanvas);
	
	if (OnSlotCycleRight)
	{
		FWidgetAnimationDynamicEvent EndEvent;
		EndEvent.BindDynamic(this, &UWOMQuickSlotWidget::OnSlotChangeAnimationEnd);
		BindToAnimationFinished(OnSlotCycleRight, EndEvent);
	}
	
	if (OnSlotCycleLeft)
	{
		FWidgetAnimationDynamicEvent EndEvent;
		EndEvent.BindDynamic(this, &UWOMQuickSlotWidget::OnSlotChangeAnimationEnd);
		BindToAnimationFinished(OnSlotCycleLeft, EndEvent);
	}
}
