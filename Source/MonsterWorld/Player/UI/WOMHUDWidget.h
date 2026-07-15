// Fill out your copyright notice in the Description page of Project Settings.

#pragma once

#include "CoreMinimal.h"
#include "Blueprint/UserWidget.h"
#include "Player/GameData/WOMCharacterStat.h"
#include "Player/Item/WOMItemType.h"
#include "WOMHUDWidget.generated.h"

/**
 * 
 */

UCLASS()
class MONSTERWORLD_API UWOMHUDWidget : public UUserWidget
{
	GENERATED_BODY()

public:
	// 생성자.
	UWOMHUDWidget(const FObjectInitializer& ObjectInitializer);

public:
	// 캐릭터에서 호출할 함수
	// 래퍼 함수로 이 위젯이 관리하는 하위 위젯에 메시지 전달
	void UpdateStat(const FWOMCharacterStat& CharacterStat);

	void UpdateHPBar(float NewCurrentHP);

	void UpdateStaminaBar(float NewCurrentStamina);
	
	void UpdateMaxHPBar(float NewMaxHP);
	
	void UpdateMaxStaminaBar(float NewMaxStamina);

	FORCEINLINE class UWOMQuickSlotWidget* GetQuickSlotWidget() const { return QuickSlot; }
	
	void UpdateAim(bool bIsAiming);

	void AddLog(const FString& LogMessage, const FLinearColor LogColor = FLinearColor::White);
	
	void ClearComboUIList();
	
	void AddComboUINode(TSoftObjectPtr<UTexture2D> Icon, const FString& ActionName);
	
	void QuestProcessingOn(class AWOMCharacterBase* PlayerCharacter);
	
	void QuestProcessingOff();
	
	void UpdateQuestProcess();
	
	void UpdateQuestSuccess();
	
protected:
	// AddToViewport 함수 호출 이후에 호출되는 초기화 함수.
	virtual void NativeConstruct() override;

protected:
	UPROPERTY()
	TObjectPtr<class UWOMHPBarWidget> HPBar;

	UPROPERTY()
	TObjectPtr<class UWOMStaminaBarWidget> StaminaBar;

	UPROPERTY()
	TObjectPtr<class UWOMQuickSlotWidget> QuickSlot;
	
	UPROPERTY()
	TObjectPtr<class UVerticalBox> LogContainer;
	
	UPROPERTY()
	TObjectPtr<class UWOMQuestWindowWidget> WidgetQuestWindowBlock;

	UPROPERTY()
	TSubclassOf<class UUserWidget> LogWidget;
	
	UPROPERTY()
	TObjectPtr<class UWOMAimWidget> Aim;
	
	UPROPERTY()
	TSubclassOf<class UUserWidget> ComboNodeWidgetClass;
	
	UPROPERTY()
	TObjectPtr<class UVerticalBox> ComboContainer;
	
};
