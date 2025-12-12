// Copyright Epic Games, Inc. All Rights Reserved.

#pragma once

#include "CoreMinimal.h"
#include "Engine/DataAsset.h"
#include "Buildings/RTSBuildingTypes.h"
#include "GameplayTagContainer.h"
#include "RTSBuildingDataAsset.generated.h"

class ARTSBuildingBase;
class UStaticMesh;
class UMaterialInterface;

/**
 * ERTSBuildingCategory
 * 
 * Category for organizing buildings in UI.
 */
UENUM(BlueprintType)
enum class ERTSBuildingCategory : uint8
{
	Production      UMETA(DisplayName = "Production"),
	Storage         UMETA(DisplayName = "Storage"),
	Defense         UMETA(DisplayName = "Defense"),
	Utility         UMETA(DisplayName = "Utility"),
	Housing         UMETA(DisplayName = "Housing"),
	Research        UMETA(DisplayName = "Research")
};

/**
 * FRTSBuildingUpgrade
 * 
 * Defines an upgrade path for a building.
 */
USTRUCT(BlueprintType)
struct RTS_API FRTSBuildingUpgrade
{
	GENERATED_BODY()

	/** Building this upgrades to */
	UPROPERTY(EditAnywhere, BlueprintReadWrite, Category = "Upgrade")
	TSoftObjectPtr<URTSBuildingDataAsset> UpgradeTo;

	/** Additional costs for the upgrade */
	UPROPERTY(EditAnywhere, BlueprintReadWrite, Category = "Upgrade")
	TArray<FRTSResourceCost> UpgradeCosts;

	/** Time to upgrade (seconds) */
	UPROPERTY(EditAnywhere, BlueprintReadWrite, Category = "Upgrade", meta = (ClampMin = "0"))
	float UpgradeTime = 60.0f;
};

/**
 * URTSBuildingDataAsset
 * 
 * Data Asset that defines a building type.
 * Create these in the Editor for easy balancing.
 */
UCLASS(BlueprintType)
class RTS_API URTSBuildingDataAsset : public UPrimaryDataAsset
{
	GENERATED_BODY()

public:
	URTSBuildingDataAsset();

	// ============================================
	// IDENTITY
	// ============================================

	/** Unique building identifier */
	UPROPERTY(EditDefaultsOnly, BlueprintReadOnly, Category = "Building|Identity")
	FName BuildingID;

	/** Display name */
	UPROPERTY(EditDefaultsOnly, BlueprintReadOnly, Category = "Building|Identity")
	FText DisplayName;

	/** Description shown in UI */
	UPROPERTY(EditDefaultsOnly, BlueprintReadOnly, Category = "Building|Identity", meta = (MultiLine = true))
	FText Description;

	/** Building category for UI organization */
	UPROPERTY(EditDefaultsOnly, BlueprintReadOnly, Category = "Building|Identity")
	ERTSBuildingCategory Category = ERTSBuildingCategory::Utility;

	/** Gameplay tags for this building */
	UPROPERTY(EditDefaultsOnly, BlueprintReadOnly, Category = "Building|Identity")
	FGameplayTagContainer BuildingTags;

	// ============================================
	// VISUAL
	// ============================================

	/** Icon for UI */
	UPROPERTY(EditDefaultsOnly, BlueprintReadOnly, Category = "Building|Visual")
	TSoftObjectPtr<UTexture2D> Icon;

	/** Building mesh */
	UPROPERTY(EditDefaultsOnly, BlueprintReadOnly, Category = "Building|Visual")
	TSoftObjectPtr<UStaticMesh> BuildingMesh;

	/** Material when in blueprint/placement mode */
	UPROPERTY(EditDefaultsOnly, BlueprintReadOnly, Category = "Building|Visual")
	TSoftObjectPtr<UMaterialInterface> BlueprintMaterial;

	/** Material when under construction */
	UPROPERTY(EditDefaultsOnly, BlueprintReadOnly, Category = "Building|Visual")
	TSoftObjectPtr<UMaterialInterface> ConstructionMaterial;

	/** Material when operational */
	UPROPERTY(EditDefaultsOnly, BlueprintReadOnly, Category = "Building|Visual")
	TSoftObjectPtr<UMaterialInterface> OperationalMaterial;

