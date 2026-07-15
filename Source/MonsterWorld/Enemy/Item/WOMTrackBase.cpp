// Fill out your copyright notice in the Description page of Project Settings.


#include "Enemy/Item/WOMTrackBase.h"

#include "Components/SphereComponent.h"
#include "Component/WOMNavGuideComponent.h"
#include "Components/WidgetComponent.h"
#include "GameData/WOMGameSingleton.h"
#include "Player/UI/WOMInteractionUI.h"
#include "Player/Character/WOMCharacterBase.h"

// Sets default values
AWOMTrackBase::AWOMTrackBase()
{
	// Set this actor to call Tick() every frame.  You can turn this off to improve performance if you don't need it.
	PrimaryActorTick.bCanEverTick = false;

	// 플레이어와 상호작용을 하기 위한 Trigger 생성 및 범위 지정
	Trigger = CreateDefaultSubobject<USphereComponent>(FName("Trigger"));
	RootComponent = Trigger;
	Trigger->SetSphereRadius(100.0f);
	
	// 위젯 컴포넌트 생성
	InteractionWidgetComponent = CreateDefaultSubobject<UWidgetComponent>(TEXT("InteractionWidget"));
	InteractionWidgetComponent->SetupAttachment(RootComponent);
	static ConstructorHelpers::FClassFinder<UWOMInteractionUI> InteractionWidgetRef(
		TEXT("/Game/Player/UI/WBP_InteractionUI.WBP_InteractionUI_C"));
	
	if (InteractionWidgetRef.Succeeded())
	{
		InteractionWidgetComponent->SetWidgetClass(InteractionWidgetRef.Class);
		
		// 위젯이 보여지는 공간을 Screen으로 설정합니다
		InteractionWidgetComponent->SetWidgetSpace(EWidgetSpace::Screen);
		
		// 위젯이 그려질 위치 및 크기를 설정합니다
		InteractionWidgetComponent->SetRelativeLocation(FVector(0.0f, 0.0f, 80.0f));
		InteractionWidgetComponent->SetDrawAtDesiredSize(true);
		InteractionWidgetComponent->SetPivot(FVector2D(0.5f, 1.0f));
		
		// 콜리전을 비활성화합니다
		InteractionWidgetComponent->SetCollisionEnabled(ECollisionEnabled::NoCollision);
		
		InteractionWidgetComponent->SetVisibility(false);
	}
	
	ItemInfo.ItemID = ITEM_HPPOTION;
	ItemInfo.ItemCount = 1;
}

// Called when the game starts or when spawned
void AWOMTrackBase::BeginPlay()
{
	Super::BeginPlay();

	if (InteractionWidgetComponent)
	{
		UIWidget = Cast<UWOMInteractionUI>(InteractionWidgetComponent->GetUserWidgetObject());
	}
}

// Called every frame
void AWOMTrackBase::Tick(float DeltaTime)
{
	Super::Tick(DeltaTime);

}

void AWOMTrackBase::Interact(class AWOMCharacterBase* PlayerCharacter)
{
	// 1. 안내 벌레 활성화 (이제 플레이어 캐릭터가 가진 컴포넌트를 직접 빌려 씁니다)

	if (PlayerCharacter && PlayerCharacter->GetNavGuide())
	{
		PlayerCharacter->GetNavGuide()->TargetActor = this->NavigationTarget;
		PlayerCharacter->GetNavGuide()->ActivateNavigationPath();
	}
	
	// 1. 조사 포인트 획득 및 상호작용 비활성화(시각적 소멸)
	if (Trigger)
	{
		Trigger->SetCollisionEnabled(ECollisionEnabled::NoCollision);
	}
	ToggleInteractionUI(0);

	// 2. 시각적 소멸 처리 (벌레는 날아가야 하므로 액터 자체는 유지하되 숨김)
	HideTrackVisuals();
	
	// 3. 지연 파괴(확인후 조정)
	SetLifeSpan(5.0f);

	//UE_LOG(LogTemp, Log, TEXT("Track will be destroyed in 5 seconds"));
}

void AWOMTrackBase::ToggleInteractionUI(uint32 bShow)
{
	if (InteractionWidgetComponent)
	{
		InteractionWidgetComponent->SetVisibility(bShow == 1);
		
		if (bShow)
		{
			// 싱글톤을 통해 이름을 가져옵니다
			FText ItemNameText = UWOMGameSingleton::Get().GetItemData(ItemInfo.ItemID).ItemName;
			
			// InteractionUI에 아이템 이름을 전달합니다
			if (UIWidget)
			{
				UIWidget->SetInteractionText(ItemNameText);
			}
		}
	}
}

void AWOMTrackBase::SetHighlightInteractableUI(uint32 bShow)
{
	if (UIWidget)
	{
		UIWidget->SetBorderHighlight(bShow == 1);
	}
}

void AWOMTrackBase::HideTrackVisuals()
{
}
