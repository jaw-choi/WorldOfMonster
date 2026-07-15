// Fill out your copyright notice in the Description page of Project Settings.

#pragma once

#include "CoreMinimal.h"
#include "Enemy/Item/WOMTrackBase.h"
#include "WOMFootPrint.generated.h"

/**
 * @Class: WOMFootPrint\n
 * @Brief: 플레이어에게 대상을 안내하는 발자국 오브젝트입니다\n
 * @note: 부모 클래스인 AWOMTrackBase의 기능을 상속받아 길을 안내합니다.
 * 추가적인 발자국 고유의 시각적 요소나 동작을 여기에 정의할 수 있습니다.\n
 * Level에 배치 후 Detail에서 목표를 정해야합니다. 그렇지 않으면 Target Point 액터로 고정됩니다.
 * @Date: 2026-05-15\n
 * @Author: Sejong
 */
UCLASS()
class MONSTERWORLD_API AWOMFootPrint : public AWOMTrackBase
{
	GENERATED_BODY()
	
public:	
	// Sets default values for this actor's properties
	AWOMFootPrint();
	virtual void HideTrackVisuals() override;
	
	virtual void ToggleInteractionUI(uint32 bShow) override;

protected:
	// Called when the game starts or when spawned
	virtual void BeginPlay() override;

protected:
	/** 발자국 시각화를 위한 데칼 컴포넌트 */
	UPROPERTY(VisibleAnywhere, BlueprintReadOnly, Category = "Decal")
	TObjectPtr<class UDecalComponent> FootPrintDecal;

};