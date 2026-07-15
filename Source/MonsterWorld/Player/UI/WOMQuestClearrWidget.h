// Fill out your copyright notice in the Description page of Project Settings.

#pragma once

#include "CoreMinimal.h"
#include "Blueprint/UserWidget.h"
#include "Player/GameData/WOMQuestData.h"
#include "WOMQuestClearrWidget.generated.h"

/**
 * 
 */
UCLASS()
class MONSTERWORLD_API UWOMQuestClearrWidget : public UUserWidget
{
	GENERATED_BODY()
	
public:
	UWOMQuestClearrWidget(const FObjectInitializer& ObjectInitializer);
	
	void QuestOpen(class AWOMCharacterBase* PlayerCharacter);
	
	UFUNCTION()
	void QuestClose();
	
protected:
	virtual void NativeConstruct() override;
	
	//위젯 켜질때 내용 설정 함수
	void InitializeWidgetSetting(class AWOMCharacterBase* PlayerCharacter);
	
	
protected:
	UPROPERTY(VisibleAnywhere, BlueprintReadOnly)
	TObjectPtr<class AWOMCharacterBase> PlayerCharacterRef;
	
	UPROPERTY(VisibleAnywhere, BlueprintReadOnly)
	TObjectPtr<class UTextBlock> QuestNameBlock;
	
	UPROPERTY(VisibleAnywhere, BlueprintReadOnly)
	TObjectPtr<class UTextBlock> QuestDescriptionBlock;
	
	UPROPERTY(VisibleAnywhere, BlueprintReadOnly)
	TObjectPtr<class UButton> AcceptButtonBlock;
	
	UPROPERTY(VisibleAnywhere, BlueprintReadOnly)
	TObjectPtr<class UTextBlock> QuestRewardIndexBlock;
	
	UPROPERTY(VisibleAnywhere, BlueprintReadOnly)
	TObjectPtr<class UTextBlock> QuestRewardCountBlock;
	
	UPROPERTY(VisibleAnywhere, BlueprintReadOnly)
	TObjectPtr<class UImage> QuestRewardImageBlock;
	
	UPROPERTY()
	FWOMQuestData CachedQuestData; // 현재 퀘스트 데이터를 저장해둠
	
};
