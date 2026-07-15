// Fill out your copyright notice in the Description page of Project Settings.


#include "Player/UI/WOMWeaponUpgradeWidget.h"

#include "Components/Button.h"
#include "Components/Image.h"
#include "Components/TextBlock.h"
#include "GameData/WOMGameSingleton.h"
#include "Player/Character/WOMCharacterBase.h"
#include "Player/Character/WOMPlayerController.h"
#include "Player/Item/WOMItemType.h"
#include "Input/Reply.h"
#include "Player/Character/Bow/WOMCharacterBow.h"
#include "Player/Character/GreatSword/WOMCharacterGS.h"
#include "Player/Character/SwordShield/WOMCharacterSS.h"
#include "GameData/WOMResourceUtil.h"
#include "Kismet/GameplayStatics.h"
#include "Player/GameData/WOMWeaponUpgradeData.h"
#include "Player/Inventory/InventoryComponent.h"

UWOMWeaponUpgradeWidget::UWOMWeaponUpgradeWidget(const FObjectInitializer& ObjectInitializer)
	: Super(ObjectInitializer)
{
	// UI 가 포커스를 받을 수 있도록 설정
	SetIsFocusable(true);
}

void UWOMWeaponUpgradeWidget::MenuOpen(AWOMCharacterBase* PlayerCharacter)
{
	AWOMPlayerController* PC = Cast<AWOMPlayerController>(GetOwningPlayer());
	if (!PC)
	{
		UE_LOG(LogTemp, Warning, TEXT("Player Controller is Null"));
		return;
	}

	// 뷰포트에 띄우기
	AddToViewport();

	// 게임 일시정지
	PC->SetPause(true);

	// 입력 모드를 UI 전용으로 전환하고 마우스 커서 활성화
	FInputModeUIOnly InputMode;
	InputMode.SetWidgetToFocus(TakeWidget()); // 이 위젯에 포커스 맞춤
	InputMode.SetLockMouseToViewportBehavior(EMouseLockMode::DoNotLock);

	PC->SetInputMode(InputMode);
	PC->bShowMouseCursor = true;

	InitializeWidgetSetting(PlayerCharacter);
}

void UWOMWeaponUpgradeWidget::MenuClose()
{
	AWOMPlayerController* PC = Cast<AWOMPlayerController>(GetOwningPlayer());
	if (!PC)
	{
		UE_LOG(LogTemp, Warning, TEXT("Player Controller is Null"));
		return;
	};

	// 일시정지 해제
	PC->SetPause(false);

	// 입력 모드를 다시 게임 전용으로 변환하고 마우스 커서 숨기기
	FInputModeGameOnly InputMode;
	PC->SetInputMode(InputMode);
	PC->bShowMouseCursor = false;

	// 화면에서 제거
	RemoveFromParent();
}

void UWOMWeaponUpgradeWidget::NativeConstruct()
{
	Super::NativeConstruct();

	TypeNameTextBlock = Cast<UTextBlock>(GetWidgetFromName(TEXT("TypeNameText")));
	ensureAlways(TypeNameTextBlock);

	InfoMessageTextBlock = Cast<UTextBlock>(GetWidgetFromName(TEXT("InfoMessageText")));
	ensureAlways(InfoMessageTextBlock);

	IngredientNameTextBlock = Cast<UTextBlock>(GetWidgetFromName(TEXT("IngredientNameText")));
	ensureAlways(IngredientNameTextBlock);

	RequiredTextBlock = Cast<UTextBlock>(GetWidgetFromName(TEXT("RequiredText")));
	ensureAlways(RequiredTextBlock);

	ItemImageBlock = Cast<UImage>(GetWidgetFromName(TEXT("ItemImage")));
	ensureAlways(ItemImageBlock);

	IngredientImageBlock = Cast<UImage>(GetWidgetFromName(TEXT("IngredientImage")));
	ensureAlways(IngredientImageBlock);

	UpgradeButtonBlock = Cast<UButton>(GetWidgetFromName(TEXT("UpgradeButton")));
	ensureAlways(UpgradeButtonBlock);

	ExitButtonBlock = Cast<UButton>(GetWidgetFromName(TEXT("ExitButton")));
	ensureAlways(ExitButtonBlock);

	// 중복 바인딩 방지를 위해 기존 연결을 먼저 끊기
	ExitButtonBlock->OnClicked.RemoveDynamic(this, &UWOMWeaponUpgradeWidget::MenuClose);
	UpgradeButtonBlock->OnClicked.RemoveDynamic(this, &UWOMWeaponUpgradeWidget::RequestWeaponUpgrade);

	// 새롭게 연결
	ExitButtonBlock->OnClicked.AddDynamic(this, &UWOMWeaponUpgradeWidget::MenuClose);
	UpgradeButtonBlock->OnClicked.AddDynamic(this, &UWOMWeaponUpgradeWidget::RequestWeaponUpgrade);
}

