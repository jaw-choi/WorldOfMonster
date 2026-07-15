// Fill out your copyright notice in the Description page of Project Settings.


#include "NPC/WOMNPCQuest.h"
#include "Components/WidgetComponent.h"
#include "Kismet/GameplayStatics.h"
#include "Player/UI/WOMInteractionUI.h"
#include "Player/Character/WOMCharacterBase.h"
#include "Player/Character/WOMPlayerController.h"
#include "GameData/WOMGameSingleton.h"
#include "Player/GameData/WOMQuestData.h"
#include "Component/WOMNavGuideComponent.h"
#include "GameFramework/CharacterMovementComponent.h"
#include "Components/CapsuleComponent.h"

AWOMNPCQuest::AWOMNPCQuest()
{
	
	// 메시 애셋 지정 (검색 필요함).
	static ConstructorHelpers::FObjectFinder<USkeletalMesh> CharacterMesh(
		TEXT("/Game/Fab/Glaceon/anthro-glaceon/source/anthro_glaceon_ANIM.anthro_glaceon_ANIM")
	);

	// 로드 성공했으면 설정.
	if (CharacterMesh.Succeeded())
	{
		GetMesh()->SetSkeletalMesh(CharacterMesh.Object);
	}
	
	// 애님 블루프린트 클래스 정보 지정.
	static ConstructorHelpers::FClassFinder<UAnimInstance> CharacterAnim(
		TEXT("/Game/Fab/Glaceon/anthro-glaceon/Animation/ABP_Glaceon.ABP_Glaceon_C")
	);

	if (CharacterAnim.Succeeded())
	{
		GetMesh()->SetAnimInstanceClass(CharacterAnim.Class);
	}	
	
}

void AWOMNPCQuest::Interact(class AWOMCharacterBase* PlayerCharacter)
{
	Super::Interact(PlayerCharacter);
	
	if (!PlayerCharacter)
	{
		UE_LOG(LogTemp, Warning, TEXT("Player Character Not Found"));
		return;
	}
	
	PlayerCharacterRef = PlayerCharacter;
	AController* PC = PlayerCharacter->GetController();
	if (!PC)
	{
		UE_LOG(LogTemp, Warning, TEXT("Controller Not Found"));
		return;
	}
	
	AWOMPlayerController* WOMPC = Cast<AWOMPlayerController>(PC);
	if (!WOMPC)
	{
		UE_LOG(LogTemp, Warning, TEXT("WOM Player Controller Not Found"));
		return;
	}
	
	if (PlayerCharacterRef->GetQuestState() == EQuestState::NotStarted)
	{
		WOMPC->QuestDialogStart(PlayerCharacter);

		// 퀘스트 수락 시 길잡이 연동 (데이터 테이블 기반)
		int32 NextQuestID = PlayerCharacterRef->GetCurrentCompletedQuestNumber() + 1;
		FWOMQuestData QuestData;
		
		if (UWOMGameSingleton::Get().GetQuestData(NextQuestID, QuestData))
		{
			if (QuestData.GuideTargetTag != NAME_None)
			{
				TArray<AActor*> FoundActors;
				UGameplayStatics::GetAllActorsWithTag(GetWorld(), QuestData.GuideTargetTag, FoundActors);
				
				if (FoundActors.Num() > 0)
				{
					UWOMNavGuideComponent* NavGuide = PlayerCharacterRef->GetNavGuide();
					if (NavGuide)
					{
						NavGuide->SetTargetActor(FoundActors[0]);
						NavGuide->RequestNewPath();
					}
				}
			}
		}
	}
	
	else if (PlayerCharacterRef->GetQuestState() == EQuestState::ObjectiveMet)
	{
		UE_LOG(LogTemp, Warning, TEXT("Quest is already completed"));
		WOMPC->QuestComplete(PlayerCharacter);
	}
}

void AWOMNPCQuest::ToggleInteractionUI(uint32 bShow)
{
	Super::ToggleInteractionUI(bShow);
	
	if (!PlayerCharacterRef)
	{
		PlayerCharacterRef = Cast<AWOMCharacterBase>(UGameplayStatics::GetPlayerCharacter(GetWorld(), 0));
	}
	
	if (InteractionWidgetComponent && PlayerCharacterRef)
	{
		EQuestState CurrentQuestState = PlayerCharacterRef->GetQuestState();
		
		
		InteractionWidgetComponent->SetVisibility(bShow == 1);

		if (CurrentQuestState == EQuestState::InProgress)
		{
			InteractionWidgetComponent->SetVisibility(false);
			bShow = 0;
		}
		
		if (bShow)
		{
			if (UIWidget)
			{
				if (CurrentQuestState == EQuestState::NotStarted)
				{
					FString InteractionText = TEXT("퀘스트 수주");
					// InteractionUI에 상호작용 텍스트 전달
					UIWidget->SetInteractionText(FText::FromString(InteractionText));
				}
				
				if (CurrentQuestState == EQuestState::ObjectiveMet)
				{
					FString InteractionText = TEXT("보상 받기");
					// InteractionUI에 상호작용 텍스트 전달
					UIWidget->SetInteractionText(FText::FromString(InteractionText));
				}
				

				
			}
		}
	}
}

void AWOMNPCQuest::SetHighlightInteractableUI(uint32 bShow)
{
	Super::SetHighlightInteractableUI(bShow);
	
	if (UIWidget)
	{
		UIWidget->SetBorderHighlight(bShow == 1);
	}
}

void AWOMNPCQuest::SetRagDoll()
{
	USkeletalMeshComponent* MeshComp = GetMesh();
	UCapsuleComponent* CapsuleComp = GetCapsuleComponent();
	UCharacterMovementComponent* MovementComp = GetCharacterMovement();

	if (MeshComp && CapsuleComp && MovementComp)
	{
		MovementComp->DisableMovement();
		MovementComp->StopMovementImmediately();

		CapsuleComp->SetCollisionEnabled(ECollisionEnabled::NoCollision);
		CapsuleComp->SetCollisionResponseToAllChannels(ECR_Ignore);

		// 🌟 [핵심 해결책] 메쉬를 캡슐로부터 독립시키거나, 월드 좌표 기준으로 고정합니다.
		// 옵션 1: 캡슐과 분리하여 독립적인 월드 객체로 만듦 (가장 추천)
		MeshComp->DetachFromComponent(FDetachmentTransformRules::KeepWorldTransform);
        
		// (만약 옵션 1로도 살짝 튄다면 옵션 2를 사용하세요)
		// 옵션 2: 애니메이션 오프셋 초기화 
		// MeshComp->SetRelativeLocation(FVector(0, 0, 0));

		MeshComp->SetCollisionEnabled(ECollisionEnabled::PhysicsOnly);
		MeshComp->SetCollisionProfileName(TEXT("Ragdoll"));
		MeshComp->SetSimulatePhysics(true);
		MeshComp->WakeAllRigidBodies();
	}
}
