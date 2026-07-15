// Fill out your copyright notice in the Description page of Project Settings.


#include "Player/Animation/AN_SFXPlay.h"

#include "GameData/WOMGameSingleton.h"
#include "Kismet/GameplayStatics.h"

void UAN_SFXPlay::Notify(USkeletalMeshComponent* MeshComp, UAnimSequenceBase* Animation,
                         const FAnimNotifyEventReference& EventReference)
{
	Super::Notify(MeshComp, Animation, EventReference);
	
	if (!MeshComp)
	{
		UE_LOG(LogTemp, Warning, TEXT("MeshComp is Null"));
		return;
	}
	
	if (!MeshComp->GetWorld())
	{
		UE_LOG(LogTemp, Warning, TEXT("GetWorld is Null"));
		return;
	}
	
	USoundBase* LoadedSound = UWOMGameSingleton::Get().GetOrLoadObject<USoundBase>(
		FName(SoundAsset.ToSoftObjectPath().GetAssetPathString()));
	
	if (LoadedSound)
	{
		FVector FootLocation = MeshComp->GetSocketLocation(SocketName);

		// 정확히 발이 디뎌진 3D 공간에서 사운드 재생
		UGameplayStatics::PlaySoundAtLocation(MeshComp->GetWorld(), LoadedSound, FootLocation);
	}	
}
