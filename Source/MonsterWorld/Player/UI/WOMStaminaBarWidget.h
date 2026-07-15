// Fill out your copyright notice in the Description page of Project Settings.

#pragma once

#include "CoreMinimal.h"
#include "Blueprint/UserWidget.h"
#include "WOMStaminaBarWidget.generated.h"

/**
 * 
 */
UCLASS()
class MONSTERWORLD_API UWOMStaminaBarWidget : public UUserWidget
{
	GENERATED_BODY()
	
public:
	// UserWidget은 기본 생성자가 아닌 FObjectInitializer 를 파라미터로 받는 생성자를 사용함 
	UWOMStaminaBarWidget(const FObjectInitializer& ObjectInitializer);
	
	// Setter
	FORCEINLINE void SetMaxStamina(float NewMaxStamina) {MaxStamina = NewMaxStamina;}
	
	// 스테미나 변경 이벤트 (델리게이트) 에 등록할 함수
	void UpdateStaminaBar(float NewCurrentStamina);
	
protected:
	// UMG 가 초기화될 때 호출되는 함수
	virtual void NativeConstruct() override;
	
protected:
	
	// 스테미나 게이지를 보여주기 위해 사용할 프로그레스 바
	UPROPERTY()
	TObjectPtr<class UProgressBar> StaminaProgressBar;
	
	// 최대 스테미나 값 설정 (게이지 계산을 위해)
	UPROPERTY()
	float MaxStamina;
};