	/** Material when damaged (<30% health) */
	UPROPERTY(EditDefaultsOnly, BlueprintReadOnly, Category = "Building|Visual")
	TSoftObjectPtr<UMaterialInterface> DamagedMaterial;

	// ============================================
	// STATS
	// ============================================

	/** Maximum health */
	UPROPERTY(EditDefaultsOnly, BlueprintReadOnly, Category = "Building|Stats", meta = (ClampMin = "1"))
	float MaxHealth = 1000.0f;

	/** Armor/damage reduction (0-1) */
	UPROPERTY(EditDefaultsOnly, BlueprintReadOnly, Category = "Building|Stats", meta = (ClampMin = "0", ClampMax = "1"))
	float Armor = 0.0f;

	/** Fire resistance (0-1) */
	UPROPERTY(EditDefaultsOnly, BlueprintReadOnly, Category = "Building|Stats", meta = (ClampMin = "0", ClampMax = "1"))
	float FireResistance = 0.0f;

	// ============================================
	// CONSTRUCTION
	// ============================================

	/** Time to construct (seconds) */
	UPROPERTY(EditDefaultsOnly, BlueprintReadOnly, Category = "Building|Construction", meta = (ClampMin = "1"))
	float BuildTime = 60.0f;

	/** Resources required to build */
	UPROPERTY(EditDefaultsOnly, BlueprintReadOnly, Category = "Building|Construction")
	TArray<FRTSResourceCost> BuildCosts;

	/** Number of workers that can build simultaneously */
	UPROPERTY(EditDefaultsOnly, BlueprintReadOnly, Category = "Building|Construction", meta = (ClampMin = "1"))
	int32 MaxBuilders = 4;

	/** Progress per worker per second (1.0 = 1 worker completes in BuildTime) */
	UPROPERTY(EditDefaultsOnly, BlueprintReadOnly, Category = "Building|Construction", meta = (ClampMin = "0.01"))
	float BuildProgressPerWorker = 1.0f;

	// ============================================
	// PLACEMENT
	// ============================================

	/** Building footprint size */
	UPROPERTY(EditDefaultsOnly, BlueprintReadOnly, Category = "Building|Placement")
	FVector BuildingSize = FVector(200, 200, 300);

	/** Does this need flat ground? */
	UPROPERTY(EditDefaultsOnly, BlueprintReadOnly, Category = "Building|Placement")
	bool bRequiresFlatGround = true;

	/** Can be built inside existing towns? */
	UPROPERTY(EditDefaultsOnly, BlueprintReadOnly, Category = "Building|Placement")
	bool bCanBeBuiltInTown = false;

	/** Minimum distance from other buildings */
	UPROPERTY(EditDefaultsOnly, BlueprintReadOnly, Category = "Building|Placement", meta = (ClampMin = "0"))
	float MinDistanceFromBuildings = 0.0f;

	// ============================================
	// REQUIREMENTS
	// ============================================

	/** Required research/tech to unlock */
	UPROPERTY(EditDefaultsOnly, BlueprintReadOnly, Category = "Building|Requirements")
	TArray<FName> RequiredResearch;

	/** Required buildings to construct this */
	UPROPERTY(EditDefaultsOnly, BlueprintReadOnly, Category = "Building|Requirements")
	TArray<FName> RequiredBuildings;

	// ============================================
	// UPGRADES
	// ============================================

	/** Available upgrade paths */
	UPROPERTY(EditDefaultsOnly, BlueprintReadOnly, Category = "Building|Upgrades")
	TArray<FRTSBuildingUpgrade> Upgrades;

	// ============================================
	// SPAWNING
	// ============================================

	/** Actor class to spawn */
	UPROPERTY(EditDefaultsOnly, BlueprintReadOnly, Category = "Building|Spawning")
	TSubclassOf<ARTSBuildingBase> BuildingClass;

	// ============================================
	// HELPERS
	// ============================================

	/** Convert to FRTSBuildingData struct */
	UFUNCTION(BlueprintPure, Category = "Building")
	FRTSBuildingData ToBuildingData() const;

	// UPrimaryDataAsset interface
	virtual FPrimaryAssetId GetPrimaryAssetId() const override;
};

