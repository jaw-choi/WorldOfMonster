// Fill out your copyright notice in the Description page of Project Settings.

#pragma once

#include "CoreMinimal.h"
#include "Engine/TriggerBox.h"
#include "TutorialTriggerBox.generated.h"

/**
 * 
 */
UCLASS()
class MONSTERWORLD_API ATutorialTriggerBox : public ATriggerBox
{
	GENERATED_BODY()
	
public:
	ATutorialTriggerBox();
	
protected:
	virtual void BeginPlay() override;
	
	UFUNCTION()
	void OnOverlapBegin(AActor* Overlapped, AActor* OtherActor);
	
	// 튜토리얼 위젯 클래스 (에디터에서 할당)
	UPROPERTY(EditAnywhere, Category = "Tutorial")
	TSubclassOf<class UUserWidget> WOMTutorialWidgetClass;

	// 생성된 위젯 인스턴스 보관용
	UPROPERTY()
	class UUserWidget* WOMTutorialWidget;

	UPROPERTY(EditAnywhere, Category = "Tutorial")
	int32 TutorialIndex = 2; 
	
	// 질문하신 실행 함수
	void ShowTutorial();
};
