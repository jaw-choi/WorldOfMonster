// Fill out your copyright notice in the Description page of Project Settings.

#pragma once

#include "CoreMinimal.h"
#include "Interaction/WOMInteractableActor.h"
#include "WOMPortalActor.generated.h"

class UAudioComponent;
class USoundBase;

/**
 * @Class: WOMPortalActor
 * @Brief: 레벨 전환을 담당하는 포탈 액터입니다.
 */
UCLASS()
class MONSTERWORLD_API AWOMPortalActor : public AWOMInteractableActor
{
	GENERATED_BODY()
	
public:
	AWOMPortalActor();
	
	virtual void Interact(class AWOMCharacterBase* PlayerCharacter) override;
	virtual void ToggleInteractionUI(uint32 bShow) override;
	virtual void BeginPlay() override;
	
protected:
	/** 포탈의 배경 웅웅거리는 소리 */
	UPROPERTY(VisibleAnywhere, BlueprintReadOnly, Category = "Portal Settings")
	TObjectPtr<UAudioComponent> PortalAmbientSound;
	
	/** 상호작용 시 재생할 효과음 */
	UPROPERTY(EditAnywhere, BlueprintReadWrite, Category = "Portal Settings")
	TObjectPtr<USoundBase> InteractionSound;

	/** 이동할 목적지 레벨 이름 */
	UPROPERTY(EditAnywhere, Category = "Portal Settings")
	FName TargetLevelName;
	
	/** 상호작용 후 레벨 이동까지 대기할 시간 */
	UPROPERTY(EditAnywhere, Category = "Portal Settings")
	float LevelTransitionDelay = 2.5f;
	
	/** UI에 표시될 텍스트 */
	UPROPERTY(EditAnywhere, Category = "Portal Settings")
	FText PortalInteractionText;

	/** 소리가 들리기 시작하는 최소 거리 */
	UPROPERTY(EditAnywhere, Category = "Portal Settings|Audio")
	float SoundInnerRadius = 200.0f;
	
	/** 소리가 완전히 사라지는 최대 거리 */
	UPROPERTY(EditAnywhere, Category = "Portal Settings|Audio")
	float SoundOuterRadius = 1000.0f; 
	
private:
	/** 실제로 레벨 이동을 수행하는 함수 (타이머 호출용) */
	void ExecuteLevelTransition();
	
	UFUNCTION()
	void OnPortalSpawn(EMonsterType MonsterType);
};
