// Fill out your copyright notice in the Description page of Project Settings.

#pragma once

#include "CoreMinimal.h"
#include "Interaction/WOMInteractableActor.h"
#include "WOMInteractableForage.generated.h"

/**
 * @Class: WOMInteractableForage\n
 * @Brief: 월드에 배치되어 채집 가능한 오브젝트 클래스입니다.\n
 * @Note: WOMInteractableActor를 상속받은 하위 클래스로서 상호작용시 아이템을 지급하고 파괴합니다.\n
 * @Date: 2026-05-19\n
 * @Author: Sejong\n
 */
UCLASS()
class MONSTERWORLD_API AWOMInteractableForage : public AWOMInteractableActor
{
	GENERATED_BODY()
	
public:
	
	AWOMInteractableForage();
	
	// --- WOMInteractableActor 함수 오버라이드 ---

	/**
	 * @Brief 상호작용 로직
	 * @param PlayerCharacter 상호작용을 시도한 플레이어 캐릭터 객체 
	 */
	virtual void Interact(class AWOMCharacterBase* PlayerCharacter) override;
	
	
};
