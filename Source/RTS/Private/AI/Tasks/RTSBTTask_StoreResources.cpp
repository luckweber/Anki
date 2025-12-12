// Copyright Epic Games, Inc. All Rights Reserved.

#include "AI/Tasks/RTSBTTask_StoreResources.h"
#include "AIController.h"
#include "BehaviorTree/BlackboardComponent.h"
#include "Components/RTSResourceComponent.h"

URTSBTTask_StoreResources::URTSBTTask_StoreResources()
{
	NodeName = TEXT("Store Resources");
}

EBTNodeResult::Type URTSBTTask_StoreResources::ExecuteTask(UBehaviorTreeComponent& OwnerComp, uint8* NodeMemory)
{
	UBlackboardComponent* Blackboard = OwnerComp.GetBlackboardComponent();
	if (!Blackboard)
	{
		return EBTNodeResult::Failed;
	}

	// Get storage
	AActor* Storage = Cast<AActor>(Blackboard->GetValueAsObject(StorageKey.SelectedKeyName));
	if (!Storage)
	{
		return EBTNodeResult::Failed;
	}

	URTSResourceComponent* StorageComp = Storage->FindComponentByClass<URTSResourceComponent>();
	if (!StorageComp)
	{
		return EBTNodeResult::Failed;
	}

	// Get carried resources
	int32 CarriedAmount = Blackboard->GetValueAsInt(CarriedResourcesKey.SelectedKeyName);
	if (CarriedAmount <= 0)
	{
		return EBTNodeResult::Succeeded; // Nothing to store
	}

	// Get resource type
	ERTSResourceType ResourceType = DefaultResourceType;
	// Could also get from blackboard if stored

	// Store resources
	int32 Stored = StorageComp->AddResource(ResourceType, CarriedAmount);
	int32 Remaining = CarriedAmount - Stored;

	// Update blackboard
	Blackboard->SetValueAsInt(CarriedResourcesKey.SelectedKeyName, Remaining);

	UE_LOG(LogTemp, Log, TEXT("Stored %d resources (%d remaining)"), Stored, Remaining);

	if (Remaining > 0)
	{
		// Storage full, couldn't store everything
		return EBTNodeResult::Failed;
	}

	return EBTNodeResult::Succeeded;
}

FString URTSBTTask_StoreResources::GetStaticDescription() const
{
	return TEXT("Store carried resources in storage");
}

