// Fill out your copyright notice in the Description page of Project Settings.


#include "NPC/WOMNPCWeaponUpgrade.h"

#include "Components/WidgetComponent.h"
#include "Player/UI/WOMInteractionUI.h"
#include "Player/Character/WOMCharacterBase.h"
#include "Player/Character/WOMPlayerController.h"

void AWOMNPCWeaponUpgrade::Interact(AWOMCharacterBase* PlayerCharacter)
{
	Super::Interact(PlayerCharacter);
	
	if (!PlayerCharacter)
	{
		UE_LOG(LogTemp, Warning, TEXT("Player Character Not Found"));
		return;
	}
	
	AController* PC = PlayerCharacter->GetController();
	if (!PC)
	{
		UE_LOG(LogTemp, Warning, TEXT("Controller Not Found"));
		return;
	}
	
	AWOMPlayerController* WOMPC = Cast<AWOMPlayerController>(PC);
	if (!WOMPC)
	{
		UE_LOG(LogTemp, Warning, TEXT("WOM Player Controller Not Found"));
		return;
	}
	
	WOMPC->ToggleWeaponUpgrade(PlayerCharacter);	
}

void AWOMNPCWeaponUpgrade::ToggleInteractionUI(uint32 bShow)
{
	Super::ToggleInteractionUI(bShow);
	
	if (InteractionWidgetComponent)
	{
		InteractionWidgetComponent->SetVisibility(bShow == 1);

		if (bShow)
		{
			if (UIWidget)
			{
				FString InteractionText = TEXT("무기 강화");

				// InteractionUI에 상호작용 텍스트 전달
				UIWidget->SetInteractionText(FText::FromString(InteractionText));
			}
		}
	}
}

void AWOMNPCWeaponUpgrade::SetHighlightInteractableUI(uint32 bShow)
{
	Super::SetHighlightInteractableUI(bShow);
	
	if (UIWidget)
	{
		UIWidget->SetBorderHighlight(bShow == 1);
	}
}
