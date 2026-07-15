// Fill out your copyright notice in the Description page of Project Settings.


#include "Player/UI/WOMQuestDialogWidget.h"

#include "Components/AudioComponent.h"
#include "Components/Button.h"
#include "Components/TextBlock.h"
#include "Components/Image.h"
#include "Player/Character/WOMPlayerController.h"
#include "Player/Character/WOMCharacterBase.h"
#include "Player/GameData/WOMQuestData.h"
#include "GameData/WOMGameSingleton.h"
#include "Kismet/GameplayStatics.h"

UWOMQuestDialogWidget::UWOMQuestDialogWidget(const FObjectInitializer& ObjectInitializer)
	: Super(ObjectInitializer)
{
	//UI가 포커스 받을 수 있도록 설정
	SetIsFocusable(true);
}

void UWOMQuestDialogWidget::MenuOpen(class AWOMCharacterBase* PlayerCharacter)
{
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
	InputMode.SetWidgetToFocus(TakeWidget()); //이 위젯에 포커스 맞춤
	InputMode.SetLockMouseToViewportBehavior(EMouseLockMode::DoNotLock);

	PC->SetInputMode(InputMode);
	PC->bShowMouseCursor = true;

	InitializeWidgetSetting(PlayerCharacter);

	PlayArrowAnimation();
}

void UWOMQuestDialogWidget::NextDialog()
{
	CurrentDialogIndex++;
	UpdateDialogText();
}

void UWOMQuestDialogWidget::MenuClose()
{
	AWOMPlayerController* PC = Cast<AWOMPlayerController>(GetOwningPlayer());
	if (!PC)
	{
		UE_LOG(LogTemp, Warning, TEXT("Player Controller is Null"));
		return;
	};

	// 일시정지 해제
	//PC->SetPause(false);

	// 입력 모드를 다시 게임 전용으로 변환하고 마우스 커서 숨기기
	// FInputModeGameOnly InputMode;
	// PC->SetInputMode(InputMode);
	// PC->bShowMouseCursor = false;

	if (CachedQuestData.QuestIndex < 4)
		
	{
		PC->QuestStart(PlayerCharacterRef);
	}
	else
	{
		PlayerCharacterRef->SetEnding();
	}
	// 화면에서 제거
	RemoveFromParent();
}

void UWOMQuestDialogWidget::NativeConstruct()
{
	Super::NativeConstruct();

	NPCNameBlock = Cast<UTextBlock>(GetWidgetFromName(TEXT("NPCName")));
	ensureAlways(NPCNameBlock);

	DialogContentsBlock = Cast<UTextBlock>(GetWidgetFromName(TEXT("DialogContents")));
	ensureAlways(DialogContentsBlock);

	NPCImageBlock = Cast<UImage>(GetWidgetFromName(TEXT("NPCImage")));
	ensureAlways(NPCImageBlock);

	NextBlock = Cast<UButton>(GetWidgetFromName(TEXT("NextButton")));
	ensureAlways(NextBlock);


	NextBlock->OnClicked.RemoveDynamic(this, &UWOMQuestDialogWidget::NextDialog);
	NextBlock->OnClicked.AddDynamic(this, &UWOMQuestDialogWidget::NextDialog);
}

FReply UWOMQuestDialogWidget::NativeOnMouseButtonDown(const FGeometry& InGeometry, const FPointerEvent& InMouseEvent)
{
	if (InMouseEvent.GetEffectingButton() == EKeys::LeftMouseButton)
	{
		NextDialog();
		return FReply::Handled();
	}
	return Super::NativeOnMouseButtonDown(InGeometry, InMouseEvent);
}

void UWOMQuestDialogWidget::InitializeWidgetSetting(class AWOMCharacterBase* PlayerCharacter)
{
	if (!PlayerCharacter)
	{
		UE_LOG(LogTemp, Warning, TEXT("Player is Null"));
		return;
	}

	PlayerCharacterRef = PlayerCharacter;
	int32 CurrentCompletedQuestNumber = PlayerCharacter->GetCurrentCompletedQuestNumber();


	bool isSuccess = UWOMGameSingleton::Get().GetQuestData(CurrentCompletedQuestNumber, CachedQuestData);

	if (!isSuccess)
	{
		UE_LOG(LogTemp, Warning, TEXT("Get Quest Data Failed"));
		return;
	}

	CurrentDialogIndex = 0;

	if (NPCNameBlock)
		NPCNameBlock->SetText(FText::FromString(CachedQuestData.NPCName));
	
	UpdateDialogText();
}

void UWOMQuestDialogWidget::UpdateDialogText()
{
	// 재생 중인 사운드 정지
	if (CurrentAudioComp && CurrentAudioComp->IsPlaying())
	{
		CurrentAudioComp->Stop();
	}

	if (CachedQuestData.DialogLines.IsValidIndex(CurrentDialogIndex))
	{
		// 대사 텍스트 설정
		FString DescriptionText = CachedQuestData.DialogLines[CurrentDialogIndex].ToString();
		FString ParsedString = DescriptionText.Replace(TEXT("\\n"), TEXT("\n"));

		DialogContentsBlock->SetText(FText::FromString(ParsedString));
		
		// 대사 아이콘 설정
		if (NPCImageBlock)
		{
			if (CachedQuestData.DialogNPCImage.IsValidIndex(CurrentDialogIndex))
			{
				NPCImageBlock->SetBrushFromSoftTexture(CachedQuestData.DialogNPCImage[CurrentDialogIndex]);
			}
		}
		
		// 사운드 설정
		if (CachedQuestData.DialogSound.IsValidIndex(CurrentDialogIndex))
		{
			// 사운드 애샛 로드해오기
			USoundBase* SoundAsset = UWOMGameSingleton::Get().GetOrLoadObject<USoundBase>(
				FName(CachedQuestData.DialogSound[CurrentDialogIndex].ToSoftObjectPath().GetAssetPathString()));

			if (SoundAsset)
			{
				CurrentAudioComp = UGameplayStatics::SpawnSound2D(this, SoundAsset);

				if (CurrentAudioComp)
				{
					CurrentAudioComp->Play();
				}
			}
		}
	}

	else
	{
		MenuClose();
	}
}

void UWOMQuestDialogWidget::PlayArrowAnimation()
{
	PlayAnimation(DialogArrow, 0.0f, 0, EUMGSequencePlayMode::PingPong, 1.0f, false);
}

// void UWOMQuestDialogWidget::PlayArrowAnimationReverse()
// {
// 	PlayAnimation(DialogArrow, 0.0f, 1, EUMGSequencePlayMode::Reverse, 1.0f, false);
// 	
// 	FWidgetAnimationDynamicEvent AnimFinishedDelegate;
// 	AnimFinishedDelegate.BindDynamic(this, &UWOMQuestDialogWidget::PlayArrowAnimation);
//
// 	BindToAnimationFinished(DialogArrow, AnimFinishedDelegate);
// }
//
//
