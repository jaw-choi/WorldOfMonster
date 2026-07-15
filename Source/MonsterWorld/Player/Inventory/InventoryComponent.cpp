// Fill out your copyright notice in the Description page of Project Settings.


#include "Player/Inventory/InventoryComponent.h"

#include "GameData/WOMGameSingleton.h"
#include "Player/Character/WOMCharacterBase.h"
#include "Player/CharacterStat/WOMCharacterStatComponent.h"
#include "Player/Item/WOMItemData.h"
#include "Player/UI/WOMHUDWidget.h"
#include "Player/UI/WOMQuickSlotWidget.h"


// Sets default values for this component's properties
UInventoryComponent::UInventoryComponent()
{
	// Set this component to be initialized when the game starts, and to be ticked every frame.  You can turn these features
	// off to improve performance if you don't need them.
	PrimaryComponentTick.bCanEverTick = true;

	// ...
	bWantsInitializeComponent = true;
	
	BaseItems.Add(ITEM_HPPOTION, 5);
	BaseItems.Add(ITEM_MAXHPPOTION, 3);
	BaseItems.Add(ITEM_MAXSTAMINAPOTION, 3);
	BaseItems.Add(ITEM_ATTACKPOTION, 3);
	BaseItems.Add(ITEM_ATTACKSPEEDPOTION, 3);
	BaseItems.Add(ITEM_DEFENSEPOTION, 3);
}

void UInventoryComponent::SetupHUDWidget(UWOMHUDWidget* InHUDWidget)
{
	if (InHUDWidget)
	{
		//InHUDWidget->UpdateQuickSlot(QuickSlots, CurrentQuickSlotIndex);

		QuickSlotWidget = InHUDWidget->GetQuickSlotWidget();

		if (QuickSlotWidget)
		{
			QuickSlotWidget->UpdateQuickSlots(QuickSlots, CurrentQuickSlotIndex);
		}
	}
}

void UInventoryComponent::AddBasicItems()
{
	for (auto& BaseItem : BaseItems)
	{
		AddItem(BaseItem.Key, BaseItem.Value);
	}
}

void UInventoryComponent::LoadSavedItems(const EWOMCharacterRestoreState& CurState, TArray<FOwnedItemInfo> NewInvenSlots, TArray<FOwnedItemInfo> NewQuickSlots)
{
	InventorySlots = NewInvenSlots;
	QuickSlots = NewQuickSlots;
	
	if (CurState == EWOMCharacterRestoreState::Respawn)
	{
		// 불러온 인벤토리의 아이템이 기본 아이템 보다 작을 경우 채워주기
		for (auto& Slot : InventorySlots)
		{
			FName CurrentItemID = Slot.ItemID;
			int32 CurrentItemCount = Slot.ItemCount;
		
			int32* BaseItemCount = BaseItems.Find(CurrentItemID);
			if (BaseItemCount)
			{
				if (*BaseItemCount > CurrentItemCount)
				{
					int32 AddItemCount = *BaseItemCount - CurrentItemCount;
					AddItem(CurrentItemID, AddItemCount);
				}
			}
			else
			{
				if (CurrentItemID == ITEM_HPPOTION)
				{
					AddItem(CurrentItemID, 5);
				}
				else
				{
					AddItem(CurrentItemID, 3);
				}
			}
		}
	}
	
	if (QuickSlotWidget)
	{
		QuickSlotWidget->UpdateQuickSlots(QuickSlots, CurrentQuickSlotIndex);
	}
}

void UInventoryComponent::InitializeComponent()
{
	Super::InitializeComponent();
}

bool UInventoryComponent::HasItem(FName ItemID, int32 Amount)
{
	// 인벤토리 내부에
	for (FOwnedItemInfo InventorySlot : InventorySlots)
	{
		// 요청 받은 아이템일 때
		if (InventorySlot.ItemID == ItemID)
		{
			// 소지 개수가 찾는 개수 이상이라면
			if (InventorySlot.ItemCount >= Amount)
			{
				return true;
			}
			else
			{
				return false;
			}
		}
	}
	return false;
}

