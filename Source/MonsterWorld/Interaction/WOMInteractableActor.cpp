// Fill out your copyright notice in the Description page of Project Settings.


#include "Interaction/WOMInteractableActor.h"
#include "Components/StaticMeshComponent.h"
#include "Components/SphereComponent.h"
#include "Components/WidgetComponent.h"
#include "Materials/MaterialInstanceDynamic.h"
#include "GameData/WOMGameSingleton.h"
#include "Player/UI/WOMInteractionUI.h"
#include "Player/Item/WOMItemType.h"
#include "Player/Character/WOMCharacterBase.h"
#include "Component/WOMNavGuideComponent.h"
#include "Game/WOMGameInstance.h"
#include "Player/UI/WOMTutorialWidget.h"

// Sets default values
AWOMInteractableActor::AWOMInteractableActor()
{
	PrimaryActorTick.bCanEverTick = true;

	// 1. 메쉬 컴포넌트 설정
	MeshComponent = CreateDefaultSubobject<UStaticMeshComponent>(TEXT("MeshComponent"));
	RootComponent = MeshComponent;
	
	// 메쉬의 오브젝트 타입을 상호작용 채널로 설정 (이게 핵심!)
	MeshComponent->SetCollisionObjectType(ECC_GameTraceChannel4);
	MeshComponent->SetCollisionProfileName(TEXT("BlockAllDynamic")); 
	MeshComponent->SetCollisionResponseToChannel(ECC_GameTraceChannel2, ECR_Overlap);
	MeshComponent->SetCollisionResponseToChannel(ECC_Pawn, ECR_Overlap);
    
	// 2. 근접 감지용 스피어 콜리전 설정
	ProximityDetector = CreateDefaultSubobject<USphereComponent>(TEXT("ProximityDetector"));
	ProximityDetector->SetupAttachment(RootComponent);
	ProximityDetector->SetSphereRadius(500.0f); // 감지 범위: 5m
    
	// 구체는 트레이스를 막으면 안 됨! 오직 감지만 해야 함
	ProximityDetector->SetCollisionProfileName(TEXT("Trigger")); 
	ProximityDetector->SetCollisionEnabled(ECollisionEnabled::QueryOnly);
	// 트레이스 채널은 통과(Ignore/Overlap)시켜야 메쉬에 닿음
	ProximityDetector->SetCollisionResponseToChannel(ECC_GameTraceChannel2, ECR_Ignore);
	ProximityDetector->SetCollisionResponseToChannel(ECC_Pawn, ECR_Overlap);

	// 3. 외곽선 메쉬 설정
	OutlineMeshComponent = CreateDefaultSubobject<UStaticMeshComponent>(TEXT("OutlineMeshComponent"));
	OutlineMeshComponent->SetupAttachment(RootComponent);
  
	OutlineMeshComponent->SetCollisionEnabled(ECollisionEnabled::NoCollision);
	OutlineMeshComponent->SetVisibility(false);

	// 4. 위젯 컴포넌트 설정
	InteractionWidgetComponent = CreateDefaultSubobject<UWidgetComponent>(TEXT("InteractionWidget"));
	InteractionWidgetComponent->SetupAttachment(RootComponent);

	static ConstructorHelpers::FClassFinder<UWOMInteractionUI> InteractionWidgetRef(
		TEXT("/Game/Player/UI/WBP_InteractionUI.WBP_InteractionUI_C")
	);

	
	if (InteractionWidgetRef.Succeeded())
	{
		InteractionWidgetComponent->SetWidgetClass(InteractionWidgetRef.Class);
		InteractionWidgetComponent->SetWidgetSpace(EWidgetSpace::Screen);
		InteractionWidgetComponent->SetRelativeLocation(FVector(0.0f, 0.0f, 80.0f));
		InteractionWidgetComponent->SetDrawAtDesiredSize(true);
		InteractionWidgetComponent->SetPivot(FVector2D(0.5f, 1.0f));
		InteractionWidgetComponent->SetCollisionEnabled(ECollisionEnabled::NoCollision);
		InteractionWidgetComponent->SetVisibility(false);
	}
	
	static ConstructorHelpers::FClassFinder<UUserWidget> TutorialWidgetRef(
	TEXT("/Game/Player/UI/WBP_Tutorial.WBP_Tutorial_C")); // 실제 경로에 맞게 수정하세요!
	
	ProximityDetector->OnComponentBeginOverlap.AddDynamic(this, &AWOMInteractableActor::OnOverlapBegin);
	ProximityDetector->OnComponentEndOverlap.AddDynamic(this, &AWOMInteractableActor::OnOverlapEnd);
;

	if (TutorialWidgetRef.Succeeded())
	{
		TutorialWidgetClass = TutorialWidgetRef.Class;
	}
}

void AWOMInteractableActor::SetOwnedItemInfo(const FName InItemID, const int32 InItemCount)
{
	ItemInfo.ItemID = InItemID;
	ItemInfo.ItemCount = InItemCount;
}

