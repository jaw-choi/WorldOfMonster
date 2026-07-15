// Fill out your copyright notice in the Description page of Project Settings.

#pragma once

#include "CoreMinimal.h"
#include "GameFramework/GameModeBase.h"
#include "Enemy/Enum/MonsterEnums.h"
#include "WOMGameMode.generated.h"

DECLARE_DYNAMIC_MULTICAST_DELEGATE_OneParam(FOnMonsterKilled, EMonsterType, MonsterType);
DECLARE_DELEGATE_OneParam(FOnPlayerSpawned, class AActor* /*PlayerCharacter*/);

/**
 *
 */
UCLASS()
class MONSTERWORLD_API AWOMGameMode : public AGameModeBase
{
	GENERATED_BODY()

public:
	AWOMGameMode();

	UPROPERTY(BlueprintAssignable)
	FOnMonsterKilled OnMonsterKilled;

	FOnPlayerSpawned OnPlayerSpawned;
	
	virtual void InitGame(const FString& MapName, const FString& Options, FString& ErrorMessage) override;

protected:
	// 스폰할 캐릭터 C++ 클래스들을 순서대로 등록할 배열
	UPROPERTY(EditAnywhere, Category = "Classes")
	TArray<TSubclassOf<APawn>> CharacterClasses;
};
