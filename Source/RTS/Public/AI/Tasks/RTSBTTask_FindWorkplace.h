// Copyright Epic Games, Inc. All Rights Reserved.

#pragma once

#include "CoreMinimal.h"
#include "BehaviorTree/BTTaskNode.h"
#include "Jobs/RTSJobTypes.h"
#include "RTSBTTask_FindWorkplace.generated.h"

/**
 * URTSBTTask_FindWorkplace
 * 
 * Behavior Tree Task that finds the nearest workplace for a job type.
 * Stores result in blackboard.
 */
UCLASS()
class RTS_API URTSBTTask_FindWorkplace : public UBTTaskNode
{
	GENERATED_BODY()

public:
	URTSBTTask_FindWorkplace();

	virtual EBTNodeResult::Type ExecuteTask(UBehaviorTreeComponent& OwnerComp, uint8* NodeMemory) override;
	virtual FString GetStaticDescription() const override;

protected:
	/** Job type to find workplace for */
	UPROPERTY(EditAnywhere, Category = "Job")
	ERTSJobType JobType = ERTSJobType::Mining;

	/** Blackboard key to store workplace actor */
	UPROPERTY(EditAnywhere, Category = "Blackboard")
	FBlackboardKeySelector WorkplaceKey;

	/** Search radius */
	UPROPERTY(EditAnywhere, Category = "Job", meta = (ClampMin = "100"))
	float SearchRadius = 2000.0f;
};

