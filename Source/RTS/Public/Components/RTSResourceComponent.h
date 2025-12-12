// Copyright Epic Games, Inc. All Rights Reserved.

#pragma once

#include "CoreMinimal.h"
#include "Components/ActorComponent.h"
#include "Buildings/RTSBuildingTypes.h"
#include "RTSResourceComponent.generated.h"

DECLARE_DYNAMIC_MULTICAST_DELEGATE_ThreeParams(FOnResourceChanged, ERTSResourceType, ResourceType, int32, OldAmount, int32, NewAmount);
DECLARE_DYNAMIC_MULTICAST_DELEGATE_TwoParams(FOnResourceDepleted, ERTSResourceType, ResourceType, int32, Amount);

/**
 * URTSResourceComponent
 * 
 * Component that manages resource storage for actors (buildings, characters, bases).
 * Can be used for:
 * - Resource nodes (mineable resources)
 * - Storage buildings
 * - Character inventory
 */
UCLASS(ClassGroup = (Custom), meta = (BlueprintSpawnableComponent))
class RTS_API URTSResourceComponent : public UActorComponent
{
	GENERATED_BODY()

public:
	URTSResourceComponent();

	virtual void BeginPlay() override;
	virtual void GetLifetimeReplicatedProps(TArray<FLifetimeProperty>& OutLifetimeProps) const override;

	// ============================================
	// RESOURCE MANAGEMENT
	// ============================================

	/** Add resource to storage */
	UFUNCTION(BlueprintCallable, Category = "RTS|Resources")
	int32 AddResource(ERTSResourceType ResourceType, int32 Amount);

	/** Remove resource from storage */
	UFUNCTION(BlueprintCallable, Category = "RTS|Resources")
	int32 RemoveResource(ERTSResourceType ResourceType, int32 Amount);

	/** Get current amount of resource */
	UFUNCTION(BlueprintPure, Category = "RTS|Resources")
	int32 GetResourceAmount(ERTSResourceType ResourceType) const;

	/** Get max capacity for resource */
	UFUNCTION(BlueprintPure, Category = "RTS|Resources")
	int32 GetResourceCapacity(ERTSResourceType ResourceType) const;

	/** Get available space for resource */
	UFUNCTION(BlueprintPure, Category = "RTS|Resources")
	int32 GetAvailableSpace(ERTSResourceType ResourceType) const;

	/** Check if has enough resource */
	UFUNCTION(BlueprintPure, Category = "RTS|Resources")
	bool HasResource(ERTSResourceType ResourceType, int32 Amount) const;

	/** Check if can afford costs */
	UFUNCTION(BlueprintPure, Category = "RTS|Resources")
	bool CanAfford(const TArray<FRTSResourceCost>& Costs) const;

	/** Pay costs (remove resources) */
	UFUNCTION(BlueprintCallable, Category = "RTS|Resources")
	bool PayCosts(const TArray<FRTSResourceCost>& Costs);

	/** Get all stored resources */
	UFUNCTION(BlueprintPure, Category = "RTS|Resources")
	TArray<FRTSResourceStorage> GetAllResources() const { return Resources; }

	/** Get total stored items count */
	UFUNCTION(BlueprintPure, Category = "RTS|Resources")
	int32 GetTotalStoredAmount() const;

	/** Get total capacity */
	UFUNCTION(BlueprintPure, Category = "RTS|Resources")
	int32 GetTotalCapacity() const;

	// ============================================
	// RESOURCE NODE (for mineable resources)
	// ============================================

	/** Is this a resource node? */
	UFUNCTION(BlueprintPure, Category = "RTS|Resources")
	bool IsResourceNode() const { return bIsResourceNode; }

	/** Mine/extract resource from node */
	UFUNCTION(BlueprintCallable, Category = "RTS|Resources")
	int32 ExtractResource(int32 Amount);

	/** Is resource depleted? */
	UFUNCTION(BlueprintPure, Category = "RTS|Resources")
	bool IsDepleted() const;

	// ============================================
	// EVENTS
	// ============================================

	UPROPERTY(BlueprintAssignable, Category = "RTS|Resources")
	FOnResourceChanged OnResourceChanged;

	UPROPERTY(BlueprintAssignable, Category = "RTS|Resources")
	FOnResourceDepleted OnResourceDepleted;

	// ============================================
	// CONFIGURATION
	// ============================================

	/** Is this a resource node (vs storage)? */
	UPROPERTY(EditAnywhere, BlueprintReadWrite, Category = "RTS|Resources")
	bool bIsResourceNode = false;

	/** Resource type if this is a node */
	UPROPERTY(EditAnywhere, BlueprintReadWrite, Category = "RTS|Resources", meta = (EditCondition = "bIsResourceNode"))
	ERTSResourceType NodeResourceType = ERTSResourceType::Iron;

	/** Initial amount if resource node */
	UPROPERTY(EditAnywhere, BlueprintReadWrite, Category = "RTS|Resources", meta = (EditCondition = "bIsResourceNode"))
	int32 NodeInitialAmount = 10000;

	/** Resources and their capacities */
	UPROPERTY(EditAnywhere, BlueprintReadWrite, Category = "RTS|Resources")
	TArray<FRTSResourceStorage> Resources;

protected:
	/** Find storage entry for resource type */
	FRTSResourceStorage* FindStorage(ERTSResourceType ResourceType);
	const FRTSResourceStorage* FindStorage(ERTSResourceType ResourceType) const;

	/** Create storage for type if doesn't exist */
	FRTSResourceStorage& GetOrCreateStorage(ERTSResourceType ResourceType);
};

