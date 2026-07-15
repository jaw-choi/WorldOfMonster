// Fill out your copyright notice in the Description page of Project Settings.


#include "Player/UI/WOMCharacterSelectWidget.h"

#include "Components/Border.h"
#include "Components/Button.h"
#include "Components/TextBlock.h"
#include "GameData/WOMGameSingleton.h"
#include "Kismet/GameplayStatics.h"
#include "Player/Character/WOMPlayerController.h"

UWOMCharacterSelectWidget::UWOMCharacterSelectWidget(const FObjectInitializer& ObjectInitializer)
	: Super(ObjectInitializer)
{
	// UI 가 포커스를 받을 수 있도록 설정
	SetIsFocusable(true);
}
//
// void UWOMCharacterSelectWidget::MenuOpen(class AWOMCharacterBase* PlayerCharacter)
// {
// 	AWOMPlayerController* PC = Cast<AWOMPlayerController>(GetOwningPlayer());
// 	if (!PC)
// 	{
// 		UE_LOG(LogTemp, Warning, TEXT("Player Controller is Null"));
// 		return;
// 	}
//
// 	// 뷰포트에 띄우기
// 	AddToViewport();
//
// 	// 게임 일시정지
// 	PC->SetPause(true);
//
// 	// 입력 모드를 UI 전용으로 전환하고 마우스 커서 활성화
// 	FInputModeUIOnly InputMode;
// 	InputMode.SetWidgetToFocus(TakeWidget()); // 이 위젯에 포커스 맞춤
// 	InputMode.SetLockMouseToViewportBehavior(EMouseLockMode::DoNotLock);
//
// 	PC->SetInputMode(InputMode);
// 	PC->bShowMouseCursor = true;
//
// 	//InitializeWidgetSetting(PlayerCharacter);
//
// }
//
// void UWOMCharacterSelectWidget::MenuClose()
// {
// 	AWOMPlayerController* PC = Cast<AWOMPlayerController>(GetOwningPlayer());
// 	if (!PC)
// 	{
// 		UE_LOG(LogTemp, Warning, TEXT("Player Controller is Null"));
// 		return;
// 	};
//
// 	// 일시정지 해제
// 	PC->SetPause(false);
//
// 	// 입력 모드를 다시 게임 전용으로 변환하고 마우스 커서 숨기기
// 	FInputModeGameOnly InputMode;
// 	PC->SetInputMode(InputMode);
// 	PC->bShowMouseCursor = false;
//
// 	// 화면에서 제거
// 	RemoveFromParent();
// }

void UWOMCharacterSelectWidget::NativeConstruct()
{
	Super::NativeConstruct();
	
	EnsureTextBlock = Cast<UTextBlock>(GetWidgetFromName(TEXT("EnsureText")));
	ensureAlways(EnsureTextBlock);
	
	GSButtonBlock = Cast<UButton>(GetWidgetFromName(TEXT("GSButton")));
	ensureAlways(GSButtonBlock);

	SSButtonBlock = Cast<UButton>(GetWidgetFromName(TEXT("SSButton")));
	ensureAlways(SSButtonBlock);

	BowButtonBlock = Cast<UButton>(GetWidgetFromName(TEXT("BowButton")));
	ensureAlways(BowButtonBlock);
	
	// 버튼 중복 바인딩을 막기위한 바인딩 해제
	if (GSButtonBlock)
	{
		GSButtonBlock->OnClicked.RemoveDynamic(this, &UWOMCharacterSelectWidget::GSButtonSelected);
	}
	if (SSButtonBlock)
	{
		
	}
	SSButtonBlock->OnClicked.RemoveDynamic(this, &UWOMCharacterSelectWidget::SSButtonSelected);
	BowButtonBlock->OnClicked.RemoveDynamic(this, &UWOMCharacterSelectWidget::BowButtonSelected);
	
	// 각 캐릭터 타입에 맞는 버튼 바인딩
	GSButtonBlock->OnClicked.AddDynamic(this, &UWOMCharacterSelectWidget::GSButtonSelected);
	SSButtonBlock->OnClicked.AddDynamic(this, &UWOMCharacterSelectWidget::SSButtonSelected);
	BowButtonBlock->OnClicked.AddDynamic(this, &UWOMCharacterSelectWidget::BowButtonSelected);
	
	YesButtonBlock = Cast<UButton>(GetWidgetFromName(TEXT("YesButton")));
	ensureAlways(YesButtonBlock);
	
	NoButtonBlock = Cast<UButton>(GetWidgetFromName(TEXT("NoButton")));
	ensureAlways(NoButtonBlock);
	
	EnsureWindowBlock = Cast<UBorder>(GetWidgetFromName(TEXT("EnsureWindow")));
	ensureAlways(EnsureWindowBlock);
	
	// 버튼 중복 바인딩을 막기위한 바인딩 해제
	YesButtonBlock->OnClicked.RemoveDynamic(this, &UWOMCharacterSelectWidget::YesButtonSelected);
	NoButtonBlock->OnClicked.RemoveDynamic(this, &UWOMCharacterSelectWidget::EnsureWindowClose);
	
	// 각 버튼 종류에 맞는 버튼 바인딩
	YesButtonBlock->OnClicked.AddDynamic(this, &UWOMCharacterSelectWidget::YesButtonSelected);
	NoButtonBlock->OnClicked.AddDynamic(this, &UWOMCharacterSelectWidget::EnsureWindowClose);
}

void UWOMCharacterSelectWidget::StartMainLevel()
{
	UGameplayStatics::OpenLevel(GetWorld(), TEXT("LV_WorldOfMonster_Main"));
}

void UWOMCharacterSelectWidget::SSButtonSelected()
{
	SelectedCharacterType = EWOMCharacterType::SwordShield;
	
	FString WeaponName = TEXT("검과 방패");
	FString InfoText = PreText + WeaponName + PostText;
	EnsureTextBlock->SetText(FText::FromString(InfoText));
	EnsureWindowOpen();
}

void UWOMCharacterSelectWidget::GSButtonSelected()
{
	SelectedCharacterType = EWOMCharacterType::GreatSword;
	
	FString WeaponName = TEXT("대검");
	FString InfoText = PreText + WeaponName + PostText;
	EnsureTextBlock->SetText(FText::FromString(InfoText));
	EnsureWindowOpen();
}

void UWOMCharacterSelectWidget::BowButtonSelected()
{
	SelectedCharacterType = EWOMCharacterType::Bow;
	
	FString WeaponName = TEXT("활");
	FString InfoText = PreText + WeaponName + PostText;
	EnsureTextBlock->SetText(FText::FromString(InfoText));
	EnsureWindowOpen();
}

void UWOMCharacterSelectWidget::EnsureWindowOpen()
{
	EnsureWindowBlock->SetVisibility(ESlateVisibility::Visible);
}

void UWOMCharacterSelectWidget::EnsureWindowClose()
{
	EnsureWindowBlock->SetVisibility(ESlateVisibility::Hidden);
}

void UWOMCharacterSelectWidget::YesButtonSelected()
{
	UWOMGameSingleton::Get().SetCharacterType(SelectedCharacterType);
	StartMainLevel();
}
