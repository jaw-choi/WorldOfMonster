// Fill out your copyright notice in the Description page of Project Settings.


#include "Enemy/Item/WOMFootPrint.h"
#include "Components/DecalComponent.h"
#include "Components/SphereComponent.h"
#include "Components/WidgetComponent.h"
#include "GameData/WOMGameSingleton.h"
#include "Player/UI/WOMInteractionUI.h"

// Sets default values
AWOMFootPrint::AWOMFootPrint()
{
	// 부모(AWOMTrackBase)에서 Trigger, InteractionWidget, NavigationGuide를 모두 생성해주므로
	// 여기서는 FootPrint만의 특별한 컴포넌트(Decal)만 추가로 설정합니다.
	
	// 발자국의 모양(데칼) 생성 및 설정
	FootPrintDecal = CreateDefaultSubobject<UDecalComponent>(FName("FootPrintDecal"));
	
	// 부모 클래스에 만들어진 Trigger에 부착합니다.
	if (Trigger)
	{
		FootPrintDecal->SetupAttachment(Trigger);
	}
	else
	{
		FootPrintDecal->SetupAttachment(RootComponent);
	}
	
	FootPrintDecal->SetRelativeRotation(FRotator(-90.0f, 0.0f, 0.0f)); // 바닥을 향하도록
	FootPrintDecal->DecalSize = FVector(10.0f, 30.0f, 30.0f);
	
	
	// 아이템 ID 설정
	// ItemInfo.ItemID = TEXT("MonsterFootprint");
}

void AWOMFootPrint::HideTrackVisuals()
{
	Super::HideTrackVisuals();
	
	// 데칼 없애기
	if (FootPrintDecal)
	{
		FootPrintDecal->SetVisibility(false);
	}
	
	//UE_LOG(LogTemp, Log, TEXT("Footprint decal is now hidden"));
}

void AWOMFootPrint::ToggleInteractionUI(uint32 bShow)
{
	if (InteractionWidgetComponent)
	{
		InteractionWidgetComponent->SetVisibility(bShow == 1);
		
		if (bShow)
		{
			// InteractionUI에 아이템 이름을 전달합니다
			if (UIWidget)
			{
				UIWidget->SetInteractionText(FText::FromString(TEXT("몬스터의 흔적")));
			}
		}
	}
}

// Called when the game starts or when spawned
void AWOMFootPrint::BeginPlay()
{
	Super::BeginPlay();
}