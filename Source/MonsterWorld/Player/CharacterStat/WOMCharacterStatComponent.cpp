// Fill out your copyright notice in the Description page of Project Settings.


#include "Player/CharacterStat/WOMCharacterStatComponent.h"

#include "NiagaraComponent.h"
#include "NiagaraFunctionLibrary.h"
#include "NiagaraSystem.h"
#include "Player/Character/WOMCharacterBase.h"
#include "Player/GameData/WOMCharacterUtil.h"
#include "GameData/WOMGameSingleton.h"

// Sets default values for this component's properties
UWOMCharacterStatComponent::UWOMCharacterStatComponent()
{
	// Set this component to be initialized when the game starts, and to be ticked every frame.  You can turn these features
	// off to improve performance if you don't need them.
	PrimaryComponentTick.bCanEverTick = false;

	bWantsInitializeComponent = true;
}

void UWOMCharacterStatComponent::InitializeComponent()
{
	Super::InitializeComponent();
}

void UWOMCharacterStatComponent::SetBaseStat(const EWOMCharacterType& CharacterType)
{
	SetCharacterTypeStat(CharacterType);
	SetHP(Stat.MaxHp);
	SetStamina(Stat.MaxStamina);
}

void UWOMCharacterStatComponent::SetLoadedStat(const FCharacterSaveData& SaveData)
{
	Stat = SaveData.SavedCharacterStat;
	SetHP(SaveData.CurrentHP);
	SetStamina(SaveData.CurrentStamina);

	for (auto& Pair : SaveData.SavedBuffs)
	{
		EItemEffectType BuffType = Pair.Key;
		FSaveBuffInfo SavedInfo = Pair.Value;

		// 🌟 기존 코드와 100% 동일한 델리게이트 바인딩 패턴 적용
		FTimerDelegate TimerDelegate;
		TimerDelegate.BindUObject(this, &UWOMCharacterStatComponent::RemoveStatBuff, BuffType);

		// 저장되어 있던 수치(AppliedValue)로 구조체 초기화
		FActiveBuffInfo NewBuffInfo(SavedInfo.AppliedValue);

		// Duration(전체 시간) 대신 세이브 데이터에 보관해둔 'RemainingTime(남은 시간)'을 세팅합니다.
		GetWorld()->GetTimerManager().SetTimer(
			NewBuffInfo.TimerHandle,
			TimerDelegate,
			SavedInfo.RemainingTime, // 이어서 흘러갈 남은 시간
			false
		);

		// 런타임 관리 맵(ActiveBuffs)에 최종 등록
		ActiveBuffs.Add(BuffType, NewBuffInfo);
	}
}

void UWOMCharacterStatComponent::SetHP(float NewHP)
{
	// 현재 체력 값 갱신
	CurrentHP = FMath::Clamp<float>(NewHP, 0.0f, Stat.MaxHp);

	// 체력 변경 이벤트 발행
	OnHPChanged.Broadcast(CurrentHP);
}

void UWOMCharacterStatComponent::SetStamina(float NewStamina)
{
	// 현재 스테미나 값 갱신
	CurrentStamina = FMath::Clamp<float>(NewStamina, 0.0f, Stat.MaxStamina);

	// 스테미나 변경 이벤트 발행
	OnStaminaChanged.Broadcast(CurrentStamina);
}

void UWOMCharacterStatComponent::ApplyDamage(float InDamage)
{
	// 대미지 처리
	// 변경 여부를 확인하기 위해 대미지 처리 전 값 저장
	const float PrevHP = CurrentHP;
	// 대미지 값 가져오기
	const float ActualDamage = FMath::Clamp<float>(InDamage, 0.0f, Stat.MaxHp);

	// 대미지 처리
	SetHP(PrevHP - ActualDamage);
	//CurrentHp = FMath::Clamp<float>(PrevHp - ActualDamage, 0.0f, MaxHp);

	// 죽었는지 여부 (체력이 0인지) 확인
	// 오차 범위
	if (CurrentHP <= KINDA_SMALL_NUMBER)
	{
		// 체력을 모두 소진했다(죽음)는 이벤트 발행
		OnHPZero.Broadcast();
	}
}