// Called when the game starts or when spawned
void AWOMInteractableActor::BeginPlay()
{
	Super::BeginPlay();
	
	// 본체가 아닌 '외곽선 메쉬'에서 머티리얼을 가져옵니다.
	if (OutlineMeshComponent) {
		DynamicMaterialInstance = OutlineMeshComponent->CreateAndSetMaterialInstanceDynamic(0);
		OutlineMeshComponent->SetVisibility(false);
	}

	if (DynamicMaterialInstance) {
		DynamicMaterialInstance->SetScalarParameterValue(TEXT("OverallOffset"), 0.0f);
	}

	// 위젯 초기화 및 캐싱
	if (InteractionWidgetComponent)
	{
		InteractionWidgetComponent->InitWidget();
		UUserWidget* UserWidget = InteractionWidgetComponent->GetUserWidgetObject();
		UIWidget = Cast<UWOMInteractionUI>(UserWidget);
	}
}

// Called every frame
void AWOMInteractableActor::Tick(float DeltaTime)
{
	Super::Tick(DeltaTime);
	
	if (OutlineMeshComponent && OutlineMeshComponent->IsVisible())
	{
		CurrentBrightness = FMath::FInterpTo(CurrentBrightness, TargetBrightness, DeltaTime, FadeSpeed);

		if (DynamicMaterialInstance) 
		{
			DynamicMaterialInstance->SetScalarParameterValue(TEXT("OutlineBrightness"), CurrentBrightness);
			float CurrentOffset = FMath::Clamp(CurrentBrightness / 50.0f, 0.0f, 1.0f); 
			DynamicMaterialInstance->SetScalarParameterValue(TEXT("OverallOffset"), CurrentOffset);
		}

		if (TargetBrightness <= 0.01f && CurrentBrightness <= 0.01f) {
			OutlineMeshComponent->SetVisibility(false); 
		}
	}
}

void AWOMInteractableActor::Interact(class AWOMCharacterBase* PlayerCharacter)
{
	if (!PlayerCharacter)
	{
		UE_LOG(LogTemp, Log, TEXT("Interacted Player is NULL"));
		return;
	}
	UE_LOG(LogTemp, Log, TEXT("%s: Interact"), *GetName());

	// 네비게이션 가이드가 설정되어 있다면 활성화
	if (GuideTargetActor)
	{
		UWOMNavGuideComponent* NavGuide = PlayerCharacter->GetNavGuide();
		if (NavGuide)
		{
			NavGuide->SetTargetActor(GuideTargetActor);
			NavGuide->RequestNewPath();
		}
	}
}

void AWOMInteractableActor::ToggleInteractionUI(uint32 bShow)
{
	if (InteractionWidgetComponent)
	{
		InteractionWidgetComponent->SetVisibility(bShow == 1);

		if (bShow && UIWidget && !ItemInfo.ItemID.IsNone())
		{
			FText ItemNameText = UWOMGameSingleton::Get().GetItemData(ItemInfo.ItemID).ItemName;
			UIWidget->SetInteractionText(ItemNameText);
		}
	}
	
	UWOMGameInstance* GameInstance = Cast<UWOMGameInstance>(GetGameInstance());
	
	if (!GameInstance->GetTutorialFlags(3))
	{
		
		UUserWidget* WOMTutorialWidget = CreateWidget<UUserWidget>(GetWorld(), TutorialWidgetClass);
		
		if (WOMTutorialWidget)
		{
			UWOMTutorialWidget* TutorialWidget = Cast<UWOMTutorialWidget>(WOMTutorialWidget);
			if (TutorialWidget)
			{
				TutorialWidget->AddToViewport();
				// 고정된 숫자 1 대신, 변수 TutorialIndex를 사용!
				TutorialWidget->TutorialOpen(3); 
				
			}
		}
		
		GameInstance->SetTutorialFlags(3);
	}
}

void AWOMInteractableActor::SetHighlightInteractableUI(uint32 bShow)
{
	if (bShow)
	{
		TargetBrightness = 50.0f;
		// 실제로 메시가 설정되어 있을 때만 아웃라인을 켬
		if (OutlineMeshComponent && OutlineMeshComponent->GetStaticMesh())
		{
			OutlineMeshComponent->SetVisibility(true);
		}
	}
	else
	{
		TargetBrightness = 0.0f;
	}

	if (UIWidget)
	{
		UIWidget->SetBorderHighlight(bShow == 1);
	}
}

void AWOMInteractableActor::OnOverlapBegin(UPrimitiveComponent* OverlappedComp, AActor* OtherActor,
	UPrimitiveComponent* OtherComp, int32 OtherBodyIndex, bool bFromSweep, const FHitResult& SweepResult)
{
	SetHighlightInteractableUI(1);
}

void AWOMInteractableActor::OnOverlapEnd(UPrimitiveComponent* OverlappedComp, AActor* OtherActor,
	UPrimitiveComponent* OtherComp, int32 OtherBodyIndex)
{
	SetHighlightInteractableUI(0);
}
