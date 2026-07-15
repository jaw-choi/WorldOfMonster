// Fill out your copyright notice in the Description page of Project Settings.

#pragma once

#include "CoreMinimal.h"
#include "Blueprint/UserWidget.h"
#include "Player/Item/WOMItemType.h"
#include "WOMQuickSlotWidget.generated.h"

/**
 * 
 */
UCLASS()
class MONSTERWORLD_API UWOMQuickSlotWidget : public UUserWidget
{
	GENERATED_BODY()

public:
	// UserWidget은 기본 생성자가 아닌 FObjectInitializer 를 파라미터로 받는 생성자를 사용함 
	UWOMQuickSlotWidget(const FObjectInitializer& ObjectInitializer);

	// HUD가 함수를 호출해서 데이터를 넘겨줌
	void UpdateQuickSlots(TArray<FOwnedItemInfo>& InQuickSlots, int32 CurrentSlotIndex);

	// 현재 퀵슬롯 애니메이션이 재생 중인지 확인하는 함수
	bool CanChangeQuickSlot();
	
	void ChangeSlotRequested(bool CycleDirection, TArray<FOwnedItemInfo>& InQuickSlots, int32 CurrentSlotIndex);

	void PlayItemUseAnimation();

protected:
	// UMG 가 초기화될 때 호출되는 함수
	virtual void NativeConstruct() override;

	void UpdateCenterSlot(FOwnedItemInfo& CenterItemSlot);
	
	UFUNCTION()
	void OnSlotChangeAnimationEnd();

protected:
	UPROPERTY()
	TObjectPtr<class UWOMInventorySlotWidget> CenterSlot;

	UPROPERTY()
	TObjectPtr<class UWOMInventorySlotWidget> LeftSlot;

	UPROPERTY()
	TObjectPtr<class UWOMInventorySlotWidget> RightSlot;
	
	UPROPERTY()
	TObjectPtr<class UWOMInventorySlotWidget> FarRightSlot;
	
	UPROPERTY()
	TObjectPtr<class UWOMInventorySlotWidget> FarLeftSlot;

	UPROPERTY()
	TObjectPtr<class UCanvasPanel> SlotContainerCanvas;
	
	UPROPERTY()
	TObjectPtr<class UTextBlock> ItemCount;

	UPROPERTY()
	TObjectPtr<class UTextBlock> ItemName;
	
	TArray<FOwnedItemInfo>* CachedQuickSlots;
	
	int32 CachedCurrentQuickSlotIndex;
	
	// 퀵슬롯 사용 애니메이션
	UPROPERTY(Transient, meta = (BindWidgetAnim))
	TObjectPtr<class UWidgetAnimation> OnItemUse;

	// 퀵슬롯 왼쪽 회전 애니메이션
	UPROPERTY(Transient, meta = (BindWidgetAnim))
	TObjectPtr<class UWidgetAnimation> OnSlotCycleLeft;

	// 퀵슬롯 오른쪽 회전 애니메이션
	UPROPERTY(Transient, meta = (BindWidgetAnim))
	TObjectPtr<class UWidgetAnimation> OnSlotCycleRight;
	
protected:
	// 아이템 사용 SFX
	UPROPERTY(EditAnywhere, BlueprintReadWrite, Category="SFX")
	TSoftObjectPtr<class USoundBase> ItemUseSoundAsset;

	// 퀵슬롯 회전 SFX
	UPROPERTY(EditAnywhere, BlueprintReadWrite, Category="SFX")
	TSoftObjectPtr<class USoundBase> ItemCycleSoundAsset;

};
