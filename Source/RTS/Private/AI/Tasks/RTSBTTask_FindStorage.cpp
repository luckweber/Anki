// Copyright Epic Games, Inc. All Rights Reserved.

#include "AI/Tasks/RTSBTTask_FindStorage.h"
#include "AIController.h"
#include "BehaviorTree/BlackboardComponent.h"
#include "Components/RTSResourceComponent.h"
#include "Components/RTSFactionComponent.h"
#include "Kismet/GameplayStatics.h"

URTSBTTask_FindStorage::URTSBTTask_FindStorage()
{
	NodeName = TEXT("Find Storage");
}

EBTNodeResult::Type URTSBTTask_FindStorage::ExecuteTask(UBehaviorTreeComponent& OwnerComp, uint8* NodeMemory)
{
	AAIController* AIController = OwnerComp.GetAIOwner();
	if (!AIController)
	{
		return EBTNodeResult::Failed;
	}

	APawn* Pawn = AIController->GetPawn();
	if (!Pawn)
	{
		return EBTNodeResult::Failed;
	}

	// Get our faction
	URTSFactionComponent* OurFaction = Pawn->FindComponentByClass<URTSFactionComponent>();
	int32 OurFactionID = OurFaction ? OurFaction->GetFactionID() : 0;

	// Find all potential storage
	TArray<AActor*> AllActors;
	UGameplayStatics::GetAllActorsOfClass(GetWorld(), AActor::StaticClass(), AllActors);

	AActor* BestStorage = nullptr;
	float BestDistance = SearchRadius;
	FVector MyLocation = Pawn->GetActorLocation();

	for (AActor* Actor : AllActors)
	{
		if (Actor == Pawn)
		{
			continue;
		}

		// Check if has storage and isn't a resource node
		URTSResourceComponent* ResourceComp = Actor->FindComponentByClass<URTSResourceComponent>();
		if (!ResourceComp || ResourceComp->IsResourceNode())
		{
			continue;
		}

		// Check if has space
		if (ResourceComp->GetAvailableSpace(ResourceType) <= 0)
		{
			continue;
		}

		// Check faction
		if (bOnlyOwnFaction)
		{
			URTSFactionComponent* ActorFaction = Actor->FindComponentByClass<URTSFactionComponent>();
			if (ActorFaction && ActorFaction->GetFactionID() != OurFactionID)
			{
				continue;
			}
		}

		// Check distance
		float Distance = FVector::Distance(MyLocation, Actor->GetActorLocation());
		if (Distance < BestDistance)
		{
			BestDistance = Distance;
			BestStorage = Actor;
		}
	}

	// Store result
	UBlackboardComponent* Blackboard = OwnerComp.GetBlackboardComponent();
	if (Blackboard && BestStorage)
	{
		Blackboard->SetValueAsObject(StorageKey.SelectedKeyName, BestStorage);
		return EBTNodeResult::Succeeded;
	}

	return EBTNodeResult::Failed;
}

FString URTSBTTask_FindStorage::GetStaticDescription() const
{
	return FString::Printf(TEXT("Find storage for %s within %.0f"), *UEnum::GetValueAsString(ResourceType), SearchRadius);
}

