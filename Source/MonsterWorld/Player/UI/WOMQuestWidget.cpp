// Fill out your copyright notice in the Description page of Project Settings.


#include "Player/UI/WOMQuestWidget.h"

#include "Components/Button.h"
#include "Components/TextBlock.h"
#include "Components/Image.h"
#include "Kismet/GameplayStatics.h"
#include "Component/WOMNavGuideComponent.h"
#include "Player/Character/WOMCharacterBase.h"
#include "Player/Character/WOMPlayerController.h"
#include "Player/GameData/WOMQuestData.h"
#include "GameData/WOMGameSingleton.h"

UWOMQuestWidget::UWOMQuestWidget(const FObjectInitializer& ObjectInitializer)
	:Super(ObjectInitializer)
{
	//UI가 포커스 받을수 있도록 설정
	SetIsFocusable(true);
}

void UWOMQuestWidget::QuestOpen(class AWOMCharacterBase* PlayerCharacter)
{
	if (!PlayerCharacter)
	{
		UE_LOG(LogTemp, Warning, TEXT("Player is Null"));
		 return;
	}
	
	AWOMPlayerController* PC = Cast<AWOMPlayerController>(GetOwningPlayer());
	if (!PC)
	{
		UE_LOG(LogTemp, Warning, TEXT("Player Controller is Null"));
		 return;
	}
	
	//뷰포트에 띄우기
	AddToViewport();
	
	// 입력모드를 UI전용으로 전환하고 마우스 커서 활성화
	FInputModeUIOnly InputMode;
	InputMode.SetWidgetToFocus(TakeWidget());	//이 위젯에 포커스 맞춤
	InputMode.SetLockMouseToViewportBehavior(EMouseLockMode::DoNotLock);
	
	PC->SetInputMode(InputMode);
	PC->bShowMouseCursor = true;
	
	InitializeWidgetSetting(PlayerCharacter);
}

void UWOMQuestWidget::QuestClose()
{
	AWOMPlayerController* PC = Cast<AWOMPlayerController>(GetOwningPlayer());
	if (!PC)
	{
		UE_LOG(LogTemp, Warning, TEXT("Player Controller is Null"));
		return;
	};

	// 일시정지 해제
	PC->SetPause(false);

	// 입력 모드를 다시 게임 전용으로 변환하고 마우스 커서 숨기기
	FInputModeGameOnly InputMode;
	PC->SetInputMode(InputMode);
	PC->bShowMouseCursor = false;
	
	PlayerCharacterRef->SetQuestState(EQuestState::InProgress);
	
	// 창을 닫는 순간 길찾기 시작! (데이터에 태그나 좌표가 있는 경우에만)
	if (CachedQuestData.GuideTargetTag != NAME_None || !CachedQuestData.GuideTargetLocation.IsZero())
	{
		AWOMCharacterBase* PlayerCharacter = PlayerCharacterRef;
		if (PlayerCharacter)
		{
			UWOMNavGuideComponent* NavGuide = PlayerCharacter->GetNavGuide();
			if (NavGuide)
			{
				AActor* TargetActor = nullptr;
				if (CachedQuestData.GuideTargetTag != NAME_None)
				{
					TArray<AActor*> FoundActors;
					UGameplayStatics::GetAllActorsWithTag(GetWorld(), CachedQuestData.GuideTargetTag, FoundActors);
					if (FoundActors.Num() > 0)
					{
						TargetActor = FoundActors[0];
					}
				}

				// 액터(없을 수도 있음)와 좌표(데이터 테이블 값)를 동시에 전달
				NavGuide->TargetActor = TargetActor;
				NavGuide->TargetLocation = CachedQuestData.GuideTargetLocation;
				
				UE_LOG(LogTemp, Warning, TEXT("[Quest] NavGuide Started. Actor: %s, Location: %s"), 
					TargetActor ? *TargetActor->GetName() : TEXT("None"), 
					*CachedQuestData.GuideTargetLocation.ToString());

				NavGuide->RequestNewPath();
			}
		}
	}

	PC->QuestProcessOn(PlayerCharacterRef);
	
	// 화면에서 제거
	RemoveFromParent();
}

void UWOMQuestWidget::NativeConstruct()
{
	Super::NativeConstruct();
	
	QuestNameBlock = Cast<UTextBlock>(GetWidgetFromName(TEXT("QuestName")));
	ensureAlways(QuestNameBlock);
	
	QuestDescriptionBlock = Cast<UTextBlock>(GetWidgetFromName(TEXT("QuestDescription")));
	ensureAlways(QuestDescriptionBlock);
	
	AcceptButtonBlock = Cast<UButton>(GetWidgetFromName(TEXT("AcceptButton")));
	ensureAlways(AcceptButtonBlock);
	
	QuestRewardIndexBlock = Cast<UTextBlock>(GetWidgetFromName(TEXT("RewardIndex")));
	ensureAlways(QuestRewardIndexBlock);
	
	QuestRewardCountBlock = Cast<UTextBlock>(GetWidgetFromName(TEXT("RewardCount")));
	ensureAlways(QuestRewardCountBlock);
	
	QuestRewardImageBlock = Cast<UImage>(GetWidgetFromName(TEXT("RewardImage")));
	
	AcceptButtonBlock->OnClicked.RemoveDynamic(this, &UWOMQuestWidget::QuestClose);
	AcceptButtonBlock->OnClicked.AddDynamic(this, &UWOMQuestWidget::QuestClose);
	
}

void UWOMQuestWidget::InitializeWidgetSetting(class AWOMCharacterBase* PlayerCharacter)
{
	if (!PlayerCharacter)
	{
		UE_LOG(LogTemp, Warning, TEXT("Player is Null"));
		 return;
	}
	
	PlayerCharacterRef = PlayerCharacter;
	// 퀘스트 번호 롤백: 데이터 테이블이 0번부터 시작하므로 +1 제거
	int32 CurrentQuestID = PlayerCharacter->GetCurrentCompletedQuestNumber();
	
	bool isSuccess = UWOMGameSingleton::Get().GetQuestData(CurrentQuestID, CachedQuestData);
	
	if (!isSuccess)
	{
		UE_LOG(LogTemp, Warning, TEXT("[QuestWidget] Failed to get Quest Data for ID: %d"), CurrentQuestID);
		return;
	}

	// [디버깅 로그]
	UE_LOG(LogTemp, Warning, TEXT("[QuestWidget] Loaded Data - ID: %d, Name: %s, Tag: %s, Location: %s"), 
		CurrentQuestID, *CachedQuestData.QuestName, *CachedQuestData.GuideTargetTag.ToString(), *CachedQuestData.GuideTargetLocation.ToString());
	
	QuestNameBlock->SetText(FText::FromString(CachedQuestData.QuestName));
	
	FString DescriptionText = CachedQuestData.QuestDescription;
	FString ParsedString = DescriptionText.Replace(TEXT("\\n"), TEXT("\n"));

	QuestDescriptionBlock->SetText(FText::FromString(ParsedString));
	
	FWOMItemData ItemData = UWOMGameSingleton::Get().GetItemData(CachedQuestData.ItemIndex);
	QuestRewardIndexBlock->SetText(ItemData.ItemName);
	
	QuestRewardCountBlock->SetText(FText::AsNumber(CachedQuestData.ItemCount));
	QuestRewardImageBlock->SetBrushFromSoftTexture(ItemData.ItemIcon);
}
