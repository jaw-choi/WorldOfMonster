// Fill out your copyright notice in the Description page of Project Settings.


#include "Game/WOMGameMode.h"

#include "GameData/WOMGameSingleton.h"
#include "Player/Character/WOMPlayerController.h"
#include "Player/Character/WOMCharacterBase.h"
#include "Player/Character/Bow/WOMCharacterBow.h"
#include "Player/Character/GreatSword/WOMCharacterGS.h"
#include "Player/Character/SwordShield/WOMCharacterSS.h"

AWOMGameMode::AWOMGameMode()
{
	PlayerControllerClass = AWOMPlayerController::StaticClass();
	
	static ConstructorHelpers::FClassFinder<APawn> GSCharacterRef(
		TEXT("/Game/Player/BluePrint/BP_GS.BP_GS_C")
	);
	
	if (GSCharacterRef.Succeeded())
	{
		CharacterClasses.Add(GSCharacterRef.Class);		
	}
	
	static ConstructorHelpers::FClassFinder<APawn> BowCharacterRef(
		TEXT("/Game/Player/BluePrint/BP_Bow.BP_Bow_C")
	);
	
	if (BowCharacterRef.Succeeded())
	{
		CharacterClasses.Add(BowCharacterRef.Class);		
	}
	
	static ConstructorHelpers::FClassFinder<APawn> SSCharacterRef(
		TEXT("/Game/Player/BluePrint/BP_SS.BP_SS_C")
	);
	 
	if (SSCharacterRef.Succeeded())
	{
		CharacterClasses.Add(SSCharacterRef.Class);	
		DefaultPawnClass = SSCharacterRef.Class;
	}
}

void AWOMGameMode::InitGame(const FString& MapName, const FString& Options, FString& ErrorMessage)
{
	Super::InitGame(MapName, Options, ErrorMessage);
	
	EWOMCharacterType SelectedCharacterType = UWOMGameSingleton::Get().GetCharacterType();
	uint8 CharacterIndex = static_cast<uint8>(SelectedCharacterType);
	
	if (CharacterClasses.IsValidIndex(CharacterIndex))
	{
		DefaultPawnClass = CharacterClasses[CharacterIndex];
	}
}
