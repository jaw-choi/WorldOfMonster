// Fill out your copyright notice in the Description page of Project Settings.

#pragma once

#include "CoreMinimal.h"
#include "Components/ActorComponent.h"
#include "Player/GameData/WOMCharacterUtil.h"
#include "Player/Item/WOMItemType.h"
#include "InventoryComponent.generated.h"

// 슬롯이 변경되었음을 알리는 델리게이트
DECLARE_MULTICAST_DELEGATE_TwoParams(FOnInventorySlotChangedDelegate, FName /*ItemID*/, int32 /*SlotIndex*/);

UCLASS(ClassGroup=(Custom), meta=(BlueprintSpawnableComponent))
class MONSTERWORLD_API UInventoryComponent : public UActorComponent
{
	GENERATED_BODY()

public:
	// Sets default values for this component's properties
	UInventoryComponent();

	// HUD 위젯이 다 생성되면 설정을 위해 호출할 함수
	void SetupHUDWidget(class UWOMHUDWidget* InHUDWidget);

	// Getter
	FORCEINLINE TArray<FOwnedItemInfo> GetInventorySlots() const { return InventorySlots; }
	FORCEINLINE TArray<FOwnedItemInfo> GetQuickSlots() const { return QuickSlots; }

	// Setter
	FORCEINLINE void SetInventorySlots(TArray<FOwnedItemInfo> NewInventorySlots) { InventorySlots = NewInventorySlots; }
	FORCEINLINE void SetQuickSlots(TArray<FOwnedItemInfo> NewQuickSlots) { QuickSlots = NewQuickSlots; }

	void AddBasicItems();

	void LoadSavedItems(const EWOMCharacterRestoreState& CurState, TArray<FOwnedItemInfo> NewInvenSlots, TArray<FOwnedItemInfo> NewQuickSlots);
	
protected:
	// 컴포넌트가 초기화될 때 호출되는 함수
	virtual void InitializeComponent() override;

	// 메인 인벤토리 배열 (모든 아이템 확인 가능)
	UPROPERTY(VisibleAnywhere, Category = "Inventory")
	TArray<FOwnedItemInfo> InventorySlots;

	// 퀵슬롯 배열 (사용가능한 이이템 모두 보여줌)
	UPROPERTY(VisibleAnywhere, Category = "QuickSlot")
	TArray<FOwnedItemInfo> QuickSlots;

	// 현재 퀵슬롯 위치
	UPROPERTY(VisibleAnywhere, Category = "QuickSlot")
	int32 CurrentQuickSlotIndex = 0;

	UPROPERTY(VisibleAnywhere, Category = "Inventory")
	TMap<FName, int32> BaseItems;
	
public:
	// 특정 아이템을 특정 개수 가지고 있는지 확인하는 함수
	bool HasItem(FName ItemID, int32 Amount);

	// 아이템 획득 함수
	void AddItem(FName ItemID, int32 Amount);

	// 아이템 제거 함수
	void RemoveItem(FName ItemID, int32 Amount);

	// 퀵슬롯 아이템 사용 함수
	bool UseQuickSlot();

	// 퀵슬롯 변경 함수
	void CycleQuickSlot(bool Direction);

	UPROPERTY(VisibleAnywhere, BlueprintReadOnly, Category = "Widget")
	TObjectPtr<class UWOMQuickSlotWidget> QuickSlotWidget;

	// 인벤토리 변경 델리게이트
	FOnInventorySlotChangedDelegate OnInventorySlotChanged;
};
