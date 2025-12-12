// Copyright Epic Games, Inc. All Rights Reserved.

#include "Buildings/RTSBuildingBase.h"
#include "Components/RTSFactionComponent.h"
#include "Components/BoxComponent.h"
#include "Net/UnrealNetwork.h"

ARTSBuildingBase::ARTSBuildingBase()
{
	PrimaryActorTick.bCanEverTick = true;
	bReplicates = true;

	// Create root
	RootScene = CreateDefaultSubobject<USceneComponent>(TEXT("RootScene"));
	RootComponent = RootScene;

	// Create mesh
	BuildingMesh = CreateDefaultSubobject<UStaticMeshComponent>(TEXT("BuildingMesh"));
	BuildingMesh->SetupAttachment(RootComponent);
	BuildingMesh->SetCollisionProfileName(TEXT("BlockAll"));

	// Create placement bounds
	PlacementBounds = CreateDefaultSubobject<UBoxComponent>(TEXT("PlacementBounds"));
	PlacementBounds->SetupAttachment(RootComponent);
	PlacementBounds->SetCollisionProfileName(TEXT("OverlapAll"));
	PlacementBounds->SetBoxExtent(FVector(100, 100, 150));

	// Create faction component
	FactionComponent = CreateDefaultSubobject<URTSFactionComponent>(TEXT("FactionComponent"));

	// Default values
	BuildingState = ERTSBuildingState::Blueprint;
	CurrentHealth = 0.0f;
	ConstructionProgress = 0.0f;
	bIsBlueprintMode = false;
}

void ARTSBuildingBase::BeginPlay()
{
	Super::BeginPlay();

	// Set placement bounds size from building data
	PlacementBounds->SetBoxExtent(BuildingData.BuildingSize * 0.5f);

	UpdateVisuals();
}

void ARTSBuildingBase::Tick(float DeltaTime)
{
	Super::Tick(DeltaTime);
}

void ARTSBuildingBase::GetLifetimeReplicatedProps(TArray<FLifetimeProperty>& OutLifetimeProps) const
{
	Super::GetLifetimeReplicatedProps(OutLifetimeProps);

	DOREPLIFETIME(ARTSBuildingBase, BuildingState);
	DOREPLIFETIME(ARTSBuildingBase, CurrentHealth);
	DOREPLIFETIME(ARTSBuildingBase, ConstructionProgress);
}

// ============================================
// CONSTRUCTION
// ============================================

void ARTSBuildingBase::StartConstruction()
{
	if (BuildingState != ERTSBuildingState::Blueprint)
	{
		return;
	}

	SetBuildingState(ERTSBuildingState::UnderConstruction);
	ConstructionProgress = 0.0f;
	CurrentHealth = BuildingData.MaxHealth * 0.1f; // Start with 10% health

	UE_LOG(LogTemp, Log, TEXT("Building construction started: %s"), *BuildingData.DisplayName);
}

void ARTSBuildingBase::AddConstructionProgress(float Progress)
{
	if (BuildingState != ERTSBuildingState::UnderConstruction)
	{
		return;
	}

	ConstructionProgress = FMath::Clamp(ConstructionProgress + Progress, 0.0f, 1.0f);
	OnConstructionProgress.Broadcast(ConstructionProgress);

	// Increase health proportionally
	float TargetHealth = BuildingData.MaxHealth * ConstructionProgress;
	CurrentHealth = FMath::Max(CurrentHealth, TargetHealth);

	// Check for completion
	if (ConstructionProgress >= 1.0f)
	{
		OnConstructionComplete();
	}
}

void ARTSBuildingBase::CancelConstruction()
{
	if (BuildingState == ERTSBuildingState::UnderConstruction || BuildingState == ERTSBuildingState::Blueprint)
	{
		// TODO: Refund resources (partial)
		Destroy();
	}
}

// ============================================
// HEALTH
// ============================================

void ARTSBuildingBase::ApplyDamage(float Damage, AActor* DamageCauser)
{
	if (BuildingState == ERTSBuildingState::Destroyed || BuildingState == ERTSBuildingState::Blueprint)
	{
		return;
	}

	float OldHealth = CurrentHealth;
	CurrentHealth = FMath::Max(0.0f, CurrentHealth - Damage);

	OnHealthChanged.Broadcast(CurrentHealth, BuildingData.MaxHealth);

	// Check for damage threshold
	if (CurrentHealth < BuildingData.MaxHealth * 0.3f && BuildingState == ERTSBuildingState::Operational)
	{
		SetBuildingState(ERTSBuildingState::Damaged);
	}

	// Check for destruction
	if (CurrentHealth <= 0.0f)
	{
		OnBuildingDestroyed();
	}

	UE_LOG(LogTemp, Log, TEXT("Building damaged: %s (%.0f -> %.0f)"), *BuildingData.DisplayName, OldHealth, CurrentHealth);
}

