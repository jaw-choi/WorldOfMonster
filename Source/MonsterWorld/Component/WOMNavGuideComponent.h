// Fill out your copyright notice in the Description page of Project Settings.

#pragma once

#include "CoreMinimal.h"
#include "Components/ActorComponent.h"
#include "WOMNavGuideComponent.generated.h"

class USplineComponent;
class UNiagaraComponent;

DECLARE_DYNAMIC_MULTICAST_DELEGATE(FOnDestinationReached);

/**
 * @Class: WOMNavGuideComponent\n
 * @Brief: 플레이어로부터 대상으로까지의 길을 구해 파티클을 적용하는 컴포넌트입니다\n
 * @note: 정해진 도착지와 각기 다른 출발지와의 경로를 계산해 안내하는 역할을 합니다.
 * 플레이어뿐 아니라 상호작용하는 대상의 위치로부터 길찾기가 이루어질 수 있기 때문에,
 * 해당 컴포넌트는 플레이어뿐 아니라 길찾기를 유도하는 오브젝트도 가질 수 있습니다.
 * 경로의 출발지는 이 컴포넌트를 소유한 액터의 위치입니다.\n
 * @Date: 2026-05-14\n
 * @Author: Sejong
 */
UCLASS( ClassGroup=(Custom), meta=(BlueprintSpawnableComponent) )
class MONSTERWORLD_API UWOMNavGuideComponent : public UActorComponent
{
	GENERATED_BODY()

public:	
	// Sets default values for this component's properties
	UWOMNavGuideComponent();

	/** 목적지 액터*/
	UPROPERTY(EditAnywhere, BlueprintReadWrite, Category = "Navigation")
	TObjectPtr<AActor> TargetActor;

	/** 액터가 없을 때 사용할 목적지 좌표 */
	UPROPERTY(EditAnywhere, BlueprintReadWrite, Category = "Navigation")
	FVector TargetLocation;

	/** 목적지에 도착했을 때 발생하는 이벤트 */
	UPROPERTY(BlueprintAssignable, Category = "Navigation")
	FOnDestinationReached OnDestinationReached;
	
	/** 경로를 그려줄 스플라인 컴포넌트 */
	UPROPERTY(VisibleAnywhere, Category = "Navigation")
	TObjectPtr<USplineComponent> SplineComponent;
	
	/** 반딧불이 파티클 컴포넌트 */
	UPROPERTY(VisibleAnywhere, BlueprintReadOnly, Category = "Navigation")
	TObjectPtr<UNiagaraComponent> GuideNiagaraComponent;
	
	UPROPERTY(VisibleAnywhere, BlueprintReadOnly, Category = "Navigation")
	TObjectPtr<class UNiagaraSystem> Particle;

	/** 안내 시작 시 재생할 사운드 */
	UPROPERTY(VisibleAnywhere, BlueprintReadOnly, Category = "Navigation")
	TObjectPtr<class USoundBase> StartSound;
	
protected:
	// Called when the game starts
	virtual void BeginPlay() override;
	
public:	
	// Called every frame
	virtual void TickComponent(float DeltaTime, ELevelTick TickType, FActorComponentTickFunction* ThisTickFunction) override;
	
	/**
	 * 소유 액터 위치에서 목적지까지의 경로를 갱신합니다.
	 * @return 유효한 경로를 찾으면 true를 반환합니다.
	 */
	bool UpdateNavigationPath();

	/**
	 * 목적지 액터를 설정하고 기존 경로 캐시를 초기화합니다.
	 */
	UFUNCTION(BlueprintCallable, Category = "Navigation")
	void SetTargetActor(AActor* NewTarget);

	/**
	 * 캐시된 경로가 있으면 안내만 활성화하고, 없으면 한 번 경로를 찾은 뒤 안내를 활성화합니다.
	 */
	UFUNCTION(BlueprintCallable, Category = "Navigation")
	void ActivateNavigationPath();

	/**
	 * 기존 경로 캐시를 버리고 소유 액터 위치에서 새 경로를 찾습니다.
	 */
	UFUNCTION(BlueprintCallable, Category = "Navigation")
	void RequestNewPath();

	/**
	 * 안내를 중지하는 함수
	 */
	UFUNCTION(BlueprintCallable, Category = "Navigation")
	void StopNavigationPath();

private:
	/** 타이머용 경로 갱신 함수 (SetTimer는 void() 형식을 요구함) */
	void TimerUpdateNavigationPath();

	/** 주기적으로 경로를 갱신하기 위한 타이머 핸들 */
	FTimerHandle NavUpdateTimerHandle;

	/** 경로 갱신 주기 (1초) */
	float PathUpdateInterval = 1.0f;

	/* 파티클이 스플라인을 따라 이동한 거리 */
	float CurrentDistanceAlongSpline = 0.0f;
	
	/** 파티클이 날아가는 속도(1초에 3000cm) */
	float ParticleSpeed = 3000.0f;
	
	/** 길을 이미 성공적으로 찾았는지 확인하는 플래그 */
	bool bIsPathCached = false;
	
	/** 파티클이 움직이게 하는 변수 */
	bool bIsGuideActive = false;
	
};
