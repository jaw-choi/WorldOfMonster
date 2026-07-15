// Fill out your copyright notice in the Description page of Project Settings.

#pragma once

#include "CoreMinimal.h"
#include "GameFramework/SaveGame.h"
#include "Player/GameData/WOMCharacterSaveData.h" //  캐릭터 세이브 데이터 포함
#include "WOMSaveGame.generated.h"

/**
 * @Class: WOMSaveGame
 * @Brief 게임 설정 및 캐릭터 데이터를 로컬 파일에 저장하기 위한 클래스  
 * @Date: 2026-05-20\n
 * @Author: Sejong
 */
UCLASS()
class MONSTERWORLD_API UWOMSaveGame : public USaveGame
{
	GENERATED_BODY()
	
public:
	// // 캐릭터 정보 저장용 슬롯
	// UPROPERTY(VisibleAnywhere, BlueprintReadWrite, Category = "Gameplay")
	// FCharacterSaveData CharacterData;

	// --- 기존 설정 데이터 ---
	
	UPROPERTY()
	TMap<FName, FKey> SavedKeyMappings; // 인풋 액션 명칭과 설정된 키의 매핑 정보
	
	// 오디오 설정을 저장할 변수 (기본값 1.0)
	UPROPERTY(EditAnywhere, BlueprintReadWrite, Category = "Audio")
	float SavedBGMVolume = 1.0f;

	UPROPERTY(EditAnywhere, BlueprintReadWrite, Category = "Audio")
	float SavedSFXVolume = 1.0f;
};