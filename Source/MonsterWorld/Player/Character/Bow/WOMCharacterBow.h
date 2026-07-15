// Fill out your copyright notice in the Description page of Project Settings.

#pragma once

#include "CoreMinimal.h"
#include "Player/Character/WOMCharacterBase.h"
#include "Arrow.h"
#include "WOMCharacterBow.generated.h"

/**
 * 
 */
UCLASS(Blueprintable, BlueprintType)
class MONSTERWORLD_API AWOMCharacterBow : public AWOMCharacterBase
{
	GENERATED_BODY()
	
public:
	AWOMCharacterBow();
	
	virtual void Tick(float DeltaSeconds) override;
	
	void SetAimWidget(class UWOMHUDWidget* Widget);
	
	virtual void UpdateComboUI() override;
	
	void NotifyFireArrow3();
protected:
	virtual void BeginPlay() override;
	
	virtual void SetupPlayerInputComponent(UInputComponent* PlayerInputComponent) override;

	// 콤보 공격 처리 함수.
protected:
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
	
	// 즉시 전이 함수
	void ForceComboTransition(EAttackInputType InputType);
	
	//피격 애니메이션 재생함수
	virtual void PlayHitAnimation(const AActor* DamageCauser) override;
	
	// 입력 바인딩 함수
protected:
	// 우클릭 누름 함수	
	void RightAttackPressed();
	
	//우클릭 뗌 함수
	void RightAttackReleased();
	
	// 좌클릭 공격 함수
	void LeftAttackPressed();
	
	//좌클릭 똄 함수
	void LeftAttackReleased();

	//Ctrl 누름 함수
	void CtrlPressed();
	
	//Ctrl + 좌클릭 누름 함수
	void CtrlLeftClickPressed();
	
	//Ctrl + 좌클릭 누름 함수
	void SpaceBarPressed();
	
	//조준시 aim 회전 반영 함수
	void UpdateAimRotation();
	
	//화살 발사 함수
	void FireArrow();
	
	//이동 관련 함수
	void BowMove(const FInputActionValue &Value);
	
	//아무것도 안하는 함수
	void Dodge();
	
	//이동 입력에 맞게 섹션 이름 반환하는 함수
	FName CalculateInputDirectionSection();
	
protected:
	// 좌클릭 입력
	UPROPERTY(VisibleAnywhere, Category = "Input", BlueprintReadOnly)
	TObjectPtr<UInputAction> LeftAttackAction;

	// 우클릭 입력
	UPROPERTY(VisibleAnywhere, Category = "Input", BlueprintReadOnly)
	TObjectPtr<UInputAction> RightAttackAction;

	//Ctrl입력
	UPROPERTY(VisibleAnywhere, Category = "Input", BlueprintReadOnly)
	TObjectPtr<UInputAction> CtrlAction;
	
	//Ctrl + 좌클릭 입력
	UPROPERTY(VisibleAnywhere, Category = "Input", BlueprintReadOnly)
	TObjectPtr<UInputAction> CtrlLeftClickAction;
	
	//스페이스 바입력
	UPROPERTY(VisibleAnywhere, Category = "Input", BlueprintReadOnly)
	TObjectPtr<UInputAction> DashAction;
	
	//우클릭 홀딩중을 나타내는 부울형
	UPROPERTY(VisibleAnywhere, Category = "Attack")
	bool bIsAimming = false ;
	
	UPROPERTY(VisibleAnywhere, Category = "Attack")
	bool bIsCasting = false ;
	
	UPROPERTY(EditAnywhere, Category = "Attack")
	TSubclassOf<AArrow> ArrowClass;
	
	//에임중 이동속도
	UPROPERTY(VisibleAnywhere, BlueprintReadOnly, Category = "Movement")
	float AimWalkSpeed = 300.0f;
	
	//현재 입력
	UPROPERTY(VisibleAnywhere, Category = "Movement")
	FVector2D CurrentBowMoveInput;

protected:
	// 콤보 액션 처리 데이터.
	UPROPERTY(EditAnywhere, BlueprintReadWrite, Category = "Attack")
	TObjectPtr<class UWOM_Bow_ComboActionData> ComboActionData;
	
	//조준 회전 값
	UPROPERTY(VisibleAnywhere,BlueprintReadOnly, Category = "Attack")
	 FRotator AimPitch;
	
	// 에디터에서 할당할 위젯 클래스
	UPROPERTY(EditAnywhere, Category = "UI")
	TObjectPtr<class UWOMHUDWidget> HUDWidget;
	
	UPROPERTY()
	TObjectPtr<UCameraShakeBase> ActiveCastingShake;

	// 캐스팅 시작 시간을 기록할 변수
	float CastingStartTime = 0.0f;

	// 최대 충전 시간 (예: 2초 동안 모으면 풀충전)
	UPROPERTY(EditAnywhere, BlueprintReadWrite, Category = "Combat")
	float MaxChargeTime = 2.0f;

	// 최대 충전 시 보너스 배율 (예: 기본 1.0배 + 보너스 2.0배 = 총 3.0배)
	UPROPERTY(EditAnywhere, BlueprintReadWrite, Category = "Combat")
	float MaxChargeBonusMultiplier = 2.0f;
	
	UPROPERTY(EditAnywhere, BlueprintReadWrite, Category = "Combat")
	float CurrentArrowMultiplier = 1.0f;
	
protected:
	// 무기 메시
	UPROPERTY(VisibleAnywhere, Category = "Weapon")
	TSoftObjectPtr<UStaticMesh> QuiverMesh;
	
	// 보조무기 스켈레탈 메시 (왼손)
	UPROPERTY(VisibleAnywhere, BlueprintReadOnly, Category = "Weapon")
	TObjectPtr<class UStaticMeshComponent> Quiver;
	
protected:
	// 대검과 동일한 쉐이크 에셋을 담아둘 공용 변수
	UPROPERTY(Transient)
	TSubclassOf<class UCameraShakeBase> BowCommonShakeClass;

	// 현재 재생 중인 차징 루프 쉐이크 인스턴스 포인터
	UPROPERTY(Transient)
	TObjectPtr<UCameraShakeBase> ActiveBowShake;

	// 대검과 똑같은 경로를 FName으로 명시 (가독성용)
	UPROPERTY(VisibleAnywhere, Category = "Camera Shake")
	FName CS_AttackPath = TEXT("/Game/Player/CameraShake/CShake_BowCasting.CShake_BowCasting_C");

private:
	// 내부 헬퍼 함수
	void PlayBowCameraShake(TSubclassOf<UCameraShakeBase> ShakeClass, bool bIsLooping = false);
	void StopChargingShake();
};
