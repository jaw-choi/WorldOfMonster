// Fill out your copyright notice in the Description page of Project Settings.

#pragma once

#include "CoreMinimal.h"
#include "Components/ActorComponent.h"
#include "Common/CombatInfo.h"
#include "WOMPlayerCombatSystem.generated.h"


UCLASS( ClassGroup=(Custom), meta=(BlueprintSpawnableComponent) )
class MONSTERWORLD_API UWOMPlayerCombatSystem : public UActorComponent
{
	GENERATED_BODY()

public:	
	// Sets default values for this component's properties
	UWOMPlayerCombatSystem();

	// Called when the game starts
	virtual void BeginPlay() override;
	
	// Called every frame
	virtual void TickComponent(float DeltaTime, ELevelTick TickType, FActorComponentTickFunction* ThisTickFunction) override;

	// ANS_CollisionHitCheck의 Tick마다 호출되어,
	// SweepMultiByObjectType을 통해 Set에 충돌한 액터를 저장하는 함수 
	void TriggerHitCheck(const FAttackProfile& AttackProfile);
	
	// ANS_CollisionHitCheck 가 종료될때 호출되며 Set배열에 있는 액터들에게 데미지 전달
	void ApplyDamageToActors(AActor* InActor, const FAttackProfile& AttackProfile);
	
	//화살 맞은 녀석을 HitActors 목록에 강제로 추가
	void AddHitActor(AActor* Actor);

	void ResetHitActors();
	
	// ANS_WOMParryCheck 의 Tick 마다 호출되어, 패링 요청하는 함수
	void TriggerParryCheck();
	
	// 액터에게 패링처리 요청
	bool ApplyParryToEnemies(AActor* TargetActor);
	
protected:
	UPROPERTY(VisibleAnywhere, BlueprintReadOnly, Category="Weapon")
	TObjectPtr<class UStaticMeshComponent> WeaponMesh;
	
	UPROPERTY(VisibleAnywhere, BlueprintReadOnly, Category="Character")
	TObjectPtr<class AWOMCharacterBase> PlayerCharacter;

	UPROPERTY(VisibleAnywhere, BlueprintReadOnly, Category= "Collision")
	TSet<TObjectPtr<AActor>> HitActors;
	
	// 방패 패링용
protected:
	UPROPERTY(VisibleAnywhere, BlueprintReadOnly, Category="Weapon")
	TObjectPtr<class UStaticMeshComponent> ShieldMesh;

};
