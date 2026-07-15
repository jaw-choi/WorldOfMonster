// Fill out your copyright notice in the Description page of Project Settings.


#include "Player/UI/TutorialTriggerBox.h"
#include "WOMTutorialWidget.h"
#include "Game/WOMGameInstance.h"

ATutorialTriggerBox::ATutorialTriggerBox()
{

}

void ATutorialTriggerBox::BeginPlay()
{
	Super::BeginPlay();
	
	OnActorBeginOverlap.AddUniqueDynamic(this, &ATutorialTriggerBox::OnOverlapBegin);
	UE_LOG(LogTemp, Warning, TEXT("Trigger BeginPlay: Binding Complete"));
}

void ATutorialTriggerBox::OnOverlapBegin(AActor* Overlapped, AActor* OtherActor)
{
	// OtherActor가 플레이어인지 체크 (보통 Character 클래스로 캐스팅)
	APawn* PlayerPawn = GetWorld()->GetFirstPlayerController()->GetPawn();

	UWOMGameInstance* GameInstance = Cast<UWOMGameInstance>(GetGameInstance());
	
	if (OtherActor && OtherActor == PlayerPawn) // 닿은 게 플레이어라면
	{
		
		if (GameInstance)
		{
			if (!GameInstance->GetTutorialFlags(TutorialIndex))
			{
				ShowTutorial();
				GameInstance->SetTutorialFlags(TutorialIndex);
			}
		}
		
		
		SetActorEnableCollision(false);
	}
}

void ATutorialTriggerBox::ShowTutorial()
{
	if (!WOMTutorialWidgetClass) return;

	if (!WOMTutorialWidget)
	{
		WOMTutorialWidget = CreateWidget<UUserWidget>(GetWorld()->GetFirstPlayerController(), WOMTutorialWidgetClass);
	}

	if (WOMTutorialWidget)
	{
		UWOMTutorialWidget* TutorialWidget = Cast<UWOMTutorialWidget>(WOMTutorialWidget);
		if (TutorialWidget)
		{
			// 고정된 숫자 1 대신, 변수 TutorialIndex를 사용!
			TutorialWidget->TutorialOpen(TutorialIndex); 
            
			UE_LOG(LogTemp, Log, TEXT("%d번 튜토리얼 오픈"), TutorialIndex);
		}
	}
}
