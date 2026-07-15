// Fill out your copyright notice in the Description page of Project Settings.


#include "Enemy/Animation/ANS_ChangeAnimSpeed.h"

void UANS_ChangeAnimSpeed::NotifyBegin(USkeletalMeshComponent* MeshComp, UAnimSequenceBase* Animation,
	float TotalDuration)
{
	if (MeshComp && MeshComp->GetAnimInstance())
	{
		MeshComp->GetAnimInstance()->Montage_SetPlayRate(MeshComp->GetAnimInstance()->GetCurrentActiveMontage(), AnimSpeed);
	}
}

void UANS_ChangeAnimSpeed::NotifyEnd(USkeletalMeshComponent* MeshComp, UAnimSequenceBase* Animation)
{
	if (MeshComp && MeshComp->GetAnimInstance())
	{
		MeshComp->GetAnimInstance()->Montage_SetPlayRate(MeshComp->GetAnimInstance()->GetCurrentActiveMontage(), 1.f);
	}
}
