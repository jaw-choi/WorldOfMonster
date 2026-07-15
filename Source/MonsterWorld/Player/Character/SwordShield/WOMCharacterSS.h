// Fill out your copyright notice in the Description page of Project Settings.

#pragma once

#include "CoreMinimal.h"
#include "Player/Character/WOMCharacterBase.h"
#include "WOMCharacterSS.generated.h"

/**
 * 
 */
UCLASS()
class MONSTERWORLD_API AWOMCharacterSS : public AWOMCharacterBase
{
	GENERATED_BODY()
	
public:
	AWOMCharacterSS();
	
	virtual void PlayAttackCameraShake() override;
	
	virtual void UpdateComboUI() override;

protected:
	virtual void BeginPlay() override;
	
	virtual void Tick( float DeltaTime ) override;
	
	virtual void SetupPlayerInputComponent(UInputComponent* PlayerInputComponent) override;

	// 콤보 공격 처리 함수.
protected:
	// 공격을 처음 시작할 때와 콤보 액션을 진행할 때 실행.
	void ProcessComboCommand(EAttackInputType InputType);

	// 콤보 공격이 시작될 때 실행할 함수.
	void ComboActionBegin(EAttackInputType FirstInput);
	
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
	
	// 즉시 전이 함수
	void ForceComboTransition(EAttackInputType InputType);
	
	// 피격 관련 함수
protected:
	// 피격 애니메이션 재생 함수
	virtual void PlayHitAnimation(const AActor* DamageCauser) override;
	
	void RootMotionSwitch(bool IsOn);
	
	// 입력 바인딩 함수
protected:
	// 우클릭 공격 함수	
	void RightAttackPressed();
	
	// 좌클릭 공격 함수
	void LeftAttackPressed();
	
	// Ctrl 입력 함수
	void GuardPressed();
	
	// Ctrl 해제 함수
	void GuardReleased();
	
public:
	// 가드 피격 종료 함수
	void GuardHitEnd();
	
	// 패링 함수
	void ParrySucceed();
	
protected:
	// 좌클릭 입력
	UPROPERTY(VisibleAnywhere, Category = "Input", BlueprintReadOnly)
	TObjectPtr<UInputAction> LeftAttackAction;

	// 우클릭 입력
	UPROPERTY(VisibleAnywhere, Category = "Input", BlueprintReadOnly)
	TObjectPtr<UInputAction> RightAttackAction;
	
	// 가드 (Ctrl) 입력
	UPROPERTY(VisibleAnywhere, Category = "Input", BlueprintReadOnly)
	TObjectPtr<UInputAction> GuardAction;
	
protected:

	// 콤보 액션 처리 데이터.
	UPROPERTY(EditAnywhere, BlueprintReadWrite, Category = "Attack")
	TObjectPtr<class UWOM_SS_ComboActionData> ComboActionData;
	
	// 가드 중인지 나타내는 변수
	UPROPERTY(VisibleAnywhere, Category = "Attack")
	bool bIsGuard = false;
	
	// 가드 피격 당한 후 인지 나타내는 변수
	UPROPERTY(VisibleAnywhere, Category = "Attack")
	bool bIsGuardHit = false;
	
	// 패링 중인지 알려주는 함수
	UPROPERTY(VisibleAnywhere, Category = "Attack")
	bool bIsParrying = false;
	
	// 가드 시 증가되는 방어력
	const float GuardDefense = 1.7f;
	
protected:
	// 캐릭터의 공격이 적에게 맞을 때 플레이할 카메라 쉐이크 경로
	UPROPERTY(VisibleAnywhere, Category = "Camera Shake")
	FName CS_AttackPath = TEXT("/Game/Player/CameraShake/CShake_Attack.CShake_Attack_C");

};
