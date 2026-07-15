// Fill out your copyright notice in the Description page of Project Settings.

#pragma once

#include "CoreMinimal.h"
#include "Components/ActorComponent.h"
#include "AC_BossDragonAttack.generated.h"


class UNiagaraComponent;
class AWOMBossDragon;

UCLASS( Abstract)
class MONSTERWORLD_API UAC_BossDragonAttack : public UActorComponent
{
	GENERATED_BODY()

public:	
	// Sets default values for this component's properties
	UAC_BossDragonAttack();
public:
	void Init(AWOMBossDragon* Dragon) { OwnerDragon = Dragon; }
public:
	virtual void StartAttack(){}
	virtual void EndAttack(){}
	virtual void TickAttack(float DeltaTime){}
	virtual void OnNotify(FName NotifyName){}
	// 💡 블루프린트 클래스의 디폴트 데이터(CDO)를 내 인스턴스에 복사해오는 가상 함수
	virtual void InitializeFromClassDefaults(TSubclassOf<UAC_BossDragonAttack> AttackClass) {}
protected:
	UPROPERTY()
	AWOMBossDragon* OwnerDragon;
	UPROPERTY()
	UNiagaraComponent* NiagaraComponent;
};
