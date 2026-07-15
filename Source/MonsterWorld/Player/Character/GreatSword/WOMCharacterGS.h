// Fill out your copyright notice in the Description page of Project Settings.

#pragma once

#include "CoreMinimal.h"
#include "Player/Character/WOMCharacterBase.h"
#include  "GameFramework/RootMotionSource.h"
#include "WOMCharacterGS.generated.h"


/**
 * 
 */
UCLASS()
class MONSTERWORLD_API AWOMCharacterGS : public AWOMCharacterBase
{
	GENERATED_BODY()
	
public:
	AWOMCharacterGS();
	
	void PlayAttackCameraShake() override;
	
	virtual void UpdateComboUI() override;
	
	FORCEINLINE float GetDamageMultiplier() const { return CurrentDamageMultiplier; }
	
protected:
	virtual void BeginPlay() override;
	
	virtual void SetupPlayerInputComponent(UInputComponent* PlayerInputComponent) override;
	
	// 콤보 공격 처리 함수.
	// 공격을 처음 시작할 때와 콤보 액션을 진행할 때 실행.
	void ProcessComboCommand(EAttackInputType InputType);
	
	// 애니메이션 재생 및 타이머 설정을 담당하는 함수
	void ExecuteComboState();
	
	//몽타주 재생 종료시 호출할 함수(델리게이트와 연동)
	void ComboActionEnd(UAnimMontage* TargetMontage, bool bInterrupted);
	
	// 콤보 타이머 설정 함수.
	void SetComboCheckTimer(float EffectiveFrame);
	
	// 콤보 타이밍 처리 함수.
	// 타이머를 설정하고, 설정한 시간을 지나면 실행.
	// 시간 전에 공격 입력이 제대로 들어왔는지 확인.
	void ComboCheck();
	
	virtual void Tick(float DeltaSeconds) override;
	
protected:
	//공격 함수	
	void LeftAttackPressed();
	
	void LeftAttackReleased();
	
	void RightAttackPressed();
	
	void ApplyAttackDash(float Duration, float Distance);

	// 피격 관련 함수
protected:
	// 피격 애니메이션 재생 함수
	virtual void PlayHitAnimation(const AActor* DamageCauser) override;
	
protected:
	//좌클릭 입력
	UPROPERTY(VisibleAnywhere, Category = Input, BlueprintReadOnly)
	TObjectPtr<UInputAction> LeftAttackAction;
	
	//좌클릭 홀딩중을 나타내는 부울형
	UPROPERTY(VisibleAnywhere, Category = "Attack")
	bool bIsLeftAttackHeld = false;
	
	//우클릭 입력
	UPROPERTY(VisibleAnywhere, Category = Input, BlueprintReadOnly)
	TObjectPtr<UInputAction> RightAttackAction;
	
	UPROPERTY(VisibleAnywhere, Category = "Dash")
	uint8 bIsTackle : 1;
	
	// 캐스팅 시작 시간 기록
	float CastingStartTime = 0.0f;
    
	// 현재 적용될 대미지 배율
	float CurrentDamageMultiplier = 1.0f;

	// 최대 차징 시간 (예: 2초)
	const float MaxChargeTime = 2.0f;
	
protected:
	// 콤보 액션 처리 데이터.
	UPROPERTY(EditAnywhere, BlueprintReadWrite, Category = Attack)
	TObjectPtr<class UWOM_GS_ComboActionData> ComboActionData;

	// 캐릭터의 공격이 적에게 맞을 때 플레이할 카메라 쉐이크 경로
	UPROPERTY(VisibleAnywhere, Category = "Camera Shake")
	FName CS_AttackPath = TEXT("/Game/Player/CameraShake/CShake_GSAttack.CShake_GSAttack_C");
	
};
