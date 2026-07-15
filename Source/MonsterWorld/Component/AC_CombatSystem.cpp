// Fill out your copyright notice in the Description page of Project Settings.


#include "Component/AC_CombatSystem.h"
#include "GameFramework/Character.h"
#include "Common/CombatInterface.h"

UAC_CombatSystem::UAC_CombatSystem()
{
	CanParry = false;
}

void UAC_CombatSystem::BeginPlay()
{
	Super::BeginPlay();
	
	Character = Cast<ACharacter>(GetOwner());
	if (Character == nullptr)
	{
		UE_LOG(LogTemp, Warning, TEXT("Character not found"));
	}
	Mesh = Character->GetMesh();
	if (Mesh == nullptr)
	{
		UE_LOG(LogTemp, Warning, TEXT("Mesh not found"));
	}
	CanParry = false;
}

void UAC_CombatSystem::TickComponent(float DeltaTime, ELevelTick TickType, FActorComponentTickFunction* ThisTickFunction)
{
	Super::TickComponent(DeltaTime, TickType, ThisTickFunction);
}

void UAC_CombatSystem::ClearHitActors()
{
	HitActors.Empty();
}

void UAC_CombatSystem::TriggerHitCheck(const FAttackProfile& AttackProfile)
{
	FCollisionQueryParams QueryParams;
	QueryParams.AddIgnoredActor(GetOwner());
	
	FVector StartLocation = FVector::ZeroVector;
	FVector EndLocation = FVector::ZeroVector;
	float fRadius = AttackProfile.HitSphereRadius;
	
	//get start location
	if (Mesh && Mesh->DoesSocketExist(AttackProfile.StartSocket))
	{
		StartLocation = Mesh->GetSocketLocation(AttackProfile.StartSocket);
	}
	
	//get end location
	if (Mesh && Mesh->DoesSocketExist(AttackProfile.EndSocket))
	{
		EndLocation = Mesh->GetSocketLocation(AttackProfile.EndSocket);
	}

	//convert to physics query parameter
	FCollisionObjectQueryParams ObjectParams;
	for (auto& objType : AttackProfile.HittableObjectTypes)
	{
		ObjectParams.AddObjectTypesToQuery(UEngineTypes::ConvertToCollisionChannel(objType));
	}
	
	TArray<FHitResult> HitResults;
	bool isHit = GetWorld()->SweepMultiByObjectType(
		HitResults, 
		StartLocation,
		EndLocation,
		FQuat::Identity,
		ObjectParams,
		FCollisionShape::MakeSphere(fRadius),
		QueryParams);

	FColor LineColor = isHit ? FColor::Green : FColor::Red;
    
	// 1. Draw the Capsule representing the sweep path
	//DrawDebugCapsule(
	//	GetWorld(), 
	//	(StartLocation + EndLocation) * 0.5f, 
	//	FVector::Dist(StartLocation, EndLocation) * 0.5f + fRadius, 
	//	fRadius, 
	//	FRotationMatrix::MakeFromZ(EndLocation - StartLocation).ToQuat(), 
	//	LineColor,
	//	false, 
	//	1.0f);
	
	if (isHit)
	{
		for (const FHitResult& HitResult : HitResults)
		{
			if (AActor* Actor = HitResult.GetActor())
			{
				if (!HitActors.Contains(Actor))
				{
					HitActors.Add(Actor);
					//DrawDebugSphere(GetWorld(), HitResult.ImpactPoint, 10.0f, 12, FColor::Cyan, false, 1.0f);
					if (ICombatInterface* Target = Cast<ICombatInterface>(Actor))
					{
						Target->AttackDamageCheck(AttackProfile.BaseDamage, Character);
					}
				}
			}
		}
	}
}

