// Fill out your copyright notice in the Description page of Project Settings.

#include "Enemy/Animation/ANS_SpawnFireProjectile.h"
#include "NiagaraFunctionLibrary.h"
#include "NiagaraComponent.h"
#include "Common/CombatInterface.h"
#include "Kismet/KismetSystemLibrary.h"
#include "DrawDebugHelpers.h"

void UANS_SpawnFireProjectile::NotifyBegin(USkeletalMeshComponent* MeshComp, UAnimSequenceBase* Animation,
	float TotalDuration, const FAnimNotifyEventReference& EventReference)
{
	Super::NotifyBegin(MeshComp, Animation, TotalDuration, EventReference);

	if (!MeshComp || !FireEffect) return;
	AActor* Owner = MeshComp->GetOwner();
	if (!Owner) return;

	const FVector StartLoc = MeshComp->DoesSocketExist(StartSocketName)
		? MeshComp->GetSocketLocation(StartSocketName)
		: Owner->GetActorLocation();

	const FVector EndLoc = MeshComp->DoesSocketExist(EndSocketName)
		? MeshComp->GetSocketLocation(EndSocketName)
		: Owner->GetActorLocation() + Owner->GetActorForwardVector() * 300.f;

	const FRotator FireRotation = (EndLoc - StartLoc).GetSafeNormal().Rotation();

	UNiagaraComponent* NiagaraComp = UNiagaraFunctionLibrary::SpawnSystemAtLocation(
		Owner, FireEffect, StartLoc, FireRotation);

	ActiveEffects.Add(MeshComp, NiagaraComp);
	HitActorsMap.Add(MeshComp, TSet<AActor*>());
	ElapsedMap.Add(MeshComp, 0.f);
	DurationMap.Add(MeshComp, TotalDuration);
}

void UANS_SpawnFireProjectile::NotifyTick(USkeletalMeshComponent* MeshComp, UAnimSequenceBase* Animation,
	float FrameDeltaTime, const FAnimNotifyEventReference& EventReference)
{
	Super::NotifyTick(MeshComp, Animation, FrameDeltaTime, EventReference);

	if (!MeshComp) return;
	AActor* Owner = MeshComp->GetOwner();
	if (!Owner) return;

	float& Elapsed = ElapsedMap.FindOrAdd(MeshComp);
	Elapsed += FrameDeltaTime;

	const float Duration = DurationMap.FindRef(MeshComp);
	const float Alpha = Duration > 0.f ? FMath::Clamp(Elapsed / Duration, 0.f, 1.f) : 0.f;

	const FVector StartLoc = MeshComp->DoesSocketExist(StartSocketName)
		? MeshComp->GetSocketLocation(StartSocketName)
		: Owner->GetActorLocation();

	const FVector EndLoc = MeshComp->DoesSocketExist(EndSocketName)
		? MeshComp->GetSocketLocation(EndSocketName)
		: Owner->GetActorLocation() + Owner->GetActorForwardVector() * 300.f;

	const FVector CurrentLoc = FMath::Lerp(StartLoc, EndLoc, Alpha);

	// 니아가라 이펙트 위치 및 방향 이동
	if (TWeakObjectPtr<UNiagaraComponent>* CompPtr = ActiveEffects.Find(MeshComp))
	{
		if (CompPtr->IsValid())
		{
			(*CompPtr)->SetWorldLocation(CurrentLoc);
			(*CompPtr)->SetWorldRotation((EndLoc - StartLoc).GetSafeNormal().Rotation());
		}
	}

	//DrawDebugSphere(Owner->GetWorld(), CurrentLoc, Radius, 16, FColor::Orange, false, 0.05f, 0, 1.f);

	// 현재 위치 기준 데미지 범위 체크 (한 대상에게 한 번만 적용)
	TSet<AActor*>& HitActors = HitActorsMap.FindOrAdd(MeshComp);
	TArray<AActor*> OverlappedActors;
	TArray<TEnumAsByte<EObjectTypeQuery>> ObjectTypes = { UEngineTypes::ConvertToObjectType(ECC_Pawn) };
	UKismetSystemLibrary::SphereOverlapActors(Owner, CurrentLoc, Radius, ObjectTypes, nullptr,
		TArray<AActor*>{ Owner }, OverlappedActors);

	for (AActor* Target : OverlappedActors)
	{
		if (HitActors.Contains(Target)) continue;
		if (ICombatInterface* Combat = Cast<ICombatInterface>(Target))
		{
			Combat->AttackDamageCheck(Damage, Owner);
			HitActors.Add(Target);
		}
	}
}

void UANS_SpawnFireProjectile::NotifyEnd(USkeletalMeshComponent* MeshComp, UAnimSequenceBase* Animation,
	const FAnimNotifyEventReference& EventReference)
{
	Super::NotifyEnd(MeshComp, Animation, EventReference);

	if (TWeakObjectPtr<UNiagaraComponent>* CompPtr = ActiveEffects.Find(MeshComp))
	{
		if (CompPtr->IsValid())
		{
			(*CompPtr)->Deactivate();
		}
	}

	ActiveEffects.Remove(MeshComp);
	HitActorsMap.Remove(MeshComp);
	ElapsedMap.Remove(MeshComp);
	DurationMap.Remove(MeshComp);
}
