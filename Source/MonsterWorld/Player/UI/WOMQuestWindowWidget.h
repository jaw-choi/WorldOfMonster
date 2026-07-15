// Fill out your copyright notice in the Description page of Project Settings.

#pragma once

#include "CoreMinimal.h"
#include "Blueprint/UserWidget.h"
#include "Player/GameData/WOMQuestData.h"
#include "WOMQuestWindowWidget.generated.h"

/**
 * 
 */
UCLASS()
class MONSTERWORLD_API UWOMQuestWindowWidget : public UUserWidget
{
	GENERATED_BODY()
	
public:
	// 생성자.
	UWOMQuestWindowWidget(const FObjectInitializer& ObjectInitializer);

	void InitalizeWidget(class AWOMCharacterBase* PlayerCharacter);
	
	void UpdateQuestProcess();
	
	void UpdateQuestSuccess();
	
protected:
	// AddToViewport 함수 호출 이후에 호출되는 초기화 함수.
	virtual void NativeConstruct() override;
	
protected:
	UPROPERTY()
	TObjectPtr<class UTextBlock> QuestTitleText;
	
	UPROPERTY()
	TObjectPtr<class UTextBlock> QuestTargetText;
	
	FWOMQuestData CurrentQuestData;
};
