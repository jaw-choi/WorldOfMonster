// Fill out your copyright notice in the Description page of Project Settings.


#include "Interaction/WOMInteractableForage.h"
#include "Player/Character/WOMCharacterBase.h"
#include "Player/Inventory/InventoryComponent.h"
#include "GameData/WOMGameSingleton.h"

AWOMInteractableForage::AWOMInteractableForage()
{
	// 기본 아이템 정보 설정
	// UE Editor에서 설정하세요.
	ItemInfo.ItemID = FName("DefaultItem");
	ItemInfo.ItemCount = 1;
}

void AWOMInteractableForage::Interact(AWOMCharacterBase* PlayerCharacter)
{
	// 부모 클래스의 Interact(로그 출력) 호출
	Super::Interact(PlayerCharacter);

	if (!PlayerCharacter)
	{
		return;
	}

	// 1. 인벤토리 컴포넌트 가져오기
	UInventoryComponent* Inventory = PlayerCharacter->GetInventory();
	if (Inventory)
	{
		// 2. 아이템 추가 (부모 클래스에 정의된 ItemInfo 사용)
		Inventory->AddItem(ItemInfo.ItemID, ItemInfo.ItemCount);

		// 3. HUD 로그 출력
		FText ItemName = UWOMGameSingleton::Get().GetItemData(ItemInfo.ItemID).ItemName;
		FString LogMsg = FString::Printf(TEXT("%s Collected"), *ItemName.ToString());
		UWOMGameSingleton::Get().AddLogOnHUD(LogMsg);

		// 4. 채집 완료 후 소멸
		Destroy();
	}
}