FReply UWOMWeaponUpgradeWidget::NativeOnMouseButtonDown(const FGeometry& InGeometry, const FPointerEvent& InMouseEvent)
{
	// 버튼 외의 다른 창 클릭시 UI 닫기
	if (InMouseEvent.GetEffectingButton() == EKeys::LeftMouseButton)
	{
		MenuClose();
		return FReply::Handled();
	}

	return Super::NativeOnMouseButtonDown(InGeometry, InMouseEvent);
}

void UWOMWeaponUpgradeWidget::InitializeWidgetSetting(AWOMCharacterBase* PlayerCharacter)
{
	if (!PlayerCharacter)
	{
		UE_LOG(LogTemp, Warning, TEXT("Player is Null"));
		return;
	}

	PlayerCharacterRef = PlayerCharacter;
	int32 CurrentWeaponLevel = PlayerCharacter->GetWeaponLevel();

	if (CurrentWeaponLevel == 3)
	{
		// 강화 완료시 보일 설정
		WeaponUpgradeCompleteSetting();
		return;
	}

	FWOMWeaponUpgradeData CurrentWeaponUpgradeData;
	bool IsSuccess = UWOMGameSingleton::Get().GetWeaponUpgradeData(CurrentWeaponLevel, CurrentWeaponUpgradeData);

	if (!IsSuccess)
	{
		UE_LOG(LogTemp, Warning, TEXT("Get Weapon Upgrade Data Failed"));
		return;
	}

	FWOMItemData CurrentItemData = UWOMGameSingleton::Get().GetItemData(
		CurrentWeaponUpgradeData.StepMaterials[0].ItemID);

	// 소재 아이템 이름 설정
	IngredientNameTextBlock->SetText(CurrentItemData.ItemName);

	// 소재 아이템 아이콘 설정
	IngredientImageBlock->SetBrushFromSoftTexture(CurrentItemData.ItemIcon);

	AWOMCharacterGS* GSCharacter = Cast<AWOMCharacterGS>(PlayerCharacter);
	if (GSCharacter)
	{
		// 현재 캐릭터 타입에 맞는 문자 설정
		TypeNameTextBlock->SetText(FText::FromString(TEXT("대검")));

		// 현재 캐릭터 타입에 맞는 아이콘 로드 및 설정
		FString WeaponType = UI_IMAGE_WEAPON_PATH TEXT("GreatSword") + FString::FromInt(CurrentWeaponLevel);
		UTexture2D* WeaponIconPath = UWOMGameSingleton::Get().GetOrLoadObject<UTexture2D>(*WeaponType);
		ItemImageBlock->SetBrushFromTexture(WeaponIconPath);

		return;
	}

	AWOMCharacterSS* SSCharacter = Cast<AWOMCharacterSS>(PlayerCharacter);
	if (SSCharacter)
	{
		// 현재 캐릭터 타입에 맞는 문자 설정
		TypeNameTextBlock->SetText(FText::FromString(TEXT("한손검")));

		// 현재 캐릭터 타입에 맞는 아이콘 로드 및 설정
		FString WeaponType = UI_IMAGE_WEAPON_PATH TEXT("SwordShield") + FString::FromInt(CurrentWeaponLevel);
		UTexture2D* WeaponIconPath = UWOMGameSingleton::Get().GetOrLoadObject<UTexture2D>(*WeaponType);
		ItemImageBlock->SetBrushFromTexture(WeaponIconPath);

		return;
	}

	AWOMCharacterBow* BowCharacter = Cast<AWOMCharacterBow>(PlayerCharacter);
	if (BowCharacter)
	{
		// 현재 캐릭터 타입에 맞는 문자 설정
		TypeNameTextBlock->SetText(FText::FromString(TEXT("활")));

		// 현재 캐릭터 타입에 맞는 아이콘 로드 및 설정
		FString WeaponType = UI_IMAGE_WEAPON_PATH TEXT("Bow") + FString::FromInt(CurrentWeaponLevel);
		UTexture2D* WeaponIconPath = UWOMGameSingleton::Get().GetOrLoadObject<UTexture2D>(*WeaponType);
		ItemImageBlock->SetBrushFromTexture(WeaponIconPath);

		return;
	}
}

