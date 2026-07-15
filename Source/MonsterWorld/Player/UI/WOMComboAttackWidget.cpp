// Fill out your copyright notice in the Description page of Project Settings.


#include "Player/UI/WOMComboAttackWidget.h"

#include "Components/TextBlock.h"
#include "Components/Image.h"

UWOMComboAttackWidget::UWOMComboAttackWidget(const FObjectInitializer& ObjectInitializer)
	:Super(ObjectInitializer)
{
}

void UWOMComboAttackWidget::InitializeWidgetData(TSoftObjectPtr<UTexture2D> KeyIcon, const FString& AttackName)
{
	if (!AttackNameBlock)
	{
		AttackNameBlock = Cast<UTextBlock>(GetWidgetFromName(TEXT("AttackName")));
	}
	if (!KeyIconBlock)
	{
		KeyIconBlock = Cast<UImage>(GetWidgetFromName(TEXT("KeyIcon")));
	}
	
	if (AttackNameBlock)
	{
		AttackNameBlock->SetText(FText::FromString(AttackName));
		
	}

	if (KeyIconBlock)
	{
		if (!KeyIcon.IsNull())
		{
			UTexture2D* LoadedTexture = KeyIcon.LoadSynchronous();
			
			if (LoadedTexture)
			{

				float FinalWidth = 50.0f;
				float FinalHeight = 50.0f;


				FString TextureName = LoadedTexture->GetName();
				if (TextureName.Equals(TEXT("컨트롤_좌클릭-removebg-preview")))
				{

					FinalWidth += 50.0f; 

					UE_LOG(LogTemp, Log, TEXT("이미지 크기 늘리기"));
				}


				FSlateBrush NewBrush = KeyIconBlock->GetBrush();
				NewBrush.SetResourceObject(LoadedTexture);
				NewBrush.ImageSize = FVector2D(FinalWidth, FinalHeight);

				KeyIconBlock->SetBrush(NewBrush);
				KeyIconBlock->SetVisibility(ESlateVisibility::Visible);
				
				
				
			}
			
			// KeyIconBlock->SetBrushFromSoftTexture(KeyIcon);
			// KeyIconBlock->SetVisibility(ESlateVisibility::Visible);
			
			
		}
		else
		{
			KeyIconBlock->SetVisibility(ESlateVisibility::Collapsed);
		}
	}
}


void UWOMComboAttackWidget::DestroyWidget()
{
	if (AttackNameBlock)
	{
		AttackNameBlock->SetText(FText::GetEmpty());
	}
    
	if (KeyIconBlock)
	{
		KeyIconBlock->SetBrushFromTexture(nullptr);
	}
}

void UWOMComboAttackWidget::NativeConstruct()
{
	Super::NativeConstruct();
	
	KeyIconBlock = Cast<UImage>(GetWidgetFromName(TEXT("KeyIcon")));
	ensureAlways(KeyIconBlock);
	
	AttackNameBlock = Cast<UTextBlock>(GetWidgetFromName(TEXT("AttackName")));
	ensureAlways(AttackNameBlock);
}
