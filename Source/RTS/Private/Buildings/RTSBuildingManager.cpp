// Copyright Epic Games, Inc. All Rights Reserved.

#include "Buildings/RTSBuildingManager.h"
#include "Buildings/RTSBuildingBase.h"
#include "Core/RTSResourceManager.h"
#include "Components/RTSFactionComponent.h"
#include "Net/UnrealNetwork.h"

ARTSBuildingManager::ARTSBuildingManager()
{
	PrimaryActorTick.bCanEverTick = false;
	bReplicates = true;
	OwningFactionID = 0;
	ResourceManager = nullptr;
	PlacingBuilding = nullptr;
}

void ARTSBuildingManager::BeginPlay()
{
	Super::BeginPlay();
}

void ARTSBuildingManager::GetLifetimeReplicatedProps(TArray<FLifetimeProperty>& OutLifetimeProps) const
{
	Super::GetLifetimeReplicatedProps(OutLifetimeProps);
}

// ============================================
// PLACEMENT
// ============================================

ARTSBuildingBase* ARTSBuildingManager::StartBuildingPlacement(TSubclassOf<ARTSBuildingBase> BuildingClass)
{
	if (!BuildingClass)
	{
		return nullptr;
	}

	// Cancel any existing placement
	if (PlacingBuilding)
	{
		CancelBuildingPlacement(PlacingBuilding);
	}

	// Spawn building in blueprint mode
	FActorSpawnParameters SpawnParams;
	SpawnParams.SpawnCollisionHandlingOverride = ESpawnActorCollisionHandlingMethod::AlwaysSpawn;

	PlacingBuilding = GetWorld()->SpawnActor<ARTSBuildingBase>(BuildingClass, FVector::ZeroVector, FRotator::ZeroRotator, SpawnParams);
	
	if (PlacingBuilding)
	{
		PlacingBuilding->SetBlueprintMode(true);
		
		// Set faction
		if (URTSFactionComponent* FactionComp = PlacingBuilding->FactionComponent)
		{
			FactionComp->SetFactionID(OwningFactionID);
		}
	}

	return PlacingBuilding;
}

bool ARTSBuildingManager::ConfirmBuildingPlacement(ARTSBuildingBase* Building)
{
	if (!Building || Building != PlacingBuilding)
	{
		return false;
	}

	// Validate placement
	if (!CanPlaceBuilding(Building))
	{
		UE_LOG(LogTemp, Warning, TEXT("Cannot place building: invalid location"));
		return false;
	}

	// Check and pay costs
	if (ResourceManager)
	{
		if (!ResourceManager->CanAffordGlobal(Building->BuildingData.BuildCosts))
		{
			UE_LOG(LogTemp, Warning, TEXT("Cannot place building: insufficient resources"));
			return false;
		}

		ResourceManager->PayCostsGlobal(Building->BuildingData.BuildCosts);
	}

	// Disable blueprint mode and start construction
	Building->SetBlueprintMode(false);
	Building->StartConstruction();

	// Register and track
	RegisterBuilding(Building);
	OnBuildingPlaced.Broadcast(Building, OwningFactionID);

	// Bind to state changes
	Building->OnStateChanged.AddDynamic(this, &ARTSBuildingManager::OnBuildingStateChanged);

	PlacingBuilding = nullptr;
	return true;
}

void ARTSBuildingManager::CancelBuildingPlacement(ARTSBuildingBase* Building)
{
	if (Building && Building == PlacingBuilding)
	{
		Building->Destroy();
		PlacingBuilding = nullptr;
	}
}

bool ARTSBuildingManager::CanPlaceBuilding(ARTSBuildingBase* Building) const
{
	if (!Building)
	{
		return false;
	}

	return Building->IsPlacementValid();
}

// ============================================
// CONSTRUCTION
// ============================================

TArray<ARTSBuildingBase*> ARTSBuildingManager::GetBuildingsUnderConstruction() const
{
	TArray<ARTSBuildingBase*> Result;
	for (ARTSBuildingBase* Building : Buildings)
	{
		if (Building && Building->GetBuildingState() == ERTSBuildingState::UnderConstruction)
		{
			Result.Add(Building);
		}
	}
	return Result;
}

TArray<ARTSBuildingBase*> ARTSBuildingManager::GetOperationalBuildings() const
{
	TArray<ARTSBuildingBase*> Result;
	for (ARTSBuildingBase* Building : Buildings)
	{
		if (Building && Building->IsOperational())
		{
			Result.Add(Building);
		}
	}
	return Result;
}

// ============================================
// QUERIES
// ============================================

TArray<ARTSBuildingBase*> ARTSBuildingManager::GetBuildingsByType(TSubclassOf<ARTSBuildingBase> BuildingClass) const
{
	TArray<ARTSBuildingBase*> Result;
	for (ARTSBuildingBase* Building : Buildings)
	{
		if (Building && Building->IsA(BuildingClass))
		{
			Result.Add(Building);
		}
	}
	return Result;
}

ARTSBuildingBase* ARTSBuildingManager::GetNearestBuilding(FVector Location, TSubclassOf<ARTSBuildingBase> BuildingClass) const
{
	ARTSBuildingBase* Nearest = nullptr;
	float NearestDistance = TNumericLimits<float>::Max();

	for (ARTSBuildingBase* Building : Buildings)
	{
		if (!Building || Building->IsDestroyed())
		{
			continue;
		}

		if (BuildingClass && !Building->IsA(BuildingClass))
		{
			continue;
		}

		float Distance = FVector::Distance(Location, Building->GetActorLocation());
		if (Distance < NearestDistance)
		{
			NearestDistance = Distance;
			Nearest = Building;
		}
	}

	return Nearest;
}

// ============================================
// REGISTRATION
// ============================================

void ARTSBuildingManager::RegisterBuilding(ARTSBuildingBase* Building)
{
	if (Building && !Buildings.Contains(Building))
	{
		Buildings.Add(Building);
	}
}

void ARTSBuildingManager::UnregisterBuilding(ARTSBuildingBase* Building)
{
	Buildings.Remove(Building);
}

// ============================================
// INTERNAL
// ============================================

void ARTSBuildingManager::OnBuildingStateChanged(ERTSBuildingState OldState, ERTSBuildingState NewState)
{
	// Find the building that changed
	for (ARTSBuildingBase* Building : Buildings)
	{
		if (!Building)
		{
			continue;
		}

		if (Building->GetBuildingState() == NewState)
		{
			if (NewState == ERTSBuildingState::Operational && OldState == ERTSBuildingState::UnderConstruction)
			{
				OnBuildingCompleted.Broadcast(Building, OwningFactionID);
			}
			else if (NewState == ERTSBuildingState::Destroyed)
			{
				OnBuildingDestroyed.Broadcast(Building, OwningFactionID);
			}
		}
	}
}