void UWOMCharacterStatComponent::PlayVFX(TSoftObjectPtr<class UNiagaraSystem> InVFX)
{
	UNiagaraComponent* NewVFX = nullptr;
	UNiagaraSystem* ItemVFX = UWOMGameSingleton::Get().GetOrLoadObject<UNiagaraSystem>(
		FName(InVFX.ToSoftObjectPath().ToString()));

	if (ItemVFX && GetOwner())
	{
		ACharacter* OwnerCharacter = Cast<ACharacter>(GetOwner());
		USceneComponent* AttachTarget = OwnerCharacter ? OwnerCharacter->GetMesh() : GetOwner()->GetRootComponent();
		
		if (AttachTarget)
		{
			NewVFX = UNiagaraFunctionLibrary::SpawnSystemAttached(
				ItemVFX,
				AttachTarget,
				NAME_None, //FName(TEXT("ik_foot_root")),
				FVector::ZeroVector,
				FRotator::ZeroRotator,
				EAttachLocation::SnapToTarget,
				true // 끝나면 자동 파괴
			);
			
			if (NewVFX)
			{
				NewVFX->SetUsingAbsoluteRotation(true);
			}
		}
	}
}

void UWOMCharacterStatComponent::SetCharacterTypeStat(EWOMCharacterType InCharacterType)
{
	// 스탯 데이터 설정
	Stat = UWOMGameSingleton::Get().GetCharacterStat(InCharacterType);

	// 확인
	ensureAlways(Stat.MaxHp > 0.0f);
}


bool UWOMCharacterStatComponent::ApplyStatBuff(FWOMItemData ItemData)
{
	EItemEffectType BuffType = ItemData.EffectType;
	float BuffValue = ItemData.EffectValue;
	float Duration = ItemData.EffectDuration;

	// 이미 같은 종류의 버프가 돌고 있다면 리턴 (중복 방지)
	if (ActiveBuffs.Contains(BuffType))
	{
		//UE_LOG(LogTemp, Warning, TEXT("이미 해당 버프가 적용 중입니다!"));
		UWOMGameSingleton::Get().AddLogOnHUD(TEXT("이미 해당 버프가 적용 중입니다!"));
		return false;
	}

	// 스탯 증가 적용
	switch (BuffType)
	{
	case EItemEffectType::BuffMaxHP:
		Stat.MaxHp += BuffValue;
		OnMaxHPChanged.Broadcast(Stat.MaxHp);

		SetHP(Stat.MaxHp);
		OnHPChanged.Broadcast(CurrentHP);
		break;

	case EItemEffectType::BuffMaxStamina:
		Stat.MaxStamina += BuffValue;
		OnMaxStaminaChanged.Broadcast(Stat.MaxStamina);

		SetStamina(Stat.MaxStamina);
		OnStaminaChanged.Broadcast(CurrentStamina);
		break;

	case EItemEffectType::BuffAttack:
		Stat.Attack += BuffValue;
		break;

	case EItemEffectType::BuffAttackSpeed:
		Stat.AttackSpeed *= BuffValue;
		break;

	case EItemEffectType::BuffDefense:
		Stat.Defense *= BuffValue;
		break;

	// 사용하지 않는 아이템 효과 타입
	case EItemEffectType::None:
		break;
	case EItemEffectType::RecoverHP:
		break;
	}

	PlayVFX(ItemData.ItemVFX);

	UWOMGameSingleton::Get().AddLogOnHUD(ItemData.Description.ToString());

	// 타이머 델리게이트 생성 
	// 어떤 버프가 끝났는지 콜백에 알려주기 위해 BuffType을 같이 묶어서 넘김
	FTimerDelegate TimerDelegate;
	TimerDelegate.BindUObject(this, &UWOMCharacterStatComponent::RemoveStatBuff, BuffType);

	// 타이머 실행 및 정보 저장
	FActiveBuffInfo NewBuffInfo(BuffValue);

	GetWorld()->GetTimerManager().SetTimer(
		NewBuffInfo.TimerHandle,
		TimerDelegate,
		Duration,
		false
	);

	// 맵에 등록
	ActiveBuffs.Add(BuffType, NewBuffInfo);

	// 성공적으로 적용됨
	return true;
}

