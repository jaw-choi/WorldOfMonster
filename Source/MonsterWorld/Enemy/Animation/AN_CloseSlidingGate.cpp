// Fill out your copyright notice in the Description page of Project Settings.


#include "Enemy/Animation/AN_CloseSlidingGate.h"

#include "Enemy/Stage/WOMSlidingGate.h"
#include "Kismet/GameplayStatics.h"

void UAN_CloseSlidingGate::Notify(USkeletalMeshComponent* MeshComp, UAnimSequenceBase* Animation,
                                  const FAnimNotifyEventReference& EventReference)
{
	Super::Notify(MeshComp, Animation, EventReference);
	
	if (!MeshComp) return;

	// 1. 애니메이션을 재생 중인 주체(보스 캐릭터)를 가져옵니다.
	AActor* OwnerActor = MeshComp->GetOwner();
	if (!OwnerActor) return;

	// 2. 월드(레벨)에 배치되어 있는 AWOMSlidingGate 액터를 찾아옵니다.
	// (이 방식은 에셋에 링크를 거는 게 아니라, 현재 켜진 맵에서 실시간으로 문을 검색하므로 안전합니다!)
	AActor* FoundGate = UGameplayStatics::GetActorOfClass(OwnerActor->GetWorld(), AWOMSlidingGate::StaticClass());
    
	if (AWOMSlidingGate* Gate = Cast<AWOMSlidingGate>(FoundGate))
	{
		// 3. 슬라이딩 게이트의 문 닫힘 플래그를 true로 변경!
		Gate->SetCloseGate(true); 
		UE_LOG(LogTemp, Log, TEXT("Boss Animation Notify: Gate Closing Triggered!"));
	}
}
