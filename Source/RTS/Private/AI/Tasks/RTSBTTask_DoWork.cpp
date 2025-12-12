// Copyright Epic Games, Inc. All Rights Reserved.

#include "AI/Tasks/RTSBTTask_DoWork.h"
#include "AIController.h"
#include "BehaviorTree/BlackboardComponent.h"
#include "Components/RTSResourceComponent.h"

URTSBTTask_DoWork::URTSBTTask_DoWork()
{
	NodeName = TEXT("Do Work");
	bNotifyTick = true;
}

EBTNodeResult::Type URTSBTTask_DoWork::ExecuteTask(UBehaviorTreeComponent& OwnerComp, uint8* NodeMemory)
{
	FRTSDoWorkMemory* Memory = reinterpret_cast<FRTSDoWorkMemory*>(NodeMemory);
	Memory->WorkProgress = 0.0f;
	
	// Get current carried resources from blackboard
	UBlackboardComponent* Blackboard = OwnerComp.GetBlackboardComponent();
	if (Blackboard)
	{
		Memory->ResourcesCarried = Blackboard->GetValueAsInt(CarriedResourcesKey.SelectedKeyName);
	}

	// Check if already carrying max
	if (Memory->ResourcesCarried >= MaxCarry)
	{
		return EBTNodeResult::Succeeded; // Need to go store
	}

	return EBTNodeResult::InProgress;
}

void URTSBTTask_DoWork::TickTask(UBehaviorTreeComponent& OwnerComp, uint8* NodeMemory, float DeltaSeconds)
{
	FRTSDoWorkMemory* Memory = reinterpret_cast<FRTSDoWorkMemory*>(NodeMemory);
	UBlackboardComponent* Blackboard = OwnerComp.GetBlackboardComponent();
	
	if (!Blackboard)
	{
		FinishLatentTask(OwnerComp, EBTNodeResult::Failed);
		return;
	}

	// Get workplace
	AActor* Workplace = Cast<AActor>(Blackboard->GetValueAsObject(WorkplaceKey.SelectedKeyName));
	if (!Workplace)
	{
		FinishLatentTask(OwnerComp, EBTNodeResult::Failed);
		return;
	}

	// Check if resource depleted
	URTSResourceComponent* ResourceComp = Workplace->FindComponentByClass<URTSResourceComponent>();
	if (!ResourceComp || ResourceComp->IsDepleted())
	{
		FinishLatentTask(OwnerComp, EBTNodeResult::Failed);
		return;
	}

	// Progress work
	Memory->WorkProgress += DeltaSeconds;

	// Complete work cycle
	if (Memory->WorkProgress >= WorkTime)
	{
		Memory->WorkProgress = 0.0f;

		// Extract resources
		int32 Extracted = ResourceComp->ExtractResource(ResourcesPerCycle);
		Memory->ResourcesCarried += Extracted;

		// Update blackboard
		Blackboard->SetValueAsInt(CarriedResourcesKey.SelectedKeyName, Memory->ResourcesCarried);

		UE_LOG(LogTemp, Log, TEXT("Extracted %d resources, carrying %d"), Extracted, Memory->ResourcesCarried);

		// Check if full or depleted
		if (Memory->ResourcesCarried >= MaxCarry || ResourceComp->IsDepleted())
		{
			FinishLatentTask(OwnerComp, EBTNodeResult::Succeeded);
			return;
		}
	}
}

FString URTSBTTask_DoWork::GetStaticDescription() const
{
	return FString::Printf(TEXT("Work for %.1fs, extract %d resources (max %d)"), WorkTime, ResourcesPerCycle, MaxCarry);
}

uint16 URTSBTTask_DoWork::GetInstanceMemorySize() const
{
	return sizeof(FRTSDoWorkMemory);
}

