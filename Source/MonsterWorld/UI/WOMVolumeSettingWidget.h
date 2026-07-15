// Fill out your copyright notice in the Description page of Project Settings.

#pragma once

#include "CoreMinimal.h"
#include "Blueprint/UserWidget.h"
#include "WOMVolumeSettingWidget.generated.h"

/**
 * @Class WOMVolumeSettingWidget\n
 * @Brief 슬라이더를 통해 사운드 볼륨을 조절하는 설정 항목 위젯입니다\n
 * @note 설정 이름과 변경된 볼륨 값을 함께 전달하기 위해 델리게이트를 사용합니다
 * @Date 2026-05-19\n
 * @Author Sejong
 */

// 델리게이트 선언 (설정 이름과 변경된 볼륨 값을 함께 전달)
DECLARE_DYNAMIC_MULTICAST_DELEGATE_TwoParams(FOnVolumeChangedSignature, FText, SettingName, float, NewVolume);

UCLASS()
class MONSTERWORLD_API UWOMVolumeSettingWidget : public UUserWidget
{
public:
	GENERATED_BODY()

protected:
	virtual void NativeConstruct() override;

public:
	// 블루프린트에서 바인딩할 수 있는 이벤트
	UPROPERTY(BlueprintAssignable, Category = "Settings|Event")
	FOnVolumeChangedSignature OnVolumeChanged;

	UPROPERTY(EditAnywhere, BlueprintReadWrite, Category = "Settings", meta = (ExposeOnSpawn))
	FText SettingName; // 설정 항목 명칭

	UPROPERTY(EditAnywhere, BlueprintReadWrite, Category = "Settings", meta = (ExposeOnSpawn))
	float InitialValue = 1.0f; // 초기 볼륨 값 (0.0 ~ 1.0)

protected:
	UPROPERTY(meta = (BindWidget))
	TObjectPtr<class UTextBlock> Txt_SettingName; // 설정 항목의 이름 텍스트(BGM, SFX)

	UPROPERTY(meta = (BindWidget))
	TObjectPtr<class USlider> Slider_Volume; // 볼륨 조절 슬라이더

	UPROPERTY(meta = (BindWidget))
	TObjectPtr<class UTextBlock> Txt_VolumeValue; // 현재 볼륨 수치 표시 텍스트

	float Value = 0.f;

public:
	/**
	 * @Brief: 슬라이더 값이 변경될 때 호출되는 델리게이트 함수 
	 * @param Value: 0.0 ~ 1.0 사이의 슬라이더 값
	 */
	UFUNCTION()
	void OnSliderValueChanged(float Value);

	FORCEINLINE float GetValue() const { return Value; }
};
