// Fill out your copyright notice in the Description page of Project Settings.


#include "Enemy/Item/WOMItemDrop.h"

#include "NiagaraSystem.h"
#include "NiagaraComponent.h"
#include "Components/SphereComponent.h"
#include "Components/WidgetComponent.h"
#include "GameData/WOMGameSingleton.h"
#include "Player/Character/WOMCharacterBase.h"
#include "Player/Inventory/InventoryComponent.h"
#include "Player/UI/WOMInteractionUI.h"

// Sets default values
AWOMItemDrop::AWOMItemDrop()
{
	// Set this actor to call Tick() every frame.  You can turn this off to improve performance if you don't need it.
	PrimaryActorTick.bCanEverTick = false;

	Trigger = CreateDefaultSubobject<USphereComponent>(FName("Trigger"));
	RootComponent = Trigger;

	Trigger->SetSphereRadius(100.0f);

	DropEffect = CreateDefaultSubobject<UNiagaraComponent>(FName("DropEffect"));
	DropEffect->SetupAttachment(Trigger);

	TArray<TObjectPtr<UNiagaraSystem>> DropEffectRefs;
		
	// 애셋 로드 (파티클 애셋)
	static ConstructorHelpers::FObjectFinder<UNiagaraSystem> DropEffectRef1(
		TEXT("/Script/Niagara.NiagaraSystem'/Game/Fab/Imortal_Loot_Drop_VFX/Niagara/NS_Loot_Drop.NS_Loot_Drop'")
	);

	if (DropEffectRef1.Succeeded())
	{
		DropEffectRefs.Add(DropEffectRef1.Object);
	}
	
	static ConstructorHelpers::FObjectFinder<UNiagaraSystem> DropEffectRef2(
		TEXT("/Script/Niagara.NiagaraSystem'/Game/Fab/Imortal_Loot_Drop_VFX/Niagara/NS_Loot_Drop_2.NS_Loot_Drop_2'")
	);

	if (DropEffectRef2.Succeeded())
	{
		DropEffectRefs.Add(DropEffectRef2.Object);
	}
	
	static ConstructorHelpers::FObjectFinder<UNiagaraSystem> DropEffectRef3(
		TEXT("/Script/Niagara.NiagaraSystem'/Game/Fab/Imortal_Loot_Drop_VFX/Niagara/NS_Loot_Drop_3.NS_Loot_Drop_3'")
	);

	if (DropEffectRef3.Succeeded())
	{
		DropEffectRefs.Add(DropEffectRef3.Object);
	}
	
	int32 RandomIndex = FMath::RandRange(0, DropEffectRefs.Num() - 1);

	// 랜덤 인덱스로 배열에 접근하여 값을 가져옵니다.
	UNiagaraSystem* RandomEffect = DropEffectRefs[RandomIndex];
	
	DropEffect->SetAsset(RandomEffect);
	
	// 위젯 컴포넌트 생성
	InteractionWidgetComponent = CreateDefaultSubobject<UWidgetComponent>(TEXT("InteractionWidget"));
	InteractionWidgetComponent->SetupAttachment(RootComponent);
	
	Trigger->SetCollisionObjectType(ECC_GameTraceChannel2);
	

	static ConstructorHelpers::FClassFinder<UWOMInteractionUI> InteractionWidgetRef(
		TEXT("/Game/Player/UI/WBP_InteractionUI.WBP_InteractionUI_C")
	);

	if (InteractionWidgetRef.Succeeded())
	{
		InteractionWidgetComponent->SetWidgetClass(InteractionWidgetRef.Class);

		// 위젯이 보여지는 공간을 Screen으로 설정
		InteractionWidgetComponent->SetWidgetSpace(EWidgetSpace::Screen);

		// 위젯이 그려질 위치 및 크기 설정
		InteractionWidgetComponent->SetRelativeLocation(FVector(0.0f, 0.0f, 80.0f));
		InteractionWidgetComponent->SetDrawAtDesiredSize(true);
		InteractionWidgetComponent->SetPivot(FVector2D(0.5f, 1.0f));

		// 콜리전 끄기
		InteractionWidgetComponent->SetCollisionEnabled(ECollisionEnabled::NoCollision);

		InteractionWidgetComponent->SetVisibility(false);
	}

	ItemInfo.ItemID = ITEM_HPPOTION;
	ItemInfo.ItemCount = 1;
}

void AWOMItemDrop::Interact(AWOMCharacterBase* PlayerCharacter)
{
	if (!PlayerCharacter)
	{
		UE_LOG(LogTemp, Log, TEXT("Interacted Player is NULL"));
		return;
	}

	UInventoryComponent* Inventory = PlayerCharacter->GetInventory();
	if (!Inventory)
	{
		UE_LOG(LogTemp, Warning, TEXT("Inventory is NULL"));
		return;
	}

	Inventory->AddItem(ItemInfo.ItemID, ItemInfo.ItemCount);

	FText ItemName = UWOMGameSingleton::Get().GetItemData(ItemInfo.ItemID).ItemName;
	
	UWOMGameSingleton::Get().AddLogOnHUD(ItemName.ToString() + TEXT(" Collected"));
		
	// ToDone : 이펙트 재생 후 소멸
	Destroy();
}

void AWOMItemDrop::ToggleInteractionUI(uint32 bShow)
{
	if (InteractionWidgetComponent)
	{
		InteractionWidgetComponent->SetVisibility(bShow == 1);

		if (bShow)
		{
			if (UIWidget)
			{
				// 싱글톤으로부터 아이템 이름을 가져오기
				FText ItemNameText = UWOMGameSingleton::Get().GetItemData(ItemInfo.ItemID).ItemName;

				// InteractionUI에 아이템 이름 전달
				UIWidget->SetInteractionText(ItemNameText);
			}
		}
	}
}

void AWOMItemDrop::SetHighlightInteractableUI(uint32 bShow)
{
	if (UIWidget)
	{
		UIWidget->SetBorderHighlight(bShow == 1);
	}
}

void AWOMItemDrop::SetOwnedItemInfo(const FName InItemID, const int32 InItemCount)
{
	ItemInfo.ItemID = InItemID;
	ItemInfo.ItemCount = InItemCount;
}

void AWOMItemDrop::BeginPlay()
{
	Super::BeginPlay();

	UUserWidget* UserWidget = InteractionWidgetComponent->GetUserWidgetObject();
	UIWidget = Cast<UWOMInteractionUI>(UserWidget);
	
	InteractionWidgetComponent->InitWidget();
}
