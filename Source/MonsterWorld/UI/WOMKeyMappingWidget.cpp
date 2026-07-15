// Fill out your copyright notice in the Description page of Project Settings.


#include "UI/WOMKeyMappingWidget.h"

#include "EnhancedInputSubsystems.h"
#include "InputMappingContext.h"
#include "WOMMainMenuWidget.h"
#include "Components/TextBlock.h"
#include "Components/InputKeySelector.h"
#include "Components/PanelWidget.h"
#include "Game/WOMGameInstance.h"

UWOMKeyMappingWidget::UWOMKeyMappingWidget(const FObjectInitializer& ObjectInitializer)
	: Super(ObjectInitializer)
{
}

void UWOMKeyMappingWidget::NativeConstruct()
{
	Super::NativeConstruct();

	// 액션 이름 초기화
	if (Txt_ActionName)
	{
		Txt_ActionName->SetText(ActionName);
	}

	// 키 선택기 초기값 및 이벤트 바인딩
	if (KeySelector)
	{
		// 초기 표시할 키를 일단 현재 변수값으로 설정
		FKey DisplayKey = CurrentKey;

		// Enhanced Input 시스템에서 현재 실제로 매핑된 키를 쿼리함
		APlayerController* PC = GetOwningPlayer();
		if (PC && TargetAction)
		{
			if (UEnhancedInputLocalPlayerSubsystem* Subsystem = ULocalPlayer::GetSubsystem<UEnhancedInputLocalPlayerSubsystem>(PC->GetLocalPlayer()))
			{
				TArray<FKey> MappedKeys = Subsystem->QueryKeysMappedToAction(TargetAction);
				if (MappedKeys.Num() > 0)
				{
					// 첫 번째로 매핑된 키를 현재 값으로 채택
					DisplayKey = MappedKeys[0];
				}
			}
		}
		
		SetCurrentKey(DisplayKey);
		KeySelector->OnKeySelected.RemoveAll(this);
		KeySelector->OnKeySelected.AddDynamic(this, &UWOMKeyMappingWidget::OnKeySelected);
		
		// 키 선택 시 텍스트 표시 설정 (원하는 경우 커스텀 가능)
		KeySelector->SetNoKeySpecifiedText(FText::FromString(TEXT("Press Any Key")));
	}
}

void UWOMKeyMappingWidget::OnKeySelected(FInputChord SelectedKey)
{
	FKey NewKey = SelectedKey.Key;
	
	if (NewKey == CurrentKey)
	{
		return;
	}
	
	UWOMGameInstance* GI = Cast<UWOMGameInstance>(GetGameInstance());
	if (!GI)
	{
		UE_LOG(LogTemp, Warning, TEXT("GI is NULL"));
		return;
	}
	
	UWOMMainMenuWidget* MainMenu = GI->GetMainMenuWidget();
	
	if (MainMenu)
	{
		UInputAction* ConflictAction = nullptr;
        
		// 2. 부모의 TMap을 통해 중복 검사
		if (MainMenu->IsKeyAlreadyBound(NewKey, ConflictAction))
		{
			UE_LOG(LogTemp, Warning, TEXT("키 바인딩 실패! [%s] 키는 이미 다른 액션에 사용 중입니다."), *NewKey.ToString());
            
			// 🌟 핵심: KeySelector의 UI를 원래 키로 강제 되돌림
			SetCurrentKey(CurrentKey); 
            
			// TODO: 유저에게 "이미 사용 중인 키입니다" 라고 화면에 텍스트 띄워주기
			return;
		}
		else
		{
			// 3. 중복이 아니라면 부모의 TMap 갱신
			MainMenu->UpdateBoundKey(CurrentKey, NewKey, TargetAction);
		}
	}

	// 4. 안전하게 내 변수 업데이트
	CurrentKey = NewKey;
	UE_LOG(LogTemp, Log, TEXT("Key Rebound [%s]: %s"), *ActionName.ToString(), *CurrentKey.ToString());
	
	//CurrentKey = SelectedKey.Key;
	//
	//UE_LOG(LogTemp, Log, TEXT("Key Rebound [%s]: %s"), *ActionName.ToString(), *CurrentKey.ToString());
	
	// TODO: Enhanced Input 시스템의 Mapping Context를 업데이트하는 로직 추가 필요
}

void UWOMKeyMappingWidget::InitializeFromMappingContext(const class UInputMappingContext* MappingContext)
{
	if (!MappingContext || !TargetAction)
	{
		return;
	}

	for (const FEnhancedActionKeyMapping& Mapping : MappingContext->GetMappings())
	{
		if (Mapping.Action == TargetAction)
		{
			SetCurrentKey(Mapping.Key);
			return;
		}
	}
}

void UWOMKeyMappingWidget::SetCurrentKey(FKey NewKey)
{
	CurrentKey = NewKey;

	if (KeySelector)
	{
		KeySelector->SetSelectedKey(FInputChord(CurrentKey));
	}
}

