// Fill out your copyright notice in the Description page of Project Settings.

#pragma once

#include "CoreMinimal.h"
#include "GameFramework/Actor.h"
#include "Player/Interface/WOMInteractableInterface.h"
#include "Player/Item/WOMItemType.h"
#include "WOMInteractableActor.generated.h"

class USphereComponent;
class UWidgetComponent;
class UWOMInteractionUI;
class UMaterialInstanceDynamic;

/**
 * @Class: WOMInteractionActor\n
 * @Brief: 상호작용 가능한 오브젝트들의 부모 클래스입니다.\n
 * @Note: 레벨에 배치되어 플레이어와 상호작용이 가능한 클래스들을 정의합니다.\n
 *   - MeshComponent: 실제 트레이스를 감지하고 외곽선(Outline) 효과를 표시합니다.\n
 *   - ProximityDetector: 플레이어의 근접 여부를 감지하여 UI와 하이라이트를 트리거합니다.\n
 *   - 해당 클래스를 상속받아 Interact()를 오버라이드하여 구체적인 동작을 구현하세요.\n
 * @Date: 2026-05-19\n
 * @Author: Sejong
 */
UCLASS()
class MONSTERWORLD_API AWOMInteractableActor : public AActor, public IWOMInteractableInterface
{
	GENERATED_BODY()
	
public:	
	// Sets default values for this actor's properties
	AWOMInteractableActor();

	/**
	 * @Brief: 액터가 소유한 아이템 정보를 설정합니다.
	 * @Param: InItemID - 설정할 아이템의 고유 ID.
	 * @Param: InItemCount - 이 액터가 제공할 아이템의 수량.
	 */
	void SetOwnedItemInfo(const FName InItemID, const int32 InItemCount);

protected:
	// Called when the game starts or when spawned
	virtual void BeginPlay() override;

public:	
	// Called every frame
	virtual void Tick(float DeltaTime) override;
	
	// --- IWOMInteractableInterface 구현 ---
	virtual void Interact(class AWOMCharacterBase* PlayerCharacter) override;
	virtual void ToggleInteractionUI(uint32 bShow) override;
	virtual void SetHighlightInteractableUI(uint32 bShow) override;
	
protected:
	// --- 컴포넌트 ---
	
	/** 본체용 메시 (상호작용 트레이스 감지 주체) */
	UPROPERTY(VisibleAnywhere, Category = "Components")
	TObjectPtr<UStaticMeshComponent> MeshComponent;
	
	/** 
	 * @Brief: Inverted Hull 적용을 위한 아웃라인 메시입니다.
	 * @Note: 아웃라인 머티리얼을 적용하면 외곽선이 생기며, 필요 없는 경우 메시를 비워두어 성능을 최적화할 수 있습니다.
	 */
	UPROPERTY(VisibleAnywhere, Category = "Components")
	TObjectPtr<UStaticMeshComponent> OutlineMeshComponent;

	/**
	 * @Brief: 상호작용 가능한 영역을 감지하기 위한 구형 컴포넌트입니다.
	 * @Note: 플레이어 진입 시 상호작용 UI 활성화 및 하이라이트 준비를 트리거합니다.
	 */
	UPROPERTY( VisibleAnywhere, Category = "Components")
	TObjectPtr<USphereComponent> ProximityDetector;

	/** 상호작용 UI를 표시할 위젯 컴포넌트 */
	UPROPERTY(VisibleAnywhere, BlueprintReadOnly, Category = "Widget")
	TObjectPtr<UWidgetComponent> InteractionWidgetComponent;

	/** 실제 위젯 인스턴스 (UWOMInteractionUI) 캐싱 */
	UPROPERTY(VisibleAnywhere, BlueprintReadOnly, Category = "Widget")
	TObjectPtr<UWOMInteractionUI> UIWidget;
	
	UPROPERTY(EditDefaultsOnly, Category = "UI")
	TSubclassOf<class UWOMTutorialWidget> TutorialWidgetClass;
	
	// --- 외곽선 로직(밝기 조절용) ---
	UPROPERTY()
	TObjectPtr<UMaterialInstanceDynamic> DynamicMaterialInstance;
	
	/** 외곽선 하이라이트 목표 밝기 */
	float TargetBrightness = 0.0f;
	/** 현재 외곽선 하이라이트 밝기 (보간용) */
	float CurrentBrightness = 0.0f;
	
	/** 하이라이트 페이드 속도 */
	UPROPERTY(EditAnywhere, Category = "Settings")
	float FadeSpeed = 5.0f;

	/** 이 액터가 가지고 있는 아이템 정보 */
	UPROPERTY(EditAnywhere, BlueprintReadWrite, Category = "Item")
	FOwnedItemInfo ItemInfo; 

protected:
	// --- 네비게이션 가이드용 ---
	
	/** 
	 * @Brief: 이 오브젝트와 상호작용했을 때 안내할 목적지 액터입니다. 
	 * 디테일 패널에서 맵에 배치된 특정 액터(TargetPoint 등)를 지정하세요. 
	 */
	UPROPERTY(EditAnywhere, BlueprintReadWrite, Category = "Interaction|Navigation")
	TObjectPtr<AActor> GuideTargetActor;
	
protected:
	// --- 콜리전 이벤트 ----

	/**
	 * @Brief: 플레이어가 감지 영역에 진입했을 때 호출됩니다.
	 */
	UFUNCTION()
	virtual void OnOverlapBegin(
		UPrimitiveComponent* OverlappedComp, AActor* OtherActor, 
		UPrimitiveComponent* OtherComp, int32 OtherBodyIndex, 
		bool bFromSweep, const FHitResult& SweepResult);
	
	/**
	 * @Brief: 플레이어가 감지 영역에서 벗어났을 때 호출됩니다.
	 */
	UFUNCTION()
	virtual void OnOverlapEnd(
		UPrimitiveComponent* OverlappedComp, AActor* OtherActor, 
		UPrimitiveComponent* OtherComp, int32 OtherBodyIndex
	);
};
