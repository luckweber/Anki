// Copyright Epic Games, Inc. All Rights Reserved.

#pragma once

#include "CoreMinimal.h"
#include "GameFramework/Actor.h"
#include "Buildings/RTSBuildingTypes.h"
#include "RTSResourceManager.generated.h"

class URTSResourceComponent;

/**
 * ARTSResourceManager
 * 
 * Manager that tracks all resource components owned by a faction.
 * Provides global resource totals and transfer operations.
 */
UCLASS()
class RTS_API ARTSResourceManager : public AActor
{
	GENERATED_BODY()

public:
	ARTSResourceManager();

	virtual void BeginPlay() override;
	virtual void GetLifetimeReplicatedProps(TArray<FLifetimeProperty>& OutLifetimeProps) const override;

	// ============================================
	// REGISTRATION
	// ============================================

	/** Register a resource component to be tracked */
	UFUNCTION(BlueprintCallable, Category = "RTS|Resources")
	void RegisterResourceComponent(URTSResourceComponent* Component);

	/** Unregister a resource component */
	UFUNCTION(BlueprintCallable, Category = "RTS|Resources")
	void UnregisterResourceComponent(URTSResourceComponent* Component);

	// ============================================
	// GLOBAL RESOURCES
	// ============================================

	/** Get total amount of resource across all storage */
	UFUNCTION(BlueprintPure, Category = "RTS|Resources")
	int32 GetGlobalResourceAmount(ERTSResourceType ResourceType) const;

	/** Get total capacity for resource across all storage */
	UFUNCTION(BlueprintPure, Category = "RTS|Resources")
	int32 GetGlobalResourceCapacity(ERTSResourceType ResourceType) const;

	/** Check if can afford costs globally */
	UFUNCTION(BlueprintPure, Category = "RTS|Resources")
	bool CanAffordGlobal(const TArray<FRTSResourceCost>& Costs) const;

	/** Pay costs from global storage */
	UFUNCTION(BlueprintCallable, Category = "RTS|Resources")
	bool PayCostsGlobal(const TArray<FRTSResourceCost>& Costs);

	// ============================================
	// TRANSFER
	// ============================================

	/** Transfer resources between two components */
	UFUNCTION(BlueprintCallable, Category = "RTS|Resources")
	int32 TransferResource(URTSResourceComponent* From, URTSResourceComponent* To, 
	                       ERTSResourceType ResourceType, int32 Amount);

	// ============================================
	// CONFIGURATION
	// ============================================

	/** Faction this manager belongs to */
	UPROPERTY(EditAnywhere, BlueprintReadWrite, Category = "RTS|Resources")
	int32 OwningFactionID;

protected:
	/** All registered resource components */
	UPROPERTY()
	TArray<URTSResourceComponent*> ResourceComponents;
};

