// Fill out your copyright notice in the Description page of Project Settings.


#include "Player/UI/WOMInteractionUI.h"

#include "EnhancedInputSubsystems.h"
#include "Components/Border.h"
#include "Components/TextBlock.h"
#include "Player/Character/WOMPlayerController.h"

class UEnhancedInputLocalPlayerSubsystem;

UWOMInteractionUI::UWOMInteractionUI(const FObjectInitializer& ObjectInitializer)
	: Super(ObjectInitializer)
{
}

void UWOMInteractionUI::SetInteractionText(FText InInteractionText)
{
	InteractionText->SetText(InInteractionText);
	
	AWOMPlayerController* PC = Cast<AWOMPlayerController>(GetOwningPlayer());
	// 로컬 플레이어 서브시스템 가져오기
	if (PC)
	{
		UInputAction* InteractAction = PC->GetInteractInputAction();
		
		if (UEnhancedInputLocalPlayerSubsystem* Subsystem = ULocalPlayer::GetSubsystem<UEnhancedInputLocalPlayerSubsystem>(PC->GetLocalPlayer()))
		{
			// 해당 액션에 매핑된 키 배열을 가져옵니다.
			TArray<FKey> MappedKeys = Subsystem->QueryKeysMappedToAction(InteractAction);

			if (MappedKeys.Num() > 0)
			{
				// 첫 번째 키의 디스플레이 이름을 가져와서 텍스트 위젯에 세팅합니다.
				FText KeyName = MappedKeys[0].GetDisplayName();
				InteractionKeyText->SetText(KeyName);
			}
		}
	}
}

void UWOMInteractionUI::SetBorderHighlight(bool bShow)
{
	if (bShow)
	{
		BGBorder1->SetBrushColor(FLinearColor(0.2f, 0.2f, 0.2f, 0.5f));
		BGBorder2->SetBrushColor(FLinearColor(0.2f, 0.2f, 0.2f, 0.5f));
	}
	else
	{
		BGBorder1->SetBrushColor(FLinearColor(0.0f, 0.0f, 0.0f, 0.5f));
		BGBorder2->SetBrushColor(FLinearColor(0.0f, 0.0f, 0.0f, 0.5f));
	}
}

void UWOMInteractionUI::NativeOnInitialized()
{
	Super::NativeOnInitialized();
	
	InteractionText = Cast<UTextBlock>(GetWidgetFromName(TEXT("ItemNameText")));
	ensureAlways(InteractionText);
	
	InteractionKeyText = Cast<UTextBlock>(GetWidgetFromName(TEXT("KeyText")));
	ensureAlways(InteractionKeyText);
	
	BGBorder1 = Cast<UBorder>(GetWidgetFromName(TEXT("BG_Border1")));
	ensureAlways(BGBorder1);
	
	BGBorder2 = Cast<UBorder>(GetWidgetFromName(TEXT("BG_Border2")));
	ensureAlways(BGBorder2);
}
