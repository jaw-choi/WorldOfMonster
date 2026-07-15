// Fill out your copyright notice in the Description page of Project Settings.


#include "Interaction/WOMPortalActor.h"
#include "Kismet/GameplayStatics.h"
#include "Components/AudioComponent.h"
#include "Components/WidgetComponent.h"
#include "Game/WOMGameInstance.h"
#include "Player/UI/WOMInteractionUI.h"
#include "TimerManager.h"
#include "Game/WOMGameMode.h"
#include "Player/Character/WOMCharacterBase.h"

class AWOMGameMode;

AWOMPortalActor::AWOMPortalActor()
{
	TargetLevelName = FName("MainMap");
	PortalInteractionText = FText::FromString(TEXT("차원 이동"));
	
	// 1. 배경음 컴포넌트 생성
	PortalAmbientSound = CreateDefaultSubobject<UAudioComponent>(TEXT("PortalAmbientSound"));
	PortalAmbientSound->SetupAttachment(RootComponent);
	PortalAmbientSound->SetAutoActivate(true);

	// 기본 사운드 애셋 로드
	static ConstructorHelpers::FObjectFinder<USoundBase> AmbientSoundRef(TEXT("/Game/WorldOfMonster/Sounds/portal.portal"));
	if (AmbientSoundRef.Succeeded())
	{
		PortalAmbientSound->SetSound(AmbientSoundRef.Object);
	}
	
	// 기본 사운드 애셋 로드
	static ConstructorHelpers::FObjectFinder<USoundBase> InteractionSoundRef(TEXT("/Game/WorldOfMonster/Sounds/portalMove.portalMove"));
	if (InteractionSoundRef.Succeeded())
	{
		//InteractionSound->SetSound(InteractionSoundRef.Object);
		InteractionSound = InteractionSoundRef.Object;
	}
	
	// 2. 소리 감쇠(Attenuation) 설정
	PortalAmbientSound->bAllowSpatialization = true; 
	PortalAmbientSound->AttenuationOverrides.bAttenuate = true;
	PortalAmbientSound->AttenuationOverrides.bSpatialize = true;
	PortalAmbientSound->AttenuationOverrides.AttenuationShapeExtents = FVector(SoundInnerRadius, 0.0f, 0.0f);
	PortalAmbientSound->AttenuationOverrides.FalloffDistance = SoundOuterRadius;
	PortalAmbientSound->AttenuationOverrides.dBAttenuationAtMax = -60.0f;
}



void AWOMPortalActor::Interact(class AWOMCharacterBase* PlayerCharacter)
{
	Super::Interact(PlayerCharacter);
	if (PortalAmbientSound)
	{
		PortalAmbientSound->Stop();
	}
	if (TargetLevelName.IsNone())
	{
		UE_LOG(LogTemp, Warning, TEXT("Portal: TargetLevelName is NOT set!"));
		return;
	}

	// 3. GameInstance 데이터 저장
	UWOMGameInstance* GameInstance = Cast<UWOMGameInstance>(GetGameInstance());
	if (GameInstance)
	{
		GameInstance->SaveCurrentPlayerData(PlayerCharacter);
		GameInstance->SetRestoreState(EWOMCharacterRestoreState::MoveLevel);
	}

	// 4. 효과음 재생
	if (InteractionSound)
	{

		UGameplayStatics::PlaySound2D(this, InteractionSound);
	}
	
	// 5. 예약된 시간 뒤에 레벨 이동 예약
	FTimerHandle TimerHandle;
	GetWorldTimerManager().SetTimer(TimerHandle, this, &AWOMPortalActor::ExecuteLevelTransition, LevelTransitionDelay, false);
	}

void AWOMPortalActor::ExecuteLevelTransition()
{
	// 6. 타이머가 다 되면 진짜로 이동!
	UGameplayStatics::OpenLevel(this, TargetLevelName);
}

void AWOMPortalActor::OnPortalSpawn(EMonsterType MonsterType)
{
	// 시각 및 물리 복구
	SetActorHiddenInGame(false);
	SetActorEnableCollision(true);

	// 사운드 재생 시작
	if (PortalAmbientSound)
	{
		PortalAmbientSound->Play();
	}
}

void AWOMPortalActor::ToggleInteractionUI(uint32 bShow)
{
	if (InteractionWidgetComponent)
	{
		InteractionWidgetComponent->SetVisibility(bShow == 1);

		if (bShow && UIWidget)
		{
			UIWidget->SetInteractionText(PortalInteractionText);
		}
	}	
}

void AWOMPortalActor::BeginPlay()
{
	Super::BeginPlay();
	
	if (TargetLevelName == FName("LV_WorldOfMonster_Main"))
	{
		// 1. 시각 비활성화: 액터에 붙은 모든 메쉬와 컴포넌트를 게임 화면에서 숨깁니다.
		SetActorHiddenInGame(true);

		// 2. 물리 비활성화: 플레이어가 부딪히거나 상호작용 트레이스(LineTrace)에 걸리지 않게 막습니다.
		SetActorEnableCollision(false);

		// 3. 청각 비활성화: 웅웅거리는 포탈 배경음을 정지시킵니다.
		if (PortalAmbientSound)
		{
			PortalAmbientSound->Stop();
		}
		
		if (UWorld* World = GetWorld())
		{
			if (AWOMGameMode* GM = Cast<AWOMGameMode>(World->GetAuthGameMode()))
			{
				GM->OnMonsterKilled.AddDynamic(this, &AWOMPortalActor::OnPortalSpawn);
				UE_LOG(LogTemp, Warning, TEXT("플레이어가 게임모드의 OnMonsterKilled 델리게이트를 성공적으로 구독했습니다!"));
			}
		}
	}
}
