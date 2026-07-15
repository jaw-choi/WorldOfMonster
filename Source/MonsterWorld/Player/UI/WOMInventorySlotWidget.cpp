// Fill out your copyright notice in the Description page of Project Settings.


#include "Player/UI/WOMInventorySlotWidget.h"

#include "Components/Image.h"
#include "GameData/WOMGameSingleton.h"
#include "Player/Item/WOMItemData.h"

UWOMInventorySlotWidget::UWOMInventorySlotWidget(const FObjectInitializer& ObjectInitializer)
	: Super(ObjectInitializer)
{
}

void UWOMInventorySlotWidget::UpdateSlot(FName ItemID)
{
	// 싱글톤을 통해 데이터 로드
	FWOMItemData ItemData = UWOMGameSingleton::Get().GetItemData(ItemID);
	
	if (!ItemIconImage)
	{
		UE_LOG(LogTemp, Warning, TEXT("ItemIconImage is Null"));
		return;
	}
	
	if (ItemID.IsNone())
	{
		// Name_None이 들어오면 슬롯 끄기
		SetVisibility(ESlateVisibility::Hidden);
		return;
	}
	
	SetVisibility(ESlateVisibility::Visible);
	ItemIconImage->SetBrushFromSoftTexture(ItemData.ItemIcon);
}

void UWOMInventorySlotWidget::NativeConstruct()
{
	Super::NativeConstruct();
	
	// NativeConstruct 가 호출되면 UI에 대한 초기화가 끝났다고 생각할 수 있음
	ItemIconImage = Cast<UImage>(GetWidgetFromName(TEXT("ItemIcon")));
	
	// 값이 제대로 설정됐는 지 확인
	ensureAlways(ItemIconImage);

}