void UWOMCharacterStatComponent::RemoveAllBuffs()
{
	UWorld* World = GetWorld();
	if (!World)
	{
		UE_LOG(LogTemp, Warning, TEXT("World is NULL"));
		return;
	}

	FTimerManager& TimerManager = World->GetTimerManager();

	//UE_LOG(LogTemp, Log, TEXT("캐릭터 사망: 모든 버프 해제 프로세스를 시작합니다. (현재 버프 개수: %d)"), ActiveBuffs.Num());

	// TMap 순회 (Key: BuffType, Value: BuffInfo)
	while (ActiveBuffs.Num() > 0)
	{
		auto It = ActiveBuffs.CreateIterator();

		EItemEffectType BuffType = It.Key();
		FActiveBuffInfo& BuffInfo = It.Value();

		// 타이머 매니저에서 해당 핸들 해제 (더 이상 RemoveStatBuff가 자동으로 호출되지 않음)
		if (BuffInfo.TimerHandle.IsValid())
		{
			TimerManager.ClearTimer(BuffInfo.TimerHandle);
		}

		// 수동으로 스탯 원상복구 함수 호출
		// 기존에 등록된 버프 값을 역으로 빼주거나, 내부 로직에 맞춰 수동 제거를 수행합니다.
		RemoveStatBuff(BuffType);
	}

	// 모든 버프의 연결고리가 끊겼으므로 맵을 깨끗하게 비웁니다.
	ActiveBuffs.Empty();

	//UE_LOG(LogTemp, Log, TEXT("모든 버프가 성공적으로 클리어되었습니다."));
}

void UWOMCharacterStatComponent::RemoveStatBuff(EItemEffectType BuffType)
{
	// 맵에서 해당 버프 정보를 찾기
	if (FActiveBuffInfo* BuffInfo = ActiveBuffs.Find(BuffType))
	{
		FString LogMessage;

		// 저장해뒀던 수치만큼 스탯을 다시 빼기 (원상복구)
		switch (BuffType)
		{
		case EItemEffectType::BuffMaxHP:
			Stat.MaxHp -= BuffInfo->AppliedValue;
			OnMaxHPChanged.Broadcast(Stat.MaxHp);

			SetHP(CurrentHP);
			OnHPChanged.Broadcast(CurrentHP);

			LogMessage = TEXT("최대 체력 증가 ");
			break;

		case EItemEffectType::BuffMaxStamina:
			Stat.MaxStamina -= BuffInfo->AppliedValue;
			OnMaxStaminaChanged.Broadcast(Stat.MaxStamina);

			SetStamina(CurrentStamina);
			OnStaminaChanged.Broadcast(CurrentStamina);

			LogMessage = TEXT("최대 스태미나 증가 ");
			break;

		case EItemEffectType::BuffAttack:
			Stat.Attack -= BuffInfo->AppliedValue;

			LogMessage = TEXT("공격력 증가 ");
			break;

		case EItemEffectType::BuffAttackSpeed:
			Stat.AttackSpeed /= BuffInfo->AppliedValue;

			LogMessage = TEXT("공격속도 증가 ");
			break;

		case EItemEffectType::BuffDefense:
			Stat.Defense /= BuffInfo->AppliedValue;

			LogMessage = TEXT("방어력 증가 ");
			break;

		case EItemEffectType::None:
			break;
		case EItemEffectType::RecoverHP:
			break;
		}

		// 관리 맵에서 제거 (이제 다시 아이템을 먹을 수 있는 상태가 됨)
		ActiveBuffs.Remove(BuffType);

		LogMessage = LogMessage + TEXT("버프 종료");
		UWOMGameSingleton::Get().AddLogOnHUD(LogMessage);
	}
}
