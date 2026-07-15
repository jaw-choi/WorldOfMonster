// Fill out your copyright notice in the Description page of Project Settings.

#include "Enemy/Animation/AN_ScorpionPoisonAttack.h"
#include "Enemy/Projectile/WOMPoisonCloud.h"

// 임팩트 프레임에 호출. SocketName 위치에 WOMPoisonCloud를 스폰하고 소켓에 Attach하여 위치를 추적
void UAN_ScorpionPoisonAttack::Notify(USkeletalMeshComponent* MeshComp, UAnimSequenceBase* Animation,
	const FAnimNotifyEventReference& EventReference)
{
	Super::Notify(MeshComp, Animation, EventReference);

	if (!MeshComp) return;

	AActor* Owner = MeshComp->GetOwner();
	if (!Owner) return;

	FVector SpawnLocation = SocketName.IsNone() ? Owner->GetActorLocation() : MeshComp->GetSocketLocation(SocketName);
	FTransform SpawnTransform(FRotator::ZeroRotator, SpawnLocation);

	AWOMPoisonCloud* Cloud = Owner->GetWorld()->SpawnActorDeferred<AWOMPoisonCloud>(
		AWOMPoisonCloud::StaticClass(),
		SpawnTransform,
		Owner,
		Cast<APawn>(Owner));

	if (Cloud)
	{
		Cloud->Radius = Radius;
		Cloud->DamagePerTick = DamagePerTick;
		Cloud->TickInterval = TickInterval;
		Cloud->Lifetime = Lifetime;
		Cloud->AttachedSocketName = SocketName;
		Cloud->FinishSpawning(SpawnTransform);
	}
}
