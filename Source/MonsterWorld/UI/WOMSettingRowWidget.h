// Fill out your copyright notice in the Description page of Project Settings.

#pragma once

#include "CoreMinimal.h"
#include "Blueprint/UserWidget.h"
#include "WOMSettingRowWidget.generated.h"

/**
 * @Class WOMSettingRowWidget \n
 * @Brief 설정 행 위젯을 정의하는 클래스\n
 * @note 설정 항목의 이름 및 옵션을 UI로 표시하고, 사용자가 좌우 버튼으로 설정 값을 변경할 수 있도록 기능을 제공합니다.\n
 * @Date 2026-05-19\n
 * @Author Sejong
 */
UCLASS()
class MONSTERWORLD_API UWOMSettingRowWidget : public UUserWidget
{
	GENERATED_BODY()
	
public:
	
protected:
	virtual void NativeConstruct() override;
	
	// --- 버튼 클릭 이벤트 ---
	
	UFUNCTION()
	void OnLeftClicked();
	
	UFUNCTION()
	void OnRightClicked();
	
	/** @Brief 현재 인덱스에 맞춰 텍스트를 업데이트 */
	void UpdateValueText();
		
public:
	// --- 데이터 영역 ---
	
	UPROPERTY(EditAnywhere, BlueprintReadWrite, Category = "Settings")
	FText SettingName; 	// 설정 항목 이름 (ex 해상도)

	UPROPERTY(EditAnywhere, BlueprintReadWrite, Category = "Settings")
	TArray<FString> Options; // 선택 가능한 옵션 (ex 낮음, 중간, 높음)
	
	UPROPERTY(EditAnywhere, BlueprintReadWrite, Category = "Settings")
	int32 CurrentIndex = 0; // 현재 선택된 인덱스
	
protected:
	// --- UI 바인딩 ---
	
	UPROPERTY(meta = (BindWidget))
	TObjectPtr<class UTextBlock> Txt_SettingName;
	
	UPROPERTY(meta = (BindWidget))
	TObjectPtr<class UTextBlock> Txt_SettingValue;
	
	UPROPERTY(meta = (BindWidget))
	TObjectPtr<class UButton> Btn_Left;
	
	UPROPERTY(meta = (BindWidget))
	TObjectPtr<class UButton> Btn_Right;

};
