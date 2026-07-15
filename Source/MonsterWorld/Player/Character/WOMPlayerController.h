// Fill out your copyright notice in the Description page of Project Settings.

#pragma once

#include "CoreMinimal.h"
#include "GameFramework/PlayerController.h"
#include "Player/GameData/WOMCharacterUtil.h"
#include "WOMPlayerController.generated.h"

/**
 * 
 */
UCLASS()
class MONSTERWORLD_API AWOMPlayerController : public APlayerController
{
	GENERATED_BODY()
	
public:
	AWOMPlayerController();

	void ToggleWeaponUpgrade(class AWOMCharacterBase* PlayerCharacter);
	
	void QuestDialogStart(class AWOMCharacterBase* PlayerCharacter);
	
	void QuestStart(class AWOMCharacterBase* PlayerCharacter);
	
	void QuestComplete(class AWOMCharacterBase* PlayerCharacter);
	
	void UpdateQuestProcess();
	
	void UpdateQuestSuccess();
	
	void QuestProcessOn(class AWOMCharacterBase* PlayerCharacter);
	
	void QuestProcessOff();
	
	void SetEnding();
	
	// 플레이어 사망 UI
	void PlayerDeadUIProcess();
	
	// 캐릭터 리스폰 요청
	void RespawnPlayer();
	
	FORCEINLINE void SetRestoreState(const EWOMCharacterRestoreState& InState);
	
	class UInputAction* GetInteractInputAction();
	
protected:
	virtual void BeginPlay() override;
	
	virtual void OnPossess(APawn* InPawn) override;

	// HUD
protected:
	// 클래스 정보. 클래스 정보를 바탕으로 실제 HUD 객체 생성
	UPROPERTY(EditAnywhere, BlueprintReadWrite, Category = "HUD")
	TSubclassOf<class UWOMHUDWidget> WOMHUDWidgetClass;

	// 실제 생성된 HUD 객체
	UPROPERTY(EditAnywhere, BlueprintReadWrite, Category = "HUD")
	TObjectPtr<class UWOMHUDWidget> WOMHUDWidget;
	
	// 장비 강화
protected:
	// 장비 강화 위젯 클래스 정보
	UPROPERTY(EditAnywhere, BlueprintReadWrite, Category = "WeaponUpgrade")
	TSubclassOf<class UWOMWeaponUpgradeWidget> WOMWeaponUpgradeWidgetClass;

	// 실제 생성된 장비 강화 위젯 객체
	UPROPERTY(EditAnywhere, BlueprintReadWrite, Category = "WeaponUpgrade")
	TObjectPtr<class UWOMWeaponUpgradeWidget> WOMWeaponUpgradeWidget;
	
	// 퀘스트
protected:
	// 퀘스트 대화창 클래스 정보
	UPROPERTY(EditAnywhere, BlueprintReadWrite, Category = "Quest")
	TSubclassOf<class UWOMQuestDialogWidget> WOMQuestDialogWidgetClass;
	
	// 퀘스트 대화창
	UPROPERTY(EditAnywhere, BlueprintReadWrite, Category = "Quest")
	TObjectPtr<class UWOMQuestDialogWidget> WOMQuestDialogWidget;

	// 퀘스트 수락창 클래스 정보
	UPROPERTY(EditAnywhere, BlueprintReadWrite, Category = "Quest")
	TSubclassOf<class UWOMQuestWidget> WOMQuestWidgetClass;
	
	// 퀘스트 수락 창
	UPROPERTY(EditAnywhere, BlueprintReadWrite, Category = "Quest")
	TObjectPtr<class UWOMQuestWidget> WOMQuestWidget;
	
	// 퀘스트 완료창 클래스 정보
	UPROPERTY(EditAnywhere, BlueprintReadWrite, Category = "Quest")
	TSubclassOf<class UWOMQuestClearrWidget> WOMQuestCompleteWidgetClass;
	
	// 퀘스트 완료 창
	UPROPERTY(EditAnywhere, BlueprintReadWrite, Category = "Quest")
	TObjectPtr<class UWOMQuestClearrWidget> WOMQuestCompleteWidget;
	
	// 플레이어 사망
protected:
	// 클래스 정보. 클래스 정보를 바탕으로 실제 HUD 객체 생성
	UPROPERTY(EditAnywhere, BlueprintReadWrite, Category = "Dead")
	TSubclassOf<class UWOMDeadWidget> WOMDeadWidgetClass;

	// 실제 생성된 HUD 객체
	UPROPERTY(EditAnywhere, BlueprintReadWrite, Category = "Dead")
	TObjectPtr<class UWOMDeadWidget> WOMDeadWidget;
	
	// 타이머를 담아둘 핸들 변수
	FTimerHandle MouseCursorTimerHandle;

	// 2초 뒤에 실행될 콜백 함수
	void ShowMouseCursorDelayed();
	
	bool bIsCharacterSaved = false;
	
	//튜토리얼
protected:
	// 생성자에서 찾아올 튜토리얼 위젯 클래스
	UPROPERTY(EditAnywhere, BlueprintReadWrite, Category = "UI")
	TSubclassOf<class UUserWidget> WOMTutorialWidgetClass;

	// 생성된 튜토리얼 위젯 인스턴스 보관용
	UPROPERTY()
	class UUserWidget* WOMTutorialWidget;

	// 튜토리얼 실행 함수
	void TriggerFirstTutorial();

	// 엔딩
protected:
	// 클래스 정보 
	UPROPERTY(EditAnywhere, BlueprintReadWrite, Category = "Endding")
	TSubclassOf<class UWOMEndingWidget> EndingWidgetClass;

public:
	// /** [Test] 콘솔창에서 "SavePersistent" 입력 시 현재 상태 저장 */
	// UFUNCTION(Exec)
	// void SavePersistent();
	// 
	// /** [Test] 콘솔창에서 "LoadPersistent" 입력 시 저장된 상태 로드 */
	// UFUNCTION(Exec)
	// void LoadPersistent();
};
