// Fill out your copyright notice in the Description page of Project Settings.

#pragma once

#include "CoreMinimal.h"
#include "GameFramework/Actor.h"
#include "WOMSlidingGate.generated.h"

UCLASS()
class MONSTERWORLD_API AWOMSlidingGate : public AActor
{
	GENERATED_BODY()
	
public:	
	// Sets default values for this actor's properties
	AWOMSlidingGate();

protected:
	// Called when the game starts or when spawned
	virtual void BeginPlay() override;

public:	
	// Called every frame
	virtual void Tick(float DeltaTime) override;
public:
	void SetCloseGate(bool bClose) { bShouldClose = bClose; }
private:
	UPROPERTY(VisibleAnywhere, Category = "Components")
	TObjectPtr<USceneComponent> DefaultRoot;

	UPROPERTY(EditAnywhere, Category = "Components")
	TObjectPtr<AStaticMeshActor> LeftWallActor;

	UPROPERTY(EditAnywhere, Category = "Components")
	TObjectPtr<AStaticMeshActor> RightWallActor;

	UPROPERTY(EditAnywhere, Category = "Gate Settings")
	float InterpSpeed = 3.0f; // 문이 닫히는 속도
	
	UPROPERTY(EditAnywhere, Category = "Gate Settings")
	float MoveDistance = 2000.f;

	UPROPERTY(EditAnywhere, Category = "Gate Settings")
	bool bShouldClose = false; // 이 플래그를 true로 바꾸면 문이 닫힘
private:
	FVector LeftOpenLocation;
	FVector LeftClosedLocation;
	FVector RightOpenLocation;
	FVector RightClosedLocation;
};
