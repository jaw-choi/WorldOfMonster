// Fill out your copyright notice in the Description page of Project Settings.

#pragma once

#include "CoreMinimal.h"
#include "GameFramework/Actor.h"
#include "Player/Interface/WOMInteractableInterface.h"
#include "Player/Item/WOMItemType.h"
#include "WOMTrackBase.generated.h"

/**
 * @Class: WOMTrackBase\n
 * @Brief: 모든 흔적들의 기본이 되어, 길 안내 기능의 핵심을 담당하는 클래스 입니다\n
 * @note: 현재 자신을 선택한 플레이어의 위치로부터 정해진 도착지의 경로를 계산해 안내하는 역할을 합니다.
 * WOMNavGuideComponent 컴포넌트를 사용하여 안내를 수행합니다.\n
 * 경로의 출발지는 이 플레이어의 위치입니다.\n
 * @Date: 2026-05-15\n
 * @Author: Sejong
 */
UCLASS()
class MONSTERWORLD_API AWOMTrackBase : public AActor, public IWOMInteractableInterface
{
	GENERATED_BODY()
	
public:	
	// Sets default values for this actor's properties
	AWOMTrackBase();
	
protected:
	// Called when the game starts or when spawned
	virtual void BeginPlay() override;

public:	
	// Called every frame
	virtual void Tick(float DeltaTime) override;
	
	// --- 인터페이스 구현 ---
	virtual void Interact(class AWOMCharacterBase* PlayerCharacter) override;
	virtual void ToggleInteractionUI(uint32 bShow) override;
	virtual void SetHighlightInteractableUI(uint32 bShow) override;
	
	/** 흔적의 시각적 요소(데칼, 메쉬 등)를 숨기는 함수 */
	virtual void HideTrackVisuals();

protected:
	UPROPERTY(VisibleAnywhere, BlueprintReadOnly, Category = "Trigger")
	TObjectPtr<class USphereComponent> Trigger;
	
	UPROPERTY(VisibleAnywhere, BlueprintReadOnly, Category = "Widget")
	TObjectPtr<class UWidgetComponent> InteractionWidgetComponent;
	
	UPROPERTY(VisibleAnywhere, BlueprintReadOnly, Category = "Widget")
	TObjectPtr<class UWOMInteractionUI> UIWidget;
	
protected:
	/** 흔적 조사 시 획득할 포인트 */
	UPROPERTY(EditAnywhere, BlueprintReadOnly, Category = "Track")
	int32 TrackPoints = 10;

	/** 해당 흔적이 속한 몬스터의 이름/ID */
	UPROPERTY(EditAnywhere, BlueprintReadOnly, Category = "Track")
	FName MonsterID;

protected:
	UPROPERTY(VisibleAnywhere, BlueprintReadOnly, Category = "Item")
	FOwnedItemInfo ItemInfo;
	
protected:
	/** 다음 목적지 액터 (길 안내용) */
	UPROPERTY(EditAnywhere, BlueprintReadOnly, Category = "Navigation")
	TObjectPtr<AActor> NavigationTarget;
};