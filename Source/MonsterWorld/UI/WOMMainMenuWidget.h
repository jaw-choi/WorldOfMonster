// Fill out your copyright notice in the Description page of Project Settings.

#pragma once

#include "CoreMinimal.h"
#include "Blueprint/UserWidget.h"
#include "WOMMainMenuWidget.generated.h"

enum class EMainMenuSwitch : uint8
{
	MainMenu = 0,
	GameStartMenu,
	Settings
};

enum class ESettingSwitch : uint8
{
	SoundSetting = 0,
	KeySetting
};

class UInputMappingContext;
class UWOMVolumeSettingWidget;
class USoundMix;
class USoundClass;
/**
 * @Class WOMMainMenuWidget
 * @Brief 프로젝트의 메인 메뉴와 설정 화면을 제어하는 위젯 클래스\n
 * @note 메인메뉴의 기능을 담당합니다. 위젯 블루프린트 작성시 바인딩하여 작성하도록 합니다.\n
 * @Date 2026-05-19\n
 * @Author Sejong
 */
UCLASS()
class MONSTERWORLD_API UWOMMainMenuWidget : public UUserWidget
{
	GENERATED_BODY()

public:
	UWOMMainMenuWidget(const FObjectInitializer& ObjectInitializer);

	// 기본 설정 초기화 함수
	UFUNCTION()
	void ResetToDefaultKeyBindings();
	
protected:
	virtual void NativeConstruct() override;

	/** 메인 메뉴와 설정 화면 전환을 위한 최상위 스위처 */
	UPROPERTY(meta = (BindWidget))
	TObjectPtr<class UWidgetSwitcher> MenuSwitcher;

	// --- 메인 메뉴 UI 바인딩 ---
	
	UPROPERTY(meta = (BindWidget))
	TObjectPtr<class UButton> Btn_Start;
	
	UPROPERTY(meta = (BindWidget))
	TObjectPtr<class UButton> Btn_Continue;
	
	UPROPERTY(meta = (BindWidget))
	TObjectPtr<class UButton> Btn_Settings;

	UPROPERTY(meta = (BindWidget))
	TObjectPtr<class UButton> Btn_Exit;
	
	UPROPERTY(meta = (BindWidget))
	TObjectPtr<class UButton> Btn_ReturnMenu;

	// --- 설정 메뉴 UI 바인딩 ---

	// 오디오 설정
	UPROPERTY(meta = (BindWidget))
	TObjectPtr<class UButton> Btn_Back1;

	UPROPERTY(meta = (BindWidget), BlueprintReadOnly)
	TObjectPtr<class UButton> Btn_Apply1; // 적용하기
	
	// 키설정
	UPROPERTY(meta = (BindWidget))
	TObjectPtr<class UButton> Btn_Back2;

	UPROPERTY(meta = (BindWidget), BlueprintReadOnly)
	TObjectPtr<class UButton> Btn_Apply2; // 적용하기
	
	UPROPERTY(meta = (BindWidget), BlueprintReadOnly)
	TObjectPtr<class UButton> Btn_Reset; // 적용하기
	
	// --- 설정 메뉴 내부 탭 바인딩 ---
	
	UPROPERTY(meta = (BindWidget))
	TObjectPtr<class UButton> Btn_Audio;

	UPROPERTY(meta = (BindWidget))
	TObjectPtr<class UButton> Btn_Game;
	
	UPROPERTY(meta = (BindWidget))
	TObjectPtr<class UTextBlock> WarningText;
	
	UPROPERTY(Transient, meta = (BindWidgetAnim))
	TObjectPtr<class UWidgetAnimation> OnWarningText;

	/** 설정 메뉴 내의 세부 페이지 전환용 스위처 */
	UPROPERTY(meta = (BindWidget))
	TObjectPtr<class UWidgetSwitcher> SettingsSwitcher;
	
	// --- 오디오 설정 UI 바인딩 ---
	// 위젯 블루프린트에서 배치한 볼륨 설정 위젯의 이름과 정확히 일치해야 합니다.
	UPROPERTY(meta = (BindWidget))
	TObjectPtr<UWOMVolumeSettingWidget> BGMVolumeWidget;
    
	UPROPERTY(meta = (BindWidget))
	TObjectPtr<UWOMVolumeSettingWidget> SFXVolumeWidget;
	
	// 세이브 파일 식별용 슬롯 이름과 인덱스
	const FString AudioSettingsSlotName = TEXT("AudioSettings");
	const int32 AudioSettingsUserIndex = 0;

	// 🌟 오디오 설정 저장 및 불러오기 함수 선언
	void SaveAudioSettings();
	void LoadAudioSettings();
	
	// --- 게임 설정 탭 ---
	
	// 수정할 대상 IMC
	UPROPERTY(EditAnywhere, Category = "Settings")
	TObjectPtr<UInputMappingContext> BaseIMC;
	
	UPROPERTY(EditAnywhere, Category = "Settings")
	TObjectPtr<UInputMappingContext> BowIMC;
	
	UPROPERTY(EditAnywhere, Category = "Settings")
	TObjectPtr<UInputMappingContext> SSIMC;
	
	UPROPERTY(EditAnywhere, Category = "Settings")
	TObjectPtr<UInputMappingContext> GSIMC;
	
	// 기본 키설정을 가지고 있는 IMC
	UPROPERTY(VisibleAnywhere, Category = "Default")
	TObjectPtr<UInputMappingContext> DefaultBaseIMC;
	
	UPROPERTY(VisibleAnywhere, Category = "Default")
	TObjectPtr<UInputMappingContext> DefaultBowIMC;
	
	UPROPERTY(VisibleAnywhere, Category = "Default")
	TObjectPtr<UInputMappingContext> DefaultSSIMC;
		
	void BindToInputSubSystem();
	
	/** 게임 설정 항목들이 들어있는 스크롤 박스 */
	UPROPERTY(meta = (BindWidget))
	TObjectPtr<class UScrollBox> GameSettingsScrollBox;
	
	/** 게임 시작 버튼 클릭 이벤트 (하위 메뉴 토글) */
	UFUNCTION()
	void OnStartClicked();
	
	/** 이어 하기 버튼 클릭 이벤트 */
	UFUNCTION()
	void OnContinueClicked();
	
	/** 설정 메뉴 진입 버튼 클릭 이벤트 */
	UFUNCTION()
	void OnSettingsClicked();

	/** 게임 종료 버튼 클릭 이벤트 */
	UFUNCTION()
	void OnExitClicked();

	/** 설정에서 메인 메뉴로 돌아가기 버튼 클릭 이벤트 */
	UFUNCTION()
	void OnBackClicked();
	
	// 메인 메뉴로 돌아가는 함수
	UFUNCTION()
	void ReturnMainMenu();

	// --- 설정 메뉴 내부 탭 전환 이벤트 ---
	
	UFUNCTION()
	void OnAudioClicked();

	UFUNCTION()
	void OnGameClicked();
	
	UFUNCTION()
	void OnApplyClicked();

	UFUNCTION()
	void OnCancelClicked();
	
	UFUNCTION()
	void OnAudioCancelClicked();
	
	UFUNCTION()
	void OnAudioApplyClicked();
	
	/** @Brief 실제 키 바인딩을 적용 */
	void ApplyKeyBindings();
	
	void CancelPendingKeyBindings();
	
	void ApplySavedKeyBindings();
	
	void RefreshKeyMappingRows();
	
	// --- 이벤트 핸들러 ---
	/** * @Brief 자식 위젯(WOMVolumeSettingWidget)에서 볼륨이 변경되었을 때 호출되는 함수
	 */
	UFUNCTION()
	void OnVolumeChangedSignature(FText TargetSettingName, float NewVolume);
	
public:
	// 이미 할당된 키들을 모아두는 사전
	UPROPERTY()
	TMap<FKey, class UInputAction*> BoundKeysMap;

	// 자식 위젯이 "이 키 써도 돼요?" 라고 물어볼 때 사용할 함수
	bool IsKeyAlreadyBound(FKey CheckKey, class UInputAction*& OutBoundAction);

	// TMap을 갱신하는 함수
	void UpdateBoundKey();
	
	// 키가 성공적으로 변경되었을 때 TMap을 갱신하는 함수
	void UpdateBoundKey(FKey OldKey, FKey NewKey, UInputAction* Action);
};

