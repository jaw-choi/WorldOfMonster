// Fill out your copyright notice in the Description page of Project Settings.

#pragma once

#include "CoreMinimal.h"
#include "Blueprint/UserWidget.h"
#include "WOMInventorySlotWidget.generated.h"

/**
 * 
 */
UCLASS()
class MONSTERWORLD_API UWOMInventorySlotWidget : public UUserWidget
{
	GENERATED_BODY()
	
public:
	// UserWidget은 기본 생성자가 아닌 FObjectInitializer 를 파라미터로 받는 생성자를 사용함 
	UWOMInventorySlotWidget(const FObjectInitializer& ObjectInitializer);

	// 인벤토리 컴포넌트가 이 함수를 호출해서 데이터를 넘겨줌
	void UpdateSlot(FName ItemID);
	
protected:
	// UMG 가 초기화될 때 호출되는 함수
	virtual void NativeConstruct() override;
	
	// 아이템 아이콘을 보여주는 이미지
	UPROPERTY()
	TObjectPtr<class UImage> ItemIconImage;

};
