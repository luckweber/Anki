// Copyright Epic Games, Inc. All Rights Reserved.

#pragma once

#include "CoreMinimal.h"
#include "BehaviorTree/BTTaskNode.h"
#include "Buildings/RTSBuildingTypes.h"
#include "RTSBTTask_FindStorage.generated.h"

/**
 * URTSBTTask_FindStorage
 * 
 * Behavior Tree Task that finds storage for a resource type.
 */
UCLASS()
class RTS_API URTSBTTask_FindStorage : public UBTTaskNode
{
	GENERATED_BODY()

public:
	URTSBTTask_FindStorage();

	virtual EBTNodeResult::Type ExecuteTask(UBehaviorTreeComponent& OwnerComp, uint8* NodeMemory) override;
	virtual FString GetStaticDescription() const override;

protected:
	/** Blackboard key to store storage actor */
	UPROPERTY(EditAnywhere, Category = "Blackboard")
	FBlackboardKeySelector StorageKey;

	/** Resource type to store */
	UPROPERTY(EditAnywhere, Category = "Storage")
	ERTSResourceType ResourceType = ERTSResourceType::Iron;

	/** Search radius */
	UPROPERTY(EditAnywhere, Category = "Storage", meta = (ClampMin = "100"))
	float SearchRadius = 2000.0f;

	/** Only search for own faction storage */
	UPROPERTY(EditAnywhere, Category = "Storage")
	bool bOnlyOwnFaction = true;
};

