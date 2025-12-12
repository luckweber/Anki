// Copyright Epic Games, Inc. All Rights Reserved.

#pragma once

#include "CoreMinimal.h"
#include "GameFramework/Actor.h"
#include "RTSBuildingTypes.h"
#include "RTSBuildingManager.generated.h"

class ARTSBuildingBase;
class ARTSResourceManager;

DECLARE_DYNAMIC_MULTICAST_DELEGATE_TwoParams(FOnBuildingPlaced, ARTSBuildingBase*, Building, int32, FactionID);
DECLARE_DYNAMIC_MULTICAST_DELEGATE_TwoParams(FOnBuildingCompleted, ARTSBuildingBase*, Building, int32, FactionID);
DECLARE_DYNAMIC_MULTICAST_DELEGATE_TwoParams(FOnBuildingDestroyed, ARTSBuildingBase*, Building, int32, FactionID);

/**
 * ARTSBuildingManager
 * 
 * Manages building placement, construction, and tracking for a faction.
 */
UCLASS()
class RTS_API ARTSBuildingManager : public AActor
{
	GENERATED_BODY()

public:
	ARTSBuildingManager();

	virtual void BeginPlay() override;
	virtual void GetLifetimeReplicatedProps(TArray<FLifetimeProperty>& OutLifetimeProps) const override;

	// ============================================
	// PLACEMENT
	// ============================================

	/** Start placing a building (creates preview) */
	UFUNCTION(BlueprintCallable, Category = "RTS|Building")
	ARTSBuildingBase* StartBuildingPlacement(TSubclassOf<ARTSBuildingBase> BuildingClass);

	/** Confirm building placement */
	UFUNCTION(BlueprintCallable, Category = "RTS|Building")
	bool ConfirmBuildingPlacement(ARTSBuildingBase* Building);

	/** Cancel building placement */
	UFUNCTION(BlueprintCallable, Category = "RTS|Building")
	void CancelBuildingPlacement(ARTSBuildingBase* Building);

	/** Can place building at location? */
	UFUNCTION(BlueprintPure, Category = "RTS|Building")
	bool CanPlaceBuilding(ARTSBuildingBase* Building) const;

	// ============================================
	// CONSTRUCTION
	// ============================================

	/** Get buildings under construction */
	UFUNCTION(BlueprintPure, Category = "RTS|Building")
	TArray<ARTSBuildingBase*> GetBuildingsUnderConstruction() const;

	/** Get completed buildings */
	UFUNCTION(BlueprintPure, Category = "RTS|Building")
	TArray<ARTSBuildingBase*> GetOperationalBuildings() const;

	/** Get all buildings */
	UFUNCTION(BlueprintPure, Category = "RTS|Building")
	TArray<ARTSBuildingBase*> GetAllBuildings() const { return Buildings; }

	// ============================================
	// QUERIES
	// ============================================

	/** Find buildings by type */
	UFUNCTION(BlueprintPure, Category = "RTS|Building")
	TArray<ARTSBuildingBase*> GetBuildingsByType(TSubclassOf<ARTSBuildingBase> BuildingClass) const;

	/** Get nearest building to location */
	UFUNCTION(BlueprintPure, Category = "RTS|Building")
	ARTSBuildingBase* GetNearestBuilding(FVector Location, TSubclassOf<ARTSBuildingBase> BuildingClass = nullptr) const;

	// ============================================
	// REGISTRATION
	// ============================================

	/** Register a building with this manager */
	UFUNCTION(BlueprintCallable, Category = "RTS|Building")
	void RegisterBuilding(ARTSBuildingBase* Building);

	/** Unregister a building */
	UFUNCTION(BlueprintCallable, Category = "RTS|Building")
	void UnregisterBuilding(ARTSBuildingBase* Building);

	// ============================================
	// EVENTS
	// ============================================

	UPROPERTY(BlueprintAssignable, Category = "RTS|Building")
	FOnBuildingPlaced OnBuildingPlaced;

	UPROPERTY(BlueprintAssignable, Category = "RTS|Building")
	FOnBuildingCompleted OnBuildingCompleted;

	UPROPERTY(BlueprintAssignable, Category = "RTS|Building")
	FOnBuildingDestroyed OnBuildingDestroyed;

	// ============================================
	// CONFIGURATION
	// ============================================

	/** Faction this manager belongs to */
	UPROPERTY(EditAnywhere, BlueprintReadWrite, Category = "RTS|Building")
	int32 OwningFactionID;

	/** Resource manager for this faction */
	UPROPERTY(EditAnywhere, BlueprintReadWrite, Category = "RTS|Building")
	ARTSResourceManager* ResourceManager;

protected:
	/** Handle building state changes */
	UFUNCTION()
	void OnBuildingStateChanged(ERTSBuildingState OldState, ERTSBuildingState NewState);

private:
	/** All buildings managed */
	UPROPERTY()
	TArray<ARTSBuildingBase*> Buildings;

	/** Currently placing building */
	UPROPERTY()
	ARTSBuildingBase* PlacingBuilding;
};

