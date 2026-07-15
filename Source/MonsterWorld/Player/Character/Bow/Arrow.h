// Fill out your copyright notice in the Description page of Project Settings.

#pragma once

#include "CoreMinimal.h"
#include "GameFramework/Actor.h"
#include "Common/CombatInfo.h"

#include "NiagaraFunctionLibrary.h"
#include "NiagaraComponent.h"
#include "Arrow.generated.h"

UCLASS()
class MONSTERWORLD_API AArrow : public AActor
{
	GENERATED_BODY()
	
public:	
	// Sets default values for this actor's properties
	AArrow();

	// 충돌 컴포넌트
	UPROPERTY(VisibleAnywhere, Category = "Collision")
	class USphereComponent* CollisionComponent;

	// 투사체 이동 컴포넌트
	UPROPERTY(VisibleAnywhere, Category = "Movement")
	class UProjectileMovementComponent* ArrowMovement;

	//화살 메시를 담는 컴포넌트
	UPROPERTY(VisibleAnywhere, Category = "Visual")
	class UStaticMeshComponent* ArrowMeshComponent;
	
	UPROPERTY(VisibleAnywhere, BlueprintReadOnly, Category = "Visual|VFX")
	class UNiagaraComponent* TrailParticle;
	
	UPROPERTY(VisibleAnywhere, Category = "Owner")
	class AWOMCharacterBow* BowOwner;
	
	// 충돌 시 호출될 함수
	UFUNCTION()
	void OnHit(UPrimitiveComponent* HitComponent, AActor* OtherActor, UPrimitiveComponent* OtherComp, FVector NormalImpulse, const FHitResult& Hit);

	FORCEINLINE void SetDamageMultiplier(float InDamageMultiplier){AttackProfile.DamageMultiplier=InDamageMultiplier;}
	
	FORCEINLINE void SetMaxRange (float InMaxRange){MaxRange=InMaxRange;}
	
	void SetEnhancedArrow(float SpeedMultiplier, float ScaleMultiplier, FLinearColor TrailColor);
protected:
	// Called when the game starts or when spawned
	virtual void BeginPlay() override;

public:	
	// Called every frame
	virtual void Tick(float DeltaTime) override;
	
protected:
	UPROPERTY(EditAnywhere, BlueprintReadWrite, Category= "Combat")
	FAttackProfile AttackProfile;
	
	UPROPERTY(EditAnywhere, BlueprintReadOnly, Category = "Visual|VFX")
	class UNiagaraSystem* DefaultTrailSystem;

private:
	FVector SpawnLocation;
	
	UPROPERTY(EditAnywhere,BlueprintReadOnly, Category= "Combat",meta = (AllowPrivateAccess = "true"))
	float MaxRange = 1000.0f;
};
