// Fill out your copyright notice in the Description page of Project Settings.

#pragma once

#include "CoreMinimal.h"
#include "Blueprint/UserWidget.h"
#include "Player/GameData/WOMCharacterUtil.h"
#include "WOMKeyMappingWidget.generated.h"

/**
 * @Class: WOMKeyMappingWidget
 * @Brief 키 바인딩 설정을 위한 개별 항목 위젯
 * @Date: 2026-05-19\n
 * @Author: Sejong
 */
UCLASS()
class MONSTERWORLD_API UWOMKeyMappingWidget : public UUserWidget
{
	GENERATED_BODY()

public:
	UWOMKeyMappingWidget(const FObjectInitializer& ObjectInitializer);

	FORCEINLINE EWOMCharacterType GetCharacterTypeOfCurrentKey() const { return CharacterTypeOfCurrentKey; }

protected:
	virtual void NativeConstruct() override;

	/** @brief 키가 선택되었을 때 호출되는 함수 */
	UFUNCTION()
	void OnKeySelected(FInputChord SelectedKey);

public:
	// --- 데이터 설정 ---

	UPROPERTY(EditAnywhere, BlueprintReadWrite, Category = "Settings", meta = (ExposeOnSpawn))
	TObjectPtr<class UInputAction> TargetAction; // 현재 행이 제어할 실제 인풋 액션 에셋

	UPROPERTY(EditAnywhere, BlueprintReadWrite, Category = "Settings", meta = (ExposeOnSpawn))
	FText ActionName; // 액션 명칭

	UPROPERTY(VisibleAnywhere, BlueprintReadOnly, Transient, Category = "Settings")
	FKey CurrentKey; // 초기(현재) 바인딩된 키

protected:
	// --- UI 바인딩 ---

	UPROPERTY(meta = (BindWidget))
	TObjectPtr<class UTextBlock> Txt_ActionName; // 액션 명칭 텍스트 (예: 점프, 공격)

	UPROPERTY(meta = (BindWidget))
	TObjectPtr<class UInputKeySelector> KeySelector; // 키 선택기 위젯 (Unreal 기본 제공 위젯)

public:
	void InitializeFromMappingContext(const class UInputMappingContext* MappingContext);
	void SetCurrentKey(FKey NewKey);

protected:
	UPROPERTY(EditAnywhere, BlueprintReadWrite, Category = "Settings")
	EWOMCharacterType CharacterTypeOfCurrentKey = EWOMCharacterType::Max;
};
