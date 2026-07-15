// Fill out your copyright notice in the Description page of Project Settings.


#include "WOMNPCBase.h"

#include "Components/WidgetComponent.h"
#include "Player/UI/WOMInteractionUI.h"

// Sets default values
AWOMNPCBase::AWOMNPCBase()
{
 	// Set this character to call Tick() every frame.  You can turn this off to improve performance if you don't need it.
	PrimaryActorTick.bCanEverTick = false;

	// 메시 컴포넌트 설정.
	GetMesh()->SetRelativeLocationAndRotation(
		FVector(0.0f, 0.0f, -88.0f),
		FRotator(0.0f, -90.0f, 0.0f)
	);

	// 메시 애셋 지정 (검색 필요함).
	static ConstructorHelpers::FObjectFinder<USkeletalMesh> CharacterMesh(
		TEXT("/Game/Fab/IdaFaber/Meshes/Girl/SK_MMO_ArcherAdvanced_F_01.SK_MMO_ArcherAdvanced_F_01")
	);

	// 로드 성공했으면 설정.
	if (CharacterMesh.Succeeded())
	{
		GetMesh()->SetSkeletalMesh(CharacterMesh.Object);
	}

	// 애님 블루프린트 클래스 정보 지정.
	static ConstructorHelpers::FClassFinder<UAnimInstance> CharacterAnim(
		TEXT("/Game/Fab/IdaFaber/Blueprints/ABP_ElfEarDemo_Female.ABP_ElfEarDemo_Female_C")
	);

	if (CharacterAnim.Succeeded())
	{
		GetMesh()->SetAnimInstanceClass(CharacterAnim.Class);
	}	
	
	// 위젯 컴포넌트 생성
	InteractionWidgetComponent = CreateDefaultSubobject<UWidgetComponent>(TEXT("InteractionWidget"));
	InteractionWidgetComponent->SetupAttachment(RootComponent);
	
	static ConstructorHelpers::FClassFinder<UWOMInteractionUI> InteractionWidgetRef(
		TEXT("/Game/Player/UI/WBP_InteractionUI.WBP_InteractionUI_C")
	);

	if (InteractionWidgetRef.Succeeded())
	{
		InteractionWidgetComponent->SetWidgetClass(InteractionWidgetRef.Class);

		// 위젯이 보여지는 공간을 Screen으로 설정
		InteractionWidgetComponent->SetWidgetSpace(EWidgetSpace::Screen);

		// 위젯이 그려질 위치 및 크기 설정
		InteractionWidgetComponent->SetRelativeLocation(FVector(0.0f, 0.0f, 100.0f));
		InteractionWidgetComponent->SetDrawAtDesiredSize(true);
		InteractionWidgetComponent->SetPivot(FVector2D(0.5f, 1.0f));

		// 콜리전 끄기
		InteractionWidgetComponent->SetCollisionEnabled(ECollisionEnabled::NoCollision);

		InteractionWidgetComponent->SetVisibility(false);
	}
}

// Called when the game starts or when spawned
void AWOMNPCBase::BeginPlay()
{
	Super::BeginPlay();	
	
	UUserWidget* UserWidget = InteractionWidgetComponent->GetUserWidgetObject();
	UIWidget = Cast<UWOMInteractionUI>(UserWidget);
	
	InteractionWidgetComponent->InitWidget();
}

void AWOMNPCBase::Interact(class AWOMCharacterBase* PlayerCharacter)
{
}

void AWOMNPCBase::ToggleInteractionUI(uint32 bShow)
{
}

void AWOMNPCBase::SetHighlightInteractableUI(uint32 bShow)
{
}
