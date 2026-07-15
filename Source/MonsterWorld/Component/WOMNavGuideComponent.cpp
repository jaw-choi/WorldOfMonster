// Fill out your copyright notice in the Description page of Project Settings.


#include "Component/WOMNavGuideComponent.h"

#include "Components/SplineComponent.h"
#include "Engine/TargetPoint.h"
#include "GameFramework/Character.h"
#include "Kismet/GameplayStatics.h"

#include "NavigationSystem.h"
#include "NavigationPath.h"

#include "NiagaraComponent.h"
#include "NiagaraSystem.h"

#include "Player/Character/WOMCharacterBase.h"

// Sets default values for this component's properties
UWOMNavGuideComponent::UWOMNavGuideComponent()
{
	// Set this component to be initialized when the game starts, and to be ticked every frame.  You can turn these features
	// off to improve performance if you don't need them.
	PrimaryComponentTick.bCanEverTick = true;
	PrimaryComponentTick.bStartWithTickEnabled = false;

	//// 컴포넌트 생성 및 계층 구조 설정
	//SplineComponent = CreateDefaultSubobject<USplineComponent>(TEXT("NavSpline"));
	//
	//// 파티클 컴포넌트 생성 및 스플라인에 부착
	//GuideNiagaraComponent = CreateDefaultSubobject<UNiagaraComponent>(TEXT("GuideNiagaraComponent"));
	//GuideNiagaraComponent->SetupAttachment(SplineComponent);
	//GuideNiagaraComponent->SetAutoActivate(false); // 길을 찾기 전이므로 끔
	//
	//// 애셋 로드 (파티클 애셋).
	//
	static ConstructorHelpers::FObjectFinder<UNiagaraSystem> ParticleAsset(
		TEXT("/Game/Systems/Navigation/GuideParticle.GuideParticle"));
	if (ParticleAsset.Succeeded())
	{
		Particle = ParticleAsset.Object;
	}

	static ConstructorHelpers::FObjectFinder<USoundBase> SoundAsset(
		TEXT("/Game/WorldOfMonster/Sounds/UI/GuideBug.GuideBug"));
	if (SoundAsset.Succeeded())
	{
		StartSound = SoundAsset.Object;
	}
}


// Called when the game starts
void UWOMNavGuideComponent::BeginPlay()
{
	Super::BeginPlay();

	AActor* OwnerActor = GetOwner();
	
	if (OwnerActor)
	{
		// 1. 런타임에 스플라인 동적 생성 및 등록
		SplineComponent = NewObject<USplineComponent>(OwnerActor, TEXT("NavSpline"));
		SplineComponent->SetupAttachment(OwnerActor->GetRootComponent());
		SplineComponent->SetAbsolute(true, true, true); // 플레이어가 움직여도 스플라인 경로가 따라 움직이지 않도록 월드 좌표에 고정합니다!
		SplineComponent->RegisterComponent(); // 필수

		// 2. 런타임에 나이아가라 동적 생성 및 등록
		GuideNiagaraComponent = NewObject<UNiagaraComponent>(OwnerActor, TEXT("GuideNiagaraComponent"));
		GuideNiagaraComponent->SetupAttachment(SplineComponent);
		GuideNiagaraComponent->SetAutoActivate(false);

		if (Particle)
		{
			GuideNiagaraComponent->SetAsset(Particle);
		}
		GuideNiagaraComponent->RegisterComponent(); // 필수
	}
}


