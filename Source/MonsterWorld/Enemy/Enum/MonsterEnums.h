#pragma once

UENUM(BlueprintType)
enum class EMonsterType : uint8
{
	None = 0,
	Toad,
	Scorpion,
	BossDragon
};

UENUM(BlueprintType)
enum class EActionState : uint8
{
	Locomotion = 0,
	Chase,
	Combat,
	Orbit,
	Death,
	Stunned,
	GettingUp,
	Spawning
};

UENUM(BlueprintType)
enum class EBossDragonState : uint8
{
	Born = 0,
	Chase,
	Combat,
	Groggy,
	Death
};

UENUM(BlueprintType)
enum class EMovementState : uint8
{
	Idle = 0,
	Walk, 
	Run
};