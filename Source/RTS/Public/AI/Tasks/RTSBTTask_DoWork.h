// Copyright Epic Games, Inc. All Rights Reserved.

#pragma once

#include "CoreMinimal.h"
#include "BehaviorTree/BTTaskNode.h"
#include "Jobs/RTSJobTypes.h"
#include "RTSBTTask_DoWork.generated.h"

/**
 * URTSBTTask_DoWork
 * 
 * Behavior Tree Task that performs work at a workplace.
 * Character must be at the workplace location.
 */
UCLASS()
class RTS_API URTSBTTask_DoWork : public UBTTaskNode
{
	GENERATED_BODY()

public:
	URTSBTTask_DoWork();

	virtual EBTNodeResult::Type ExecuteTask(UBehaviorTreeComponent& OwnerComp, uint8* NodeMemory) override;
	virtual void TickTask(UBehaviorTreeComponent& OwnerComp, uint8* NodeMemory, float DeltaSeconds) override;
	virtual FString GetStaticDescription() const override;
	virtual uint16 GetInstanceMemorySize() const override;

protected:
	/** Blackboard key for workplace */
	UPROPERTY(EditAnywhere, Category = "Blackboard")
	FBlackboardKeySelector WorkplaceKey;

	/** Blackboard key for carried resources count */
	UPROPERTY(EditAnywhere, Category = "Blackboard")
	FBlackboardKeySelector CarriedResourcesKey;

	/** Work time per cycle (seconds) */
	UPROPERTY(EditAnywhere, Category = "Work", meta = (ClampMin = "0.1"))
	float WorkTime = 5.0f;

	/** Resources extracted per cycle */
	UPROPERTY(EditAnywhere, Category = "Work", meta = (ClampMin = "1"))
	int32 ResourcesPerCycle = 1;

	/** Max resources to carry */
	UPROPERTY(EditAnywhere, Category = "Work", meta = (ClampMin = "1"))
	int32 MaxCarry = 10;
};

struct FRTSDoWorkMemory
{
	float WorkProgress = 0.0f;
	int32 ResourcesCarried = 0;
};