void UInventoryComponent::AddItem(FName ItemID, int32 Amount)
{
	if (Amount <= 0)
	{
		UE_LOG(LogTemp, Warning, TEXT("Item Amount is lower than 0"));
		return;
	}

	bool bItemAdded = false;
	int32 ItemMaxStack = UWOMGameSingleton::Get().GetItemData(ItemID).MaxStackSize;

	// 현재 인벤토리 슬롯에 해당 아이템이 존재하는지 확인
	for (auto& InventorySlot : InventorySlots)
	{
		// 아이템 존재시 개수 증가
		if (InventorySlot.ItemID == ItemID)
		{
			bItemAdded = true;

			InventorySlot.ItemCount =
				FMath::Clamp<int32>(InventorySlot.ItemCount + Amount, 0, ItemMaxStack);
		}
	}

	if (!bItemAdded)
	{
		InventorySlots.Add(FOwnedItemInfo(ItemID, Amount));
	}

	bItemAdded = false;

	// 퀵슬롯에는 사용 가능한 아이템만 넣기
	if (UWOMGameSingleton::Get().GetItemData(ItemID).ItemType == EItemType::Material ||
		UWOMGameSingleton::Get().GetItemData(ItemID).ItemType == EItemType::None)
	{
		return;
	}

	for (auto& QuickSlot : QuickSlots)
	{
		if (QuickSlot.ItemID == ItemID)
		{
			bItemAdded = true;

			QuickSlot.ItemCount =
				FMath::Clamp<int32>(QuickSlot.ItemCount + Amount, 0, ItemMaxStack);
		}
	}

	if (!bItemAdded)
	{
		QuickSlots.Add(FOwnedItemInfo(ItemID, Amount));
	}

	if (QuickSlotWidget)
	{
		QuickSlotWidget->UpdateQuickSlots(QuickSlots, CurrentQuickSlotIndex);
	}
}

void UInventoryComponent::RemoveItem(FName ItemID, int32 Amount)
{
	// 유효한 슬롯인지, 아이템이 있는지 확인
	for (auto& InventorySlot : InventorySlots)
	{
		if (InventorySlot.ItemID == ItemID)
		{
			// 갯수 차감
			InventorySlot.ItemCount -= Amount;

			// 제거후 갯수가 0 이하라면 인벤에서 제거
			if (InventorySlot.ItemCount <= 0)
			{
				FOwnedItemInfo DeletedSlot = InventorySlot;
				InventorySlots.Remove(DeletedSlot);
			}
			break;
		}
	}

	for (auto& QuickSlot : QuickSlots)
	{
		if (QuickSlot.ItemID == ItemID)
		{
			// 갯수 차감
			QuickSlot.ItemCount -= Amount;

			// 제거후 갯수가 0 이하라면 인벤에서 제거
			if (QuickSlot.ItemCount <= 0)
			{
				FOwnedItemInfo DeletedSlot = QuickSlot;
				QuickSlots.Remove(DeletedSlot);
			}
			break;
		}
	}

	if (QuickSlotWidget)
	{
		QuickSlotWidget->UpdateQuickSlots(QuickSlots, CurrentQuickSlotIndex);
	}
}

