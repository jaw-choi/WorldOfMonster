#pragma once

#include "CoreMinimal.h"
#include "Engine/DataTable.h"
#include "BossDragonAttackData.generated.h"

UENUM(BlueprintType)
enum class EAttackMontageType : uint8
{
	Single = 0,	//single played anim
	Sectioned	//Start-Loop-End sequence
};

UENUM(BlueprintType)
enum class EBossDragonAttackType : uint8
{
	SwingLeft,
	SwingRight,
	SlamLeft,
	SlamRight,
	SlamLeft_Far,
	SlamRight_SwingRight,
	SwingRight_SlamRight,
	TailLeft,
	TailRight,
	Roar,
	Charge,
	JumpAttack,
	FlyDash,
	Breath,
	Combo1,
	Combo2,
};

USTRUCT(BlueprintType)
struct FBossAttackData : public FTableRowBase
{
	GENERATED_BODY()
public:
	UPROPERTY(EditAnywhere, BlueprintReadWrite)
	EBossDragonAttackType AttackType;
	UPROPERTY(EditAnywhere, BlueprintReadWrite)
	EAttackMontageType MontageType;
	UPROPERTY(EditAnywhere, BlueprintReadWrite)
	UAnimMontage* AttackMontage;
	UPROPERTY(EditAnywhere, BlueprintReadWrite)
	TSubclassOf<class UAC_BossDragonAttack> AttackComponentClass;
	UPROPERTY(EditAnywhere, BlueprintReadWrite)
	float BaseDamage = 10.f;
	UPROPERTY(EditAnywhere, BlueprintReadWrite)
	float MinAttackRange = 100.f;
	UPROPERTY(EditAnywhere, BlueprintReadWrite)
	float MaxAttackRange = 200.f;
	UPROPERTY(EditAnywhere, BlueprintReadWrite)
	float SectionedAttackEndDelay = 0.f;
};
