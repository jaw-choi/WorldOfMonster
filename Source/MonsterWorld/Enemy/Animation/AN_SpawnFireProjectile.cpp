// Fill out your copyright notice in the Description page of Project Settings.

#include "Enemy/Animation/AN_SpawnFireProjectile.h"
#include "Common/CombatInterface.h"
#include "Kismet/KismetSystemLibrary.h"
#include "DrawDebugHelpers.h"
#include "NiagaraFunctionLibrary.h"

// 임팩트 프레임에 호출. MouthSocket 위치 기준 Radius 내 Pawn에게 Damage 적용
void UAN_SpawnFireProjectile::Notify(USkeletalMeshComponent* MeshComp, UAnimSequenceBase* Animation,
	const FAnimNotifyEventReference& EventReference)
{
	Super::Notify(MeshComp, Animation, EventReference);

	if (!MeshComp) return;

	AActor* Owner = MeshComp->GetOwner();
	if (!Owner) return;

	FVector Center = MouthSocketName.IsNone() ? Owner->GetActorLocation() : MeshComp->GetSocketLocation(MouthSocketName);

	//DrawDebugSphere(Owner->GetWorld(), Center, Radius, 24, FColor::Red, false, 0.5f, 0, 2.f);

	if (FireEffect)
	{
		UNiagaraFunctionLibrary::SpawnSystemAtLocation(Owner, FireEffect, Center);
	}

	TArray<AActor*> OverlappedActors;
	TArray<TEnumAsByte<EObjectTypeQuery>> ObjectTypes = {
		UEngineTypes::ConvertToObjectType(ECC_Pawn)
	};

	UKismetSystemLibrary::SphereOverlapActors(
		Owner,
		Center,
		Radius,
		ObjectTypes,
		nullptr,
		TArray<AActor*>{ Owner },
		OverlappedActors);

	for (AActor* Target : OverlappedActors)
	{
		if (ICombatInterface* CombatTarget = Cast<ICombatInterface>(Target))
		{
			CombatTarget->AttackDamageCheck(Damage, Owner);
		}
	}
}
