// Fill out your copyright notice in the Description page of Project Settings.


#include "Player/UI/WOMTutorialWidget.h"

#include "NiagaraShared.h"
#include "SNegativeActionButton.h"
#include "Components/Button.h"
#include "Components/Image.h"
#include "Components/TextBlock.h"
#include "GameData/WOMGameSingleton.h"
#include "Player/Character/WOMPlayerController.h"
#include "Kismet/GameplayStatics.h"
#include "Player/Character/WOMCharacterBase.h"
#include "Component/WOMNavGuideComponent.h"

UWOMTutorialWidget::UWOMTutorialWidget(const FObjectInitializer& ObjectInitializer)
	: Super(ObjectInitializer){
	SetIsFocusable(true);
}

void UWOMTutorialWidget::TutorialOpen(int32 TutorialIndex )
{
	
	AWOMPlayerController* PC = Cast<AWOMPlayerController>(GetOwningPlayer());
	if (!PC)
	{
		UE_LOG(LogTemp, Warning, TEXT("Player Controller is Null"));
		return;
	}
	
	//뷰포트에 띄우기
	AddToViewport();
	
	initializeWidgetSetting(TutorialIndex);
	
	PC->SetPause(true);
	
	// 입력모드를 UI전용으로 전환하고 마우스 커서 활성화
	FInputModeUIOnly InputMode;
	//InputMode.SetWidgetToFocus(TakeWidget());	//이 위젯에 포커스 맞춤
	InputMode.SetLockMouseToViewportBehavior(EMouseLockMode::DoNotLock);
	
	PC->SetInputMode(InputMode);
	PC->bShowMouseCursor = true;
}

void UWOMTutorialWidget::TutorialClose()
{
	UE_LOG(LogTemp, Warning, TEXT("TutorialClose"));
	
	AWOMPlayerController* PC = Cast<AWOMPlayerController>(GetOwningPlayer());
	if (!PC)
	{
		UE_LOG(LogTemp, Warning, TEXT("Player Controller is Null"));
		return;
	};

	// 창을 닫는 순간 길찾기 시작! (데이터에 태그나 좌표가 있는 경우에만)
	if (CachedTutorialData.GuideTargetTag != NAME_None || !CachedTutorialData.GuideTargetLocation.IsZero())
	{
		AActor* TargetActor = nullptr;
		if (CachedTutorialData.GuideTargetTag != NAME_None)
		{
			TArray<AActor*> FoundActors;
			UGameplayStatics::GetAllActorsWithTag(GetWorld(), CachedTutorialData.GuideTargetTag, FoundActors);
			if (FoundActors.Num() > 0)
			{
				TargetActor = FoundActors[0];
			}
		}

		AWOMCharacterBase* PlayerCharacter = Cast<AWOMCharacterBase>(PC->GetPawn());
		if (PlayerCharacter)
		{
			UWOMNavGuideComponent* NavGuide = PlayerCharacter->GetNavGuide();
			if (NavGuide)
			{
				// 액터(없을 수도 있음)와 좌표를 동시에 전달
				NavGuide->TargetActor = TargetActor;
				NavGuide->TargetLocation = CachedTutorialData.GuideTargetLocation;
				
				UE_LOG(LogTemp, Warning, TEXT("[Tutorial] NavGuide Started. Actor: %s, Location: %s"), 
					TargetActor ? *TargetActor->GetName() : TEXT("None"), 
					*CachedTutorialData.GuideTargetLocation.ToString());

				NavGuide->RequestNewPath();
			}
		}
	}

	// 일시정지 해제
	PC->SetPause(false);

	// 입력 모드를 다시 게임 전용으로 변환하고 마우스 커서 숨기기
	FInputModeGameOnly InputMode;
	PC->SetInputMode(InputMode);
	PC->bShowMouseCursor = false;
	
	// 화면에서 제거
	RemoveFromParent();
}

void UWOMTutorialWidget::NativeConstruct()
{
	Super::NativeConstruct();
	
	TutorialIndexBlock = Cast<UTextBlock>(GetWidgetFromName(TEXT("TutorialIndex")));
	ensureAlways(TutorialIndexBlock);
	
	TutorialNameBlock = Cast<UTextBlock>(GetWidgetFromName(TEXT("TutorialName")));
	ensureAlways(TutorialNameBlock);
	
	TutorialContentBlock = Cast<UTextBlock>(GetWidgetFromName(TEXT("TutorialContent")));
	ensureAlways(TutorialContentBlock);
	
	TutorialImageBlock = Cast<UImage>(GetWidgetFromName(TEXT("TutorialImage")));
	ensureAlways(TutorialImageBlock);
	
	OKButtonBlock = Cast<UButton>(GetWidgetFromName(TEXT("OKButton")));
	ensureAlways(OKButtonBlock);
	
	
	UE_LOG(LogTemp, Warning, TEXT("button bind"));
	OKButtonBlock->OnClicked.RemoveDynamic(this, &UWOMTutorialWidget::TutorialClose);
	OKButtonBlock->OnClicked.AddDynamic(this, &UWOMTutorialWidget::TutorialClose);
	
}

void UWOMTutorialWidget::initializeWidgetSetting(int32 TutorialIndex)
{
	
	bool isSuccess = UWOMGameSingleton::Get().GetTutorialData(TutorialIndex, CachedTutorialData);
	
	if (!isSuccess)
	{
		UE_LOG(LogTemp, Warning, TEXT("Get Quest Data Failed"));
		return;
	}
	
	TutorialIndexBlock->SetText(FText::AsNumber(CachedTutorialData.TutorialIndex));
	TutorialNameBlock->SetText(FText::FromString(CachedTutorialData.TutorialName));
	
	FString ContentText = CachedTutorialData.TutorialContent;
	FString ParsedString = ContentText.Replace(TEXT("\\n"), TEXT("\n"));
	
	TutorialContentBlock->SetText(FText::FromString(ParsedString));
	TutorialImageBlock->SetBrushFromSoftTexture(CachedTutorialData.TutorialImage);
}
