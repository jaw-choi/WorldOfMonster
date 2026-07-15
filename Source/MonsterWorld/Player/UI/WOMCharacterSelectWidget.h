// Fill out your copyright notice in the Description page of Project Settings.

#pragma once

#include "CoreMinimal.h"
#include "Blueprint/UserWidget.h"
#include "Player/GameData/WOMCharacterUtil.h"
#include "WOMCharacterSelectWidget.generated.h"

/**
 * 
 */
UCLASS()
class MONSTERWORLD_API UWOMCharacterSelectWidget : public UUserWidget
{
	GENERATED_BODY()

public:
	// UserWidget은 기본 생성자가 아닌 FObjectInitializer 를 파라미터로 받는 생성자를 사용함 
	UWOMCharacterSelectWidget(const FObjectInitializer& ObjectInitializer);

	//void MenuOpen(class AWOMCharacterBase* PlayerCharacter);
	//
	//UFUNCTION()
	//void MenuClose();

protected:
	// UMG 가 초기화될 때 호출되는 함수
	virtual void NativeConstruct() override;

	UFUNCTION()
	void StartMainLevel();

	UFUNCTION()
	void SSButtonSelected();

	UFUNCTION()
	void GSButtonSelected();

	UFUNCTION()
	void BowButtonSelected();

	void EnsureWindowOpen();

	UFUNCTION()
	void EnsureWindowClose();

	UFUNCTION()
	void YesButtonSelected();

protected:
	UPROPERTY(VisibleAnywhere, BlueprintReadOnly)
	TObjectPtr<class UTextBlock> EnsureTextBlock;

	UPROPERTY(VisibleAnywhere, BlueprintReadOnly)
	TObjectPtr<class UButton> GSButtonBlock;

	UPROPERTY(VisibleAnywhere, BlueprintReadOnly)
	TObjectPtr<class UButton> SSButtonBlock;

	UPROPERTY(VisibleAnywhere, BlueprintReadOnly)
	TObjectPtr<class UButton> BowButtonBlock;

	UPROPERTY(VisibleAnywhere, BlueprintReadOnly)
	TObjectPtr<class UButton> YesButtonBlock;

	UPROPERTY(VisibleAnywhere, BlueprintReadOnly)
	TObjectPtr<class UButton> NoButtonBlock;

	UPROPERTY(VisibleAnywhere, BlueprintReadOnly)
	TObjectPtr<class UBorder> EnsureWindowBlock;

	EWOMCharacterType SelectedCharacterType = EWOMCharacterType::Max;
	
	const FString PreText = TEXT("정말로 ");
	const FString PostText = TEXT("로 플레이 하시겠습니까?");
};
