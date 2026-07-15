// Fill out your copyright notice in the Description page of Project Settings.

#pragma once

#include "CoreMinimal.h"
#include "Blueprint/UserWidget.h"
#include "WOMWeaponUpgradeWidget.generated.h"

/**
 * 
 */
UCLASS()
class MONSTERWORLD_API UWOMWeaponUpgradeWidget : public UUserWidget
{
	GENERATED_BODY()

public:
	// UserWidget은 기본 생성자가 아닌 FObjectInitializer 를 파라미터로 받는 생성자를 사용함 
	UWOMWeaponUpgradeWidget(const FObjectInitializer& ObjectInitializer);
	
	void MenuOpen(class AWOMCharacterBase* PlayerCharacter);
	
	UFUNCTION()
	void MenuClose();

protected:
	// UMG 가 초기화될 때 호출되는 함수
	virtual void NativeConstruct() override;
	
	// 마우스 버튼이 눌렸을 때 호출되는 엔진 내장 함수
	virtual FReply NativeOnMouseButtonDown(const FGeometry& InGeometry, const FPointerEvent& InMouseEvent) override;
	
	void InitializeWidgetSetting(class AWOMCharacterBase* PlayerCharacter);
	
	void WeaponUpgradeCompleteSetting();
	
	UFUNCTION()
	void RequestWeaponUpgrade();
	
protected:	
	UPROPERTY(VisibleAnywhere, BlueprintReadOnly)
	TObjectPtr<class UTextBlock> TypeNameTextBlock;
	
	UPROPERTY(VisibleAnywhere, BlueprintReadOnly)
	TObjectPtr<class UTextBlock> InfoMessageTextBlock;
	
	UPROPERTY(VisibleAnywhere, BlueprintReadOnly)
	TObjectPtr<class UTextBlock> IngredientNameTextBlock;
	
	UPROPERTY(VisibleAnywhere, BlueprintReadOnly)
	TObjectPtr<class UTextBlock> RequiredTextBlock;
	
	UPROPERTY(VisibleAnywhere, BlueprintReadOnly)
	TObjectPtr<class UImage> ItemImageBlock;
	
	UPROPERTY(VisibleAnywhere, BlueprintReadOnly)
	TObjectPtr<class UImage> IngredientImageBlock;
	
	UPROPERTY(VisibleAnywhere, BlueprintReadOnly)
	TObjectPtr<class UButton> UpgradeButtonBlock;
	
	UPROPERTY(VisibleAnywhere, BlueprintReadOnly)
	TObjectPtr<class UButton> ExitButtonBlock;
	
	UPROPERTY(VisibleAnywhere, BlueprintReadOnly)
	TObjectPtr<class AWOMCharacterBase> PlayerCharacterRef;

	// 무기 강화 성공 SFX
	UPROPERTY(EditAnywhere, BlueprintReadWrite, Category="SFX")
	TSoftObjectPtr<class USoundBase> SuccessSoundAsset;

};
