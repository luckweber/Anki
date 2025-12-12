// Copyright Epic Games, Inc. All Rights Reserved.

#include "Components/RTSResourceComponent.h"
#include "Net/UnrealNetwork.h"

URTSResourceComponent::URTSResourceComponent()
{
	PrimaryComponentTick.bCanEverTick = false;
	SetIsReplicatedByDefault(true);
}

void URTSResourceComponent::BeginPlay()
{
	Super::BeginPlay();

	// Initialize resource node if applicable
	if (bIsResourceNode && NodeResourceType != ERTSResourceType::None)
	{
		FRTSResourceStorage& Storage = GetOrCreateStorage(NodeResourceType);
		Storage.CurrentAmount = NodeInitialAmount;
		Storage.MaxCapacity = NodeInitialAmount;
	}
}

void URTSResourceComponent::GetLifetimeReplicatedProps(TArray<FLifetimeProperty>& OutLifetimeProps) const
{
	Super::GetLifetimeReplicatedProps(OutLifetimeProps);

	// Note: Resources array replication may need custom handling for complex scenarios
	// For simple cases, using OnRep would be better
}

// ============================================
// RESOURCE MANAGEMENT
// ============================================

int32 URTSResourceComponent::AddResource(ERTSResourceType ResourceType, int32 Amount)
{
	if (ResourceType == ERTSResourceType::None || Amount <= 0)
	{
		return 0;
	}

	FRTSResourceStorage& Storage = GetOrCreateStorage(ResourceType);
	
	int32 AvailableSpace = Storage.MaxCapacity - Storage.CurrentAmount;
	int32 ActualAdded = FMath::Min(Amount, AvailableSpace);
	
	if (ActualAdded > 0)
	{
		int32 OldAmount = Storage.CurrentAmount;
		Storage.CurrentAmount += ActualAdded;
		OnResourceChanged.Broadcast(ResourceType, OldAmount, Storage.CurrentAmount);
	}

	return ActualAdded;
}

int32 URTSResourceComponent::RemoveResource(ERTSResourceType ResourceType, int32 Amount)
{
	if (ResourceType == ERTSResourceType::None || Amount <= 0)
	{
		return 0;
	}

	FRTSResourceStorage* Storage = FindStorage(ResourceType);
	if (!Storage)
	{
		return 0;
	}

	int32 ActualRemoved = FMath::Min(Amount, Storage->CurrentAmount);
	
	if (ActualRemoved > 0)
	{
		int32 OldAmount = Storage->CurrentAmount;
		Storage->CurrentAmount -= ActualRemoved;
		OnResourceChanged.Broadcast(ResourceType, OldAmount, Storage->CurrentAmount);

		// Check for depletion
		if (bIsResourceNode && Storage->CurrentAmount <= 0)
		{
			OnResourceDepleted.Broadcast(ResourceType, OldAmount);
		}
	}

	return ActualRemoved;
}

int32 URTSResourceComponent::GetResourceAmount(ERTSResourceType ResourceType) const
{
	const FRTSResourceStorage* Storage = FindStorage(ResourceType);
	return Storage ? Storage->CurrentAmount : 0;
}

int32 URTSResourceComponent::GetResourceCapacity(ERTSResourceType ResourceType) const
{
	const FRTSResourceStorage* Storage = FindStorage(ResourceType);
	return Storage ? Storage->MaxCapacity : 0;
}

int32 URTSResourceComponent::GetAvailableSpace(ERTSResourceType ResourceType) const
{
	const FRTSResourceStorage* Storage = FindStorage(ResourceType);
	return Storage ? Storage->GetAvailableSpace() : 0;
}

bool URTSResourceComponent::HasResource(ERTSResourceType ResourceType, int32 Amount) const
{
	return GetResourceAmount(ResourceType) >= Amount;
}

bool URTSResourceComponent::CanAfford(const TArray<FRTSResourceCost>& Costs) const
{
	for (const FRTSResourceCost& Cost : Costs)
	{
		if (!HasResource(Cost.ResourceType, Cost.Amount))
		{
			return false;
		}
	}
	return true;
}

bool URTSResourceComponent::PayCosts(const TArray<FRTSResourceCost>& Costs)
{
	// First check if we can afford
	if (!CanAfford(Costs))
	{
		return false;
	}

	// Remove resources
	for (const FRTSResourceCost& Cost : Costs)
	{
		RemoveResource(Cost.ResourceType, Cost.Amount);
	}

	return true;
}

int32 URTSResourceComponent::GetTotalStoredAmount() const
{
	int32 Total = 0;
	for (const FRTSResourceStorage& Storage : Resources)
	{
		Total += Storage.CurrentAmount;
	}
	return Total;
}

int32 URTSResourceComponent::GetTotalCapacity() const
{
	int32 Total = 0;
	for (const FRTSResourceStorage& Storage : Resources)
	{
		Total += Storage.MaxCapacity;
	}
	return Total;
}

// ============================================
// RESOURCE NODE
// ============================================

int32 URTSResourceComponent::ExtractResource(int32 Amount)
{
	if (!bIsResourceNode)
	{
		return 0;
	}

	return RemoveResource(NodeResourceType, Amount);
}

bool URTSResourceComponent::IsDepleted() const
{
	if (!bIsResourceNode)
	{
		return false;
	}

	return GetResourceAmount(NodeResourceType) <= 0;
}

// ============================================
// HELPERS
// ============================================

FRTSResourceStorage* URTSResourceComponent::FindStorage(ERTSResourceType ResourceType)
{
	for (FRTSResourceStorage& Storage : Resources)
	{
		if (Storage.ResourceType == ResourceType)
		{
			return &Storage;
		}
	}
	return nullptr;
}

const FRTSResourceStorage* URTSResourceComponent::FindStorage(ERTSResourceType ResourceType) const
{
	for (const FRTSResourceStorage& Storage : Resources)
	{
		if (Storage.ResourceType == ResourceType)
		{
			return &Storage;
		}
	}
	return nullptr;
}

FRTSResourceStorage& URTSResourceComponent::GetOrCreateStorage(ERTSResourceType ResourceType)
{
	FRTSResourceStorage* Existing = FindStorage(ResourceType);
	if (Existing)
	{
		return *Existing;
	}

	// Create new storage
	FRTSResourceStorage NewStorage;
	NewStorage.ResourceType = ResourceType;
	NewStorage.CurrentAmount = 0;
	NewStorage.MaxCapacity = 1000; // Default capacity
	Resources.Add(NewStorage);

	return Resources.Last();
}