bool UInventoryComponent::UseQuickSlot()
{
	if (!QuickSlotWidget)
	{
		UE_LOG(LogTemp, Warning, TEXT("QuickSlotWidget is Null"));
		return false;
	}
	
	if (!QuickSlotWidget->CanChangeQuickSlot())
	{
		return false;
	}
	
	QuickSlotWidget->PlayItemUseAnimation();

	// 유효한 슬롯인지, 아이템이 있는지 확인
	if (!QuickSlots.IsValidIndex(CurrentQuickSlotIndex))
	{
		return false;
	}

	FName TargetItemID = QuickSlots[CurrentQuickSlotIndex].ItemID;

	FWOMItemData ItemData = UWOMGameSingleton::Get().GetItemData(TargetItemID);

	// 사용 가능한 아이템인지 확인
	if (ItemData.ItemType == EItemType::Material ||
		ItemData.ItemType == EItemType::None)
	{
		UE_LOG(LogTemp, Warning, TEXT("사용할 수 없는 아이템입니다."));
		return false;
	}

	// 캐릭터 가져오기
	AWOMCharacterBase* OwnerCharacter = Cast<AWOMCharacterBase>(GetOwner());
	if (!OwnerCharacter)
	{
		return false;
	}

	// 스탯 컴포넌트 가져오기
	UWOMCharacterStatComponent* Stat = OwnerCharacter->GetStat();
	if (!Stat)
	{
		return false;
	}

	bool bIsUsed = false;

	// 효과 타입에 따른 효과 적용 (Switch문 처리)
	switch (ItemData.EffectType)
	{
	case EItemEffectType::RecoverHP:
		{
			UE_LOG(LogTemp, Log, TEXT("물약 사용"));
			// 현재 체력 + 회복량 계산 후 세팅
			Stat->SetHP(Stat->GetCurrentHP() + ItemData.EffectValue);
			Stat->PlayVFX(ItemData.ItemVFX);
			bIsUsed = true;
		
			UWOMGameSingleton::Get().AddLogOnHUD(ItemData.Description.ToString());
		}
		break;

	case EItemEffectType::BuffMaxHP:
	case EItemEffectType::BuffMaxStamina:
	case EItemEffectType::BuffAttack:
	case EItemEffectType::BuffAttackSpeed:
	case EItemEffectType::BuffDefense:
		{
			// Debug
			// 1. Enum 값을 읽기 편하게 문자열(String)로 변환
			FString EffectTypeString = UEnum::GetValueAsString(ItemData.EffectType);

			// 2. 변환한 문자열(%s)과 수치형 데이터(%f)를 로그로 출력
			UE_LOG(LogTemp, Log, TEXT("아이템 사용 시도 - 타입: %s | 수치: %f | 지속시간: %f초"),
			       *EffectTypeString, ItemData.EffectValue, ItemData.EffectDuration);

			bool BuffSucceed = Stat->ApplyStatBuff(ItemData);

			if (BuffSucceed)
			{
				UE_LOG(LogTemp, Log, TEXT("버프 사용 성공"));

				bIsUsed = true;
			}
			else
			{
				UE_LOG(LogTemp, Log, TEXT("버프 사용 실패"));

				bIsUsed = false;
			}
		}

		break;

	case EItemEffectType::None:
		break;
	}

	// 사용에 성공했다면 아이템 차감 
	if (bIsUsed)
	{
		RemoveItem(TargetItemID, 1);
		return true;
	}
	else
	{
		return false;
	}
}

void UInventoryComponent::CycleQuickSlot(bool Direction)
{
	if (!QuickSlotWidget)
	{
		UE_LOG(LogTemp, Warning, TEXT("Quick Slot Widget is Null"));
		return;
	}

	if (!QuickSlotWidget->CanChangeQuickSlot())
	{
		UE_LOG(LogTemp, Log, TEXT("Animation is Playing"));
		return;
	}

	if (Direction)
	{
		CurrentQuickSlotIndex = (CurrentQuickSlotIndex + 1) % QuickSlots.Num();
	}
	else
	{
		CurrentQuickSlotIndex =
			CurrentQuickSlotIndex - 1 < 0 ? QuickSlots.Num() - 1 : CurrentQuickSlotIndex - 1;
	}

	QuickSlotWidget->ChangeSlotRequested(Direction, QuickSlots, CurrentQuickSlotIndex);
}