void UWOMWeaponUpgradeWidget::WeaponUpgradeCompleteSetting()
{
	// 무기 아이콘 변경
	FString ResourcePath = UI_IMAGE_PATH WEAPON_UPGRADE_ICON;
	UTexture2D* ResourceImage = UWOMGameSingleton::Get().GetOrLoadObject<UTexture2D>(*ResourcePath);
	ItemImageBlock->SetBrushFromTexture(ResourceImage);

	// 재료 아이콘 변경
	ResourcePath = UI_IMAGE_PATH WEAPON_UPGRADE_INGREDIENT_ICON;
	ResourceImage = UWOMGameSingleton::Get().GetOrLoadObject<UTexture2D>(*ResourcePath);
	IngredientImageBlock->SetBrushFromTexture(ResourceImage);

	// 알맞은 텍스트 설정
	FString TextString = TEXT("");
	TypeNameTextBlock->SetText(FText::FromString(TextString));

	TextString = TEXT("장비가 최대로 강화된 상태입니다!");
	InfoMessageTextBlock->SetText(FText::FromString(TextString));

	TextString = TEXT("도로롱 조아");
	RequiredTextBlock->SetText(FText::FromString(TextString));

	TextString = TEXT("");
	IngredientNameTextBlock->SetText(FText::FromString(TextString));
}

void UWOMWeaponUpgradeWidget::RequestWeaponUpgrade()
{
	if (!PlayerCharacterRef)
	{
		UE_LOG(LogTemp, Warning, TEXT("PlayerCharacterRef is NULL"));
		return;
	}

	// 현재 무기 레벨에 맞는 강화 재료를 가지고 있는지 확인
	int32 CurrentWeaponLevel = PlayerCharacterRef->GetWeaponLevel();

	FWOMWeaponUpgradeData CurrentWeaponUpgradeData;
	bool IsSuccess = UWOMGameSingleton::Get().GetWeaponUpgradeData(CurrentWeaponLevel, CurrentWeaponUpgradeData);

	if (!IsSuccess)
	{
		UE_LOG(LogTemp, Warning, TEXT("Get Weapon Upgrade Data Failed"));
		return;
	}

	UInventoryComponent* PlayerInventory = PlayerCharacterRef->GetInventory();
	if (!PlayerInventory)
	{
		UE_LOG(LogTemp, Warning, TEXT("PlayerInventory is NULL"));
		return;
	}

	if (!PlayerInventory->HasItem(
		CurrentWeaponUpgradeData.StepMaterials[0].ItemID,
		CurrentWeaponUpgradeData.StepMaterials[0].RequiredCount))
	{
		// 강화 재료 없을 때 표시
		TypeNameTextBlock->SetText(FText::FromString(TEXT("")));
		InfoMessageTextBlock->SetText(FText::FromString(TEXT("강화 재료가 부족합니다!")));
		return;
	}

	CurrentWeaponLevel = FMath::Clamp<int32>(CurrentWeaponLevel + 1, 0, 3);
	
	// 무기 레벨 증가
	PlayerCharacterRef->SetWeaponLevel(CurrentWeaponLevel);
	
	// 인벤토리에서 강화 재료 제거
	PlayerInventory->RemoveItem(
		CurrentWeaponUpgradeData.StepMaterials[0].ItemID,
		CurrentWeaponUpgradeData.StepMaterials[0].RequiredCount);

	// ToDone : 강화 효과 VFX
	PlayerCharacterRef->PlayWeaponUpgradeVFX(0);
	
	if (SuccessSoundAsset || GetWorld())
	{
		USoundBase* SoundAsset = UWOMGameSingleton::Get().GetOrLoadObject<USoundBase>(
			FName(SuccessSoundAsset.ToSoftObjectPath().GetAssetPathString()));

		if (SoundAsset)
		{
			UGameplayStatics::PlaySound2D(GetWorld(), SoundAsset);
		}
	}

	MenuClose();
}
