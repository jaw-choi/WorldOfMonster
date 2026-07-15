// Fill out your copyright notice in the Description page of Project Settings.

#pragma once

#include "CoreMinimal.h"
#include "Blueprint/UserWidget.h"
#include "Player/GameData/WOMQuestData.h"


#include "WOMQuestDialogWidget.generated.h"


/**
 * 
 */
UCLASS()
class MONSTERWORLD_API UWOMQuestDialogWidget : public UUserWidget
{
	GENERATED_BODY()
	
public:
	
	UWOMQuestDialogWidget(const FObjectInitializer& ObjectInitializer);
	
	void MenuOpen(class AWOMCharacterBase* PlayerCharacter);
	
	UFUNCTION()
	void NextDialog();
	
	//UFUNCTION()
	void MenuClose();
	
protected:
	// UMG가 초기화 될때 호출되는 함수
	virtual void NativeConstruct() override;
	
	// 마우스 버튼이 눌렸을 때 호출되는 엔진 내장 함수
	virtual FReply NativeOnMouseButtonDown(const FGeometry& InGeometry, const FPointerEvent& InMouseEvent) override;
	
	//위젯 켜질때 내용 설정 함수
	void InitializeWidgetSetting(class AWOMCharacterBase* PlayerCharacter);
	
	void UpdateDialogText();
	
	UFUNCTION()
	void PlayArrowAnimation();
	
	// UFUNCTION()
	// void PlayArrowAnimationReverse();
	
protected:
	UPROPERTY(VisibleAnywhere, BlueprintReadOnly)
	TObjectPtr<class AWOMCharacterBase> PlayerCharacterRef;
	
	UPROPERTY(VisibleAnywhere, BlueprintReadOnly)
	TObjectPtr<class UTextBlock> NPCNameBlock;
	
	UPROPERTY(VisibleAnywhere, BlueprintReadOnly)
	TObjectPtr<class UTextBlock> DialogContentsBlock;
	
	UPROPERTY(VisibleAnywhere, BlueprintReadOnly)
	TObjectPtr<class UImage> NPCImageBlock;
	
	UPROPERTY(VisibleAnywhere, BlueprintReadOnly)
	TObjectPtr<class UButton> NextBlock;
	
	UPROPERTY(Transient, meta = (BindWidgetAnim))
	TObjectPtr<class UWidgetAnimation> DialogArrow;
	
	UPROPERTY()
	int32 CurrentDialogIndex = 0;
	
	UPROPERTY()
	FWOMQuestData CachedQuestData; // 현재 퀘스트 데이터를 저장해둠
	
	// 현재 재생 중인 사운드 컴포넌트를 저장해 둘 포인터
	UPROPERTY()
	TObjectPtr<class UAudioComponent> CurrentAudioComp;
};
