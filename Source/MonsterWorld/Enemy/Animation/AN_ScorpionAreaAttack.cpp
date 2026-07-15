// Fill out your copyright notice in the Description page of Project Settings.

#include "Enemy/Animation/AN_ScorpionAreaAttack.h"
#include "Common/CombatInterface.h"
#include "Kismet/KismetSystemLibrary.h"
#include "DrawDebugHelpers.h"

// 임팩트 프레임에 호출. 스콜피온 위치 기준 Radius 내 모든 Pawn에게 Damage 적용
void UAN_ScorpionAreaAttack::Notify(USkeletalMeshComponent* MeshComp, UAnimSequenceBase* Animation,
	const FAnimNotifyEventReference& EventReference)
{
	Super::Notify(MeshComp, Animation, EventReference);

	if (!MeshComp) return;

	AActor* Owner = MeshComp->GetOwner();
	if (!Owner) return;

	TArray<AActor*> OverlappedActors;
	TArray<TEnumAsByte<EObjectTypeQuery>> ObjectTypes = {
		UEngineTypes::ConvertToObjectType(ECC_Pawn)
	};

	UKismetSystemLibrary::SphereOverlapActors(
		Owner,
		Owner->GetActorLocation(),
		Radius,
		ObjectTypes,
		nullptr,
		TArray<AActor*>{ Owner },
		OverlappedActors);

	//DrawDebugSphere(Owner->GetWorld(), Owner->GetActorLocation(), Radius, 24, FColor::Red, false, 0.5f, 0, 2.f);

	for (AActor* Target : OverlappedActors)
	{
		if (ICombatInterface* CombatTarget = Cast<ICombatInterface>(Target))
		{
			CombatTarget->AttackDamageCheck(Damage, Owner);
		}
	}
}
