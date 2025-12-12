// Copyright Epic Games, Inc. All Rights Reserved.

#pragma once

#include "CoreMinimal.h"
#include "BehaviorTree/BTTaskNode.h"
#include "Buildings/RTSBuildingTypes.h"
#include "RTSBTTask_StoreResources.generated.h"

/**
 * URTSBTTask_StoreResources
 * 
 * Behavior Tree Task that stores carried resources in storage.
 */
UCLASS()
class RTS_API URTSBTTask_StoreResources : public UBTTaskNode
{
	GENERATED_BODY()

public:
	URTSBTTask_StoreResources();

	virtual EBTNodeResult::Type ExecuteTask(UBehaviorTreeComponent& OwnerComp, uint8* NodeMemory) override;
	virtual FString GetStaticDescription() const override;

protected:
	/** Blackboard key for storage target */
	UPROPERTY(EditAnywhere, Category = "Blackboard")
	FBlackboardKeySelector StorageKey;

	/** Blackboard key for carried resources count */
	UPROPERTY(EditAnywhere, Category = "Blackboard")
	FBlackboardKeySelector CarriedResourcesKey;

	/** Blackboard key for resource type */
	UPROPERTY(EditAnywhere, Category = "Blackboard")
	FBlackboardKeySelector ResourceTypeKey;

	/** Default resource type if not in blackboard */
	UPROPERTY(EditAnywhere, Category = "Storage")
	ERTSResourceType DefaultResourceType = ERTSResourceType::Iron;
};