void ARTSBuildingBase::Repair(float RepairAmount)
{
	if (BuildingState == ERTSBuildingState::Destroyed || BuildingState == ERTSBuildingState::Blueprint)
	{
		return;
	}

	CurrentHealth = FMath::Min(BuildingData.MaxHealth, CurrentHealth + RepairAmount);
	OnHealthChanged.Broadcast(CurrentHealth, BuildingData.MaxHealth);

	// Restore operational state if repaired enough
	if (CurrentHealth >= BuildingData.MaxHealth * 0.5f && BuildingState == ERTSBuildingState::Damaged)
	{
		SetBuildingState(ERTSBuildingState::Operational);
	}
}

float ARTSBuildingBase::GetHealthPercent() const
{
	if (BuildingData.MaxHealth <= 0.0f)
	{
		return 0.0f;
	}
	return CurrentHealth / BuildingData.MaxHealth;
}

// ============================================
// STATE
// ============================================

void ARTSBuildingBase::SetBuildingState(ERTSBuildingState NewState)
{
	if (BuildingState != NewState)
	{
		ERTSBuildingState OldState = BuildingState;
		BuildingState = NewState;
		OnStateChanged.Broadcast(OldState, NewState);
		UpdateVisuals();
	}
}

// ============================================
// PLACEMENT
// ============================================

bool ARTSBuildingBase::IsPlacementValid() const
{
	// Check for overlapping buildings
	TArray<AActor*> OverlappingActors;
	PlacementBounds->GetOverlappingActors(OverlappingActors, ARTSBuildingBase::StaticClass());

	for (AActor* Actor : OverlappingActors)
	{
		if (Actor != this)
		{
			return false; // Overlapping with another building
		}
	}

	// TODO: Check for flat ground if required
	// TODO: Check for valid terrain type

	return true;
}

void ARTSBuildingBase::SetBlueprintMode(bool bEnable)
{
	bIsBlueprintMode = bEnable;

	if (bEnable)
	{
		SetBuildingState(ERTSBuildingState::Blueprint);
		// Disable collision for placement
		BuildingMesh->SetCollisionEnabled(ECollisionEnabled::NoCollision);
	}
	else
	{
		BuildingMesh->SetCollisionEnabled(ECollisionEnabled::QueryAndPhysics);
	}

	UpdateVisuals();
}

// ============================================
// INTERNAL
// ============================================

void ARTSBuildingBase::OnConstructionComplete()
{
	SetBuildingState(ERTSBuildingState::Operational);
	CurrentHealth = BuildingData.MaxHealth;
	ConstructionProgress = 1.0f;

	UE_LOG(LogTemp, Log, TEXT("Building construction complete: %s"), *BuildingData.DisplayName);
}

void ARTSBuildingBase::OnBuildingDestroyed()
{
	SetBuildingState(ERTSBuildingState::Destroyed);

	// Could spawn rubble, play effects, etc.
	UE_LOG(LogTemp, Log, TEXT("Building destroyed: %s"), *BuildingData.DisplayName);
}

void ARTSBuildingBase::UpdateVisuals()
{
	if (!BuildingMesh)
	{
		return;
	}

	UMaterialInterface* Material = nullptr;

	switch (BuildingState)
	{
		case ERTSBuildingState::Blueprint:
			Material = BlueprintMaterial;
			break;
		case ERTSBuildingState::UnderConstruction:
			Material = ConstructionMaterial;
			break;
		case ERTSBuildingState::Operational:
			Material = OperationalMaterial;
			break;
		case ERTSBuildingState::Damaged:
			Material = DamagedMaterial ? DamagedMaterial : OperationalMaterial;
			break;
		case ERTSBuildingState::Destroyed:
			// Could swap to rubble mesh
			break;
	}

	if (Material)
	{
		BuildingMesh->SetMaterial(0, Material);
	}
}

void ARTSBuildingBase::OnRep_BuildingState()
{
	UpdateVisuals();
}

