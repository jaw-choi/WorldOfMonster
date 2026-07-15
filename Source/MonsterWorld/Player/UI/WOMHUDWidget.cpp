// Fill out your copyright notice in the Description page of Project Settings.


#include "WOMHUDWidget.h"

#include "NiagaraShared.h"
#include "WOMHPBarWidget.h"
#include "WOMQuickSlotWidget.h"
#include "WOMStaminaBarWidget.h"
#include "WOMAimWidget.h"
#include "WOMComboAttackWidget.h"
#include "WOMLogWidget.h"
#include "WOMComboAttackWidget.h"
#include "WOMQuestWindowWidget.h"
#include "Components/VerticalBox.h"
#include "GameData/WOMGameSingleton.h"
#include "Player/Character/WOMCharacterBase.h"
#include "Player/Character/Bow/WOMCharacterBow.h"

UWOMHUDWidget::UWOMHUDWidget(const FObjectInitializer& ObjectInitializer)
	: Super(ObjectInitializer)
{
	static ConstructorHelpers::FClassFinder<UWOMLogWidget>LogWidgetRef(
		TEXT("/Game/Player/UI/WBP_Log.WBP_Log_C"));
	
	if (LogWidgetRef.Succeeded())
	{
		LogWidget = LogWidgetRef.Class;		
	}
	
	static ConstructorHelpers::FClassFinder<UWOMComboAttackWidget>ComboNodeRef(
		TEXT("/Game/Player/UI/WBP_ComboAttack.WBP_ComboAttack_C"));
	if (ComboNodeRef.Succeeded())
	{
		ComboNodeWidgetClass = ComboNodeRef.Class;
	}
}

void UWOMHUDWidget::UpdateStat(const FWOMCharacterStat& CharacterStat)
{
	//UE_LOG(LogTemp, Log, TEXT("UWOMHUDWidget::UpdateStat"));
	HPBar->SetMaxHP(CharacterStat.MaxHp);
	StaminaBar->SetMaxStamina(CharacterStat.MaxStamina);
}

void UWOMHUDWidget::UpdateHPBar(float NewCurrentHP)
{
	// HpBar 위젯에 메시지 전달
	HPBar->UpdateHPBar(NewCurrentHP);
}

void UWOMHUDWidget::UpdateStaminaBar(float NewCurrentStamina)
{
	StaminaBar->UpdateStaminaBar(NewCurrentStamina);
}

void UWOMHUDWidget::UpdateMaxHPBar(float NewMaxHP)
{
	HPBar->SetMaxHP(NewMaxHP);
}

void UWOMHUDWidget::UpdateMaxStaminaBar(float NewMaxStamina)
{
	StaminaBar->SetMaxStamina(NewMaxStamina);
}

void UWOMHUDWidget::UpdateAim(bool bIsAiming)
{

	Aim->UpdateAim(bIsAiming);
	//UE_LOG (LogTemp, Log, TEXT("UpdateAim2"));
	
}

void UWOMHUDWidget::AddLog(const FString& LogMessage, const FLinearColor LogColor)
{
	UWOMLogWidget* LogWidgetPtr = CreateWidget<UWOMLogWidget>(this, LogWidget);
	if (LogWidgetPtr)
	{
		LogWidgetPtr->InitializeWidgetData(LogMessage, LogColor);
		
		LogContainer->AddChild(LogWidgetPtr);
	}
}

void UWOMHUDWidget::ClearComboUIList()
{
	if (ComboContainer)
	{
		ComboContainer->ClearChildren();
	}
}

void UWOMHUDWidget::AddComboUINode(TSoftObjectPtr<UTexture2D> Icon, const FString& ActionName)
{
	if (!ComboNodeWidgetClass||!ComboContainer)
	{
		return;
	}
	
	if (ActionName==TEXT("State_GuardHit")||ActionName==TEXT("State_ParrySuccess"))
	{
		return;
	}
	
	
	UWOMComboAttackWidget* NewComboNode = CreateWidget<UWOMComboAttackWidget>(this,ComboNodeWidgetClass);
	if (NewComboNode)
	{
		NewComboNode->InitializeWidgetData(Icon, ActionName);
		ComboContainer->AddChild(NewComboNode);
	}
}

void UWOMHUDWidget::QuestProcessingOn(AWOMCharacterBase* PlayerCharacter)
{
	WidgetQuestWindowBlock->InitalizeWidget(PlayerCharacter);
	WidgetQuestWindowBlock->SetRenderOpacity(1.0f);
}

void UWOMHUDWidget::QuestProcessingOff()
{
	WidgetQuestWindowBlock->SetRenderOpacity(0.0f);
}

void UWOMHUDWidget::UpdateQuestProcess()
{
	WidgetQuestWindowBlock->UpdateQuestProcess();
}

void UWOMHUDWidget::UpdateQuestSuccess()
{
	WidgetQuestWindowBlock->UpdateQuestSuccess();
}

void UWOMHUDWidget::NativeConstruct()
{
	Super::NativeConstruct();
	
	// 위젯 블루프린트에 배치된 UI 위젯을 이름으로 검색
	HPBar = Cast<UWOMHPBarWidget>(GetWidgetFromName(TEXT("WidgetHPBar")));

	// 제대로 설정됐는지 확인
	ensureAlways(HPBar);

	StaminaBar = Cast<UWOMStaminaBarWidget>(GetWidgetFromName(TEXT("WidgetStaminaBar")));

	ensureAlways(StaminaBar);
	
	QuickSlot = Cast<UWOMQuickSlotWidget>(GetWidgetFromName(TEXT("WidgetQuickSlot")));

	ensureAlways(QuickSlot);
	
	LogContainer = Cast<UVerticalBox>(GetWidgetFromName(TEXT("VB_LogContainer")));
	
	ensureAlways(LogContainer);
	
	WidgetQuestWindowBlock = Cast<UWOMQuestWindowWidget>(GetWidgetFromName(TEXT("WidgetQuestWindow")));
	
	ensureAlways(WidgetQuestWindowBlock);
	
	Aim = Cast<UWOMAimWidget>(GetWidgetFromName(TEXT("WidgetAim")));
	
	ensureAlways(Aim);
	
	ComboContainer = Cast<UVerticalBox>(GetWidgetFromName(TEXT("VB_AcctackCommand")));
	
	ensureAlways(ComboContainer);
	
	AWOMCharacterBow* BowPawn = GetOwningPlayerPawn<AWOMCharacterBow>();
	if (BowPawn)
	{
		BowPawn->SetAimWidget(this);
		//UE_LOG(LogTemp,Log,TEXT("SetAimWidget0"));
	}
	
	UWOMGameSingleton::Get().RegisterHUD(this);
}
