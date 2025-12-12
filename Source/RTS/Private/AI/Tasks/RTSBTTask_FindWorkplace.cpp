// Copyright Epic Games, Inc. All Rights Reserved.

#include "AI/Tasks/RTSBTTask_FindWorkplace.h"
#include "AIController.h"
#include "BehaviorTree/BlackboardComponent.h"
#include "Components/RTSResourceComponent.h"
#include "Components/RTSFactionComponent.h"
#include "Buildings/RTSBuildingTypes.h"
#include "Kismet/GameplayStatics.h"

URTSBTTask_FindWorkplace::URTSBTTask_FindWorkplace()
{
	NodeName = TEXT("Find Workplace");
}

EBTNodeResult::Type URTSBTTask_FindWorkplace::ExecuteTask(UBehaviorTreeComponent& OwnerComp, uint8* NodeMemory)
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

	// Find all potential workplaces
	TArray<AActor*> AllActors;
	UGameplayStatics::GetAllActorsOfClass(GetWorld(), AActor::StaticClass(), AllActors);

	AActor* BestWorkplace = nullptr;
	float BestDistance = SearchRadius;
	FVector MyLocation = Pawn->GetActorLocation();

	for (AActor* Actor : AllActors)
	{
		if (Actor == Pawn)
		{
			continue;
		}

		// Check if resource node matching job type
		URTSResourceComponent* ResourceComp = Actor->FindComponentByClass<URTSResourceComponent>();
		if (!ResourceComp || !ResourceComp->IsResourceNode() || ResourceComp->IsDepleted())
		{
			continue;
		}

		// Check if matches job type
		ERTSResourceType NodeType = ResourceComp->NodeResourceType;
		bool bMatches = false;

		switch (JobType)
		{
			case ERTSJobType::Mining:
				bMatches = (NodeType == ERTSResourceType::Iron || NodeType == ERTSResourceType::Copper || NodeType == ERTSResourceType::Stone);
				break;
			case ERTSJobType::Farming:
				bMatches = (NodeType == ERTSResourceType::Food);
				break;
			case ERTSJobType::Woodcutting:
				bMatches = (NodeType == ERTSResourceType::Wood);
				break;
			default:
				break;
		}

		if (!bMatches)
		{
			continue;
		}

		// Check distance
		float Distance = FVector::Distance(MyLocation, Actor->GetActorLocation());
		if (Distance < BestDistance)
		{
			BestDistance = Distance;
			BestWorkplace = Actor;
		}
	}

	// Store result in blackboard
	UBlackboardComponent* Blackboard = OwnerComp.GetBlackboardComponent();
	if (Blackboard && BestWorkplace)
	{
		Blackboard->SetValueAsObject(WorkplaceKey.SelectedKeyName, BestWorkplace);
		return EBTNodeResult::Succeeded;
	}

	return EBTNodeResult::Failed;
}

FString URTSBTTask_FindWorkplace::GetStaticDescription() const
{
	return FString::Printf(TEXT("Find %s workplace within %.0f"), *UEnum::GetValueAsString(JobType), SearchRadius);
}