// Called every frame
void UWOMNavGuideComponent::TickComponent(float DeltaTime, ELevelTick TickType,
                                          FActorComponentTickFunction* ThisTickFunction)
{
	Super::TickComponent(DeltaTime, TickType, ThisTickFunction);
	
	// 소유 캐릭터가 전투 중인지 확인
	bool bIsOwnerInCombat = false;
	AWOMCharacterBase* OwnerCharacter = Cast<AWOMCharacterBase>(GetOwner());
	if (OwnerCharacter)
	{
		bIsOwnerInCombat = OwnerCharacter->IsInCombat();
	}

	// 파티클 가시성 조절: 전투 중이면 숨기고, 아니면 표시
	if (GuideNiagaraComponent)
	{
		// 전투 중이거나 가이드가 비활성 상태면 숨김
		bool bShouldHide = bIsOwnerInCombat || !bIsGuideActive;
		
		if (GuideNiagaraComponent->IsVisible() == bShouldHide)
		{
			GuideNiagaraComponent->SetHiddenInGame(bShouldHide);
		}
	}

	// 전투 중이면 아래 이동 로직은 건너뜀
	if (bIsOwnerInCombat) return;

	// 파티클이 켜져있으며, 스플라인 점이 2개 이상일 때만 움직입니다.
	if (bIsGuideActive && GuideNiagaraComponent && SplineComponent && SplineComponent->GetNumberOfSplinePoints() > 1)
	{
		// 목표 지점 결정 (액터 우선, 그다음 좌표)
		FVector Destination;
		bool bHasTarget = false;

		if (TargetActor)
		{
			Destination = TargetActor->GetActorLocation();
			bHasTarget = true;
		}
		else if (!TargetLocation.IsZero())
		{
			Destination = TargetLocation;
			bHasTarget = true;
		}

		if (!bHasTarget)
		{
			if (bIsGuideActive)
			{
				StopNavigationPath();
			}
			return;
		}

		// 0. 종료 조건 추가: 플레이어가 목적지(TargetActor 또는 좌표)의 2미터 이내로 접근하면 가이드를 종료합니다.
		float DistanceToTarget = FVector::Dist(GetOwner()->GetActorLocation(), Destination);
		if (DistanceToTarget < 200.0f) // 200cm = 2m
		{
			StopNavigationPath();
			OnDestinationReached.Broadcast();
			return;
		}
		
		// 1. 플레이어가 현재 만들어진 스플라인 선상의 어디쯤에 있는지 계산
		ACharacter* PlayerCharacter = UGameplayStatics::GetPlayerCharacter(GetWorld(), 0);
		FVector ReferenceLocation = PlayerCharacter ? PlayerCharacter->GetActorLocation() : GetOwner()->GetActorLocation();
		
		float ClosestInputKey = SplineComponent->FindInputKeyClosestToWorldLocation(ReferenceLocation);
		float PlayerDistance = SplineComponent->GetDistanceAlongSplineAtSplineInputKey(ClosestInputKey);

		// 2. 시간에 따른 이동거리 증가
		CurrentDistanceAlongSpline += ParticleSpeed * DeltaTime;

		// 3. 안내 범위 설정
		float TotalLength = SplineComponent->GetSplineLength();

		// 4. 안내 벌레가 최종 목적지에 도달했거나, 플레이어보다 너무 멀리(예: 25m) 앞서가면 다시 플레이어 곁으로 되돌립니다.
		if (CurrentDistanceAlongSpline >= TotalLength || CurrentDistanceAlongSpline > PlayerDistance + 2500.0f)
		{
			CurrentDistanceAlongSpline = PlayerDistance;
		}
		
		// 5. 플레이어가 안내 벌레 보다 빨리 달려서 추월해 버렸다면 안내벌레를 플레이어 위치로 당겨옵니다.
		if (CurrentDistanceAlongSpline < PlayerDistance)
		{
			CurrentDistanceAlongSpline = PlayerDistance;
		}

		// 6. 스플라인의 위에서 현재 거리에 해당하는 3D 좌표 구하기 (월드 좌표)
		FVector NewLocation = SplineComponent->GetLocationAtDistanceAlongSpline(
			CurrentDistanceAlongSpline, ESplineCoordinateSpace::World);

		// 7. 파티클의 위치 업데이트
		GuideNiagaraComponent->SetWorldLocation(NewLocation);
	}
}

