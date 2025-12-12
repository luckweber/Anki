// Copyright Epic Games, Inc. All Rights Reserved.

#include "Core/RTSResourceManager.h"
#include "Components/RTSResourceComponent.h"
#include "Net/UnrealNetwork.h"
#include "Algo/Sort.h"

ARTSResourceManager::ARTSResourceManager()
{
	PrimaryActorTick.bCanEverTick = false;
	bReplicates = true;
	OwningFactionID = 0;
}

void ARTSResourceManager::BeginPlay()
{
	Super::BeginPlay();
}

void ARTSResourceManager::GetLifetimeReplicatedProps(TArray<FLifetimeProperty>& OutLifetimeProps) const
{
	Super::GetLifetimeReplicatedProps(OutLifetimeProps);
}

void ARTSResourceManager::RegisterResourceComponent(URTSResourceComponent* Component)
{
	if (Component && !ResourceComponents.Contains(Component))
	{
		ResourceComponents.Add(Component);
	}
}

void ARTSResourceManager::UnregisterResourceComponent(URTSResourceComponent* Component)
{
	ResourceComponents.Remove(Component);
}

int32 ARTSResourceManager::GetGlobalResourceAmount(ERTSResourceType ResourceType) const
{
	int32 Total = 0;
	for (URTSResourceComponent* Component : ResourceComponents)
	{
		if (Component && !Component->IsResourceNode())
		{
			Total += Component->GetResourceAmount(ResourceType);
		}
	}
	return Total;
}

int32 ARTSResourceManager::GetGlobalResourceCapacity(ERTSResourceType ResourceType) const
{
	int32 Total = 0;
	for (URTSResourceComponent* Component : ResourceComponents)
	{
		if (Component && !Component->IsResourceNode())
		{
			Total += Component->GetResourceCapacity(ResourceType);
		}
	}
	return Total;
}

bool ARTSResourceManager::CanAffordGlobal(const TArray<FRTSResourceCost>& Costs) const
{
	for (const FRTSResourceCost& Cost : Costs)
	{
		if (GetGlobalResourceAmount(Cost.ResourceType) < Cost.Amount)
		{
			return false;
		}
	}
	return true;
}

bool ARTSResourceManager::PayCostsGlobal(const TArray<FRTSResourceCost>& Costs)
{
	if (!CanAffordGlobal(Costs))
	{
		return false;
	}

	for (const FRTSResourceCost& Cost : Costs)
	{
		int32 Remaining = Cost.Amount;

		TArray<URTSResourceComponent*> SortedComponents = ResourceComponents;
		Algo::Sort(SortedComponents, [&Cost](URTSResourceComponent* A, URTSResourceComponent* B) {
			if (!A || !B) return false;
			return A->GetResourceAmount(Cost.ResourceType) > B->GetResourceAmount(Cost.ResourceType);
		});

		for (URTSResourceComponent* Component : SortedComponents)
		{
			if (Component && !Component->IsResourceNode() && Remaining > 0)
			{
				int32 Available = Component->GetResourceAmount(Cost.ResourceType);
				int32 ToRemove = FMath::Min(Available, Remaining);
				Component->RemoveResource(Cost.ResourceType, ToRemove);
				Remaining -= ToRemove;
			}
		}
	}

	return true;
}

int32 ARTSResourceManager::TransferResource(URTSResourceComponent* From, URTSResourceComponent* To,
                                            ERTSResourceType ResourceType, int32 Amount)
{
	if (!From || !To || Amount <= 0)
	{
		return 0;
	}

	int32 Available = From->GetResourceAmount(ResourceType);
	int32 Space = To->GetAvailableSpace(ResourceType);
	int32 ToTransfer = FMath::Min3(Amount, Available, Space);

	if (ToTransfer > 0)
	{
		From->RemoveResource(ResourceType, ToTransfer);
		To->AddResource(ResourceType, ToTransfer);
	}

	return ToTransfer;
}