bool UWOMNavGuideComponent::UpdateNavigationPath()
{
	AActor* OwnerActor = GetOwner();

	// 1. 목표 위치 결정
	FVector Destination;
	bool bHasTarget = false;

	if (TargetActor)
	{
		Destination = TargetActor->GetActorLocation();
		bHasTarget = true;
	}
	else if (!TargetLocation.IsZero())
	{
		Destination = TargetLocation;
		bHasTarget = true;
	}

	// 주인이 없거나 목표가 없다면 실행 안함
	if (!OwnerActor || !bHasTarget) return false;

	// 네비게이션 시스템 가져오기
	UNavigationSystemV1* NavigationSystem = FNavigationSystem::GetCurrent<UNavigationSystemV1>(GetWorld());
	
	FVector StartLocation = OwnerActor->GetActorLocation();
	
	if (NavigationSystem)
	{
		UNavigationPath* NavigationPath = NavigationSystem->FindPathToLocationSynchronously(
			GetWorld(),
			StartLocation,
			Destination
		);

		if (NavigationPath && NavigationPath->IsValid() && NavigationPath->PathPoints.Num() > 1)
		{
			SplineComponent->ClearSplinePoints(); // 기존의 점 지우기

			for (const FVector& Point : NavigationPath->PathPoints)
			{
				FVector FloatingPoint = Point + FVector(0.0f, 0.0f, 80.0f);
				SplineComponent->AddSplinePoint(FloatingPoint, ESplineCoordinateSpace::World);
			}
			SplineComponent->UpdateSpline();

			// 🌟 길을 다시 찾았으니 파티클 활성화 (잠깐 꺼졌을 수도 있으니까)
			if (GuideNiagaraComponent && bIsGuideActive)
			{
				GuideNiagaraComponent->Activate(false);
			}

			return true;
		}
		else
		{
			// 🌟 길찾기 실패 시 가이드를 아예 끄지 말고, 
			// 🌟 그냥 스플라인만 지워서 안내 벌레가 멈추게만 함 (타이머는 계속 돌아감)
			if (SplineComponent)
			{
				SplineComponent->ClearSplinePoints();
				SplineComponent->UpdateSpline();
			}

			// 안내 벌레(파티클)도 잠깐 숨겨둠
			if (GuideNiagaraComponent)
			{
				GuideNiagaraComponent->Deactivate();
			}
		}
	}

	return false;
}

void UWOMNavGuideComponent::SetTargetActor(AActor* NewTarget)
{
	if (TargetActor != NewTarget)
	{
		TargetActor = NewTarget;
		TargetLocation = FVector::ZeroVector; // 액터를 설정하면 좌표는 초기화
		bIsPathCached = false;
		StopNavigationPath();
	}
}

void UWOMNavGuideComponent::ActivateNavigationPath()
{
	// Todo: 여러개의 흔적 오브젝트가 있을 경우 사용자가 여러개 처리하게될 상황이 있을 수 있으므로 대비가 필요.
	if (bIsGuideActive) return;

	if (!bIsPathCached)
	{
		if (UpdateNavigationPath())
		{
			bIsPathCached = true;
		}
		else
		{
			// 길을 찾지 못했다면 함수 종료
			return;
		}
	}

	bIsGuideActive = true;
	SetComponentTickEnabled(true);
	CurrentDistanceAlongSpline = 0.0f; // 항상 플레이어의 발밑에서 시작

	if (GuideNiagaraComponent)
	{
		GuideNiagaraComponent->Activate(true);
	}

	// 🌟 안내 시작 사운드 재생
	if (StartSound)
	{
		UGameplayStatics::PlaySound2D(GetWorld(), StartSound);
	}

	// 1초마다 주기적으로 경로를 갱신하도록 타이머 설정
	GetWorld()->GetTimerManager().SetTimer(
		NavUpdateTimerHandle,
		this,
		&UWOMNavGuideComponent::TimerUpdateNavigationPath,
		PathUpdateInterval,
		true
	);
}

void UWOMNavGuideComponent::RequestNewPath()
{
	// 기존의 캐시를 무효화
	bIsPathCached = false;
	StopNavigationPath();

	// 가이드 요청
	ActivateNavigationPath();
}

void UWOMNavGuideComponent::StopNavigationPath()
{
	bIsGuideActive = false;
	CurrentDistanceAlongSpline = 0.0f;
	SetComponentTickEnabled(false);

	if (GuideNiagaraComponent && GuideNiagaraComponent->IsActive())
	{
		GuideNiagaraComponent->Deactivate();
	}

	// 타이머 해제
	if (GetWorld())
	{
		GetWorld()->GetTimerManager().ClearTimer(NavUpdateTimerHandle);
	}
}

void UWOMNavGuideComponent::TimerUpdateNavigationPath()
{
	UpdateNavigationPath();
}
