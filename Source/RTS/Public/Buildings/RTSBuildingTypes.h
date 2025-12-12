// Copyright Epic Games, Inc. All Rights Reserved.

#pragma once

#include "CoreMinimal.h"
#include "RTSBuildingTypes.generated.h"

/**
 * ERTSBuildingState
 * 
 * Current state of a building.
 */
UENUM(BlueprintType)
enum class ERTSBuildingState : uint8
{
	Blueprint       UMETA(DisplayName = "Blueprint - Placement preview"),
	UnderConstruction UMETA(DisplayName = "Under Construction"),
	Operational     UMETA(DisplayName = "Operational"),
	Damaged         UMETA(DisplayName = "Damaged"),
	Destroyed       UMETA(DisplayName = "Destroyed")
};

/**
 * ERTSResourceType
 * 
 * Types of resources for building and economy.
 */
UENUM(BlueprintType)
enum class ERTSResourceType : uint8
{
	None            UMETA(DisplayName = "None"),
	Iron            UMETA(DisplayName = "Iron"),
	Copper          UMETA(DisplayName = "Copper"),
	Stone           UMETA(DisplayName = "Stone"),
	Wood            UMETA(DisplayName = "Wood"),
	Food            UMETA(DisplayName = "Food"),
	Water           UMETA(DisplayName = "Water"),
	Fuel            UMETA(DisplayName = "Fuel"),
	BuildingMaterials UMETA(DisplayName = "Building Materials"),
	Cats            UMETA(DisplayName = "Cats (Currency)")
};

/**
 * FRTSResourceCost
 * 
 * Resource requirement for building or crafting.
 */
USTRUCT(BlueprintType)
struct RTS_API FRTSResourceCost
{
	GENERATED_BODY()

	FRTSResourceCost()
		: ResourceType(ERTSResourceType::None)
		, Amount(0)
	{
	}

	FRTSResourceCost(ERTSResourceType Type, int32 InAmount)
		: ResourceType(Type)
		, Amount(InAmount)
	{
	}

	UPROPERTY(EditAnywhere, BlueprintReadWrite, Category = "Resource")
	ERTSResourceType ResourceType;

	UPROPERTY(EditAnywhere, BlueprintReadWrite, Category = "Resource")
	int32 Amount;
};

/**
 * FRTSBuildingData
 * 
 * Data defining a building type.
 */
USTRUCT(BlueprintType)
struct RTS_API FRTSBuildingData
{
	GENERATED_BODY()

	FRTSBuildingData()
		: BuildingID(NAME_None)
		, DisplayName(TEXT("Unknown Building"))
		, MaxHealth(1000.0f)
		, BuildTime(60.0f)
		, BuildingSize(FVector(200, 200, 300))
		, bRequiresFlatGround(true)
		, bCanBeBuiltInTown(false)
	{
	}

	/** Unique building identifier */
	UPROPERTY(EditAnywhere, BlueprintReadWrite, Category = "Building")
	FName BuildingID;

	/** Display name */
	UPROPERTY(EditAnywhere, BlueprintReadWrite, Category = "Building")
	FString DisplayName;

	/** Description */
	UPROPERTY(EditAnywhere, BlueprintReadWrite, Category = "Building")
	FText Description;

	/** Building icon for UI */
	UPROPERTY(EditAnywhere, BlueprintReadWrite, Category = "Building")
	UTexture2D* Icon;

	/** Maximum health */
	UPROPERTY(EditAnywhere, BlueprintReadWrite, Category = "Building")
	float MaxHealth;

	/** Time to construct (seconds) */
	UPROPERTY(EditAnywhere, BlueprintReadWrite, Category = "Building")
	float BuildTime;

	/** Building footprint size */
	UPROPERTY(EditAnywhere, BlueprintReadWrite, Category = "Building")
	FVector BuildingSize;

	/** Resource costs to build */
	UPROPERTY(EditAnywhere, BlueprintReadWrite, Category = "Building")
	TArray<FRTSResourceCost> BuildCosts;

	/** Does this need flat ground? */
	UPROPERTY(EditAnywhere, BlueprintReadWrite, Category = "Building")
	bool bRequiresFlatGround;

	/** Can be built inside existing towns? */
	UPROPERTY(EditAnywhere, BlueprintReadWrite, Category = "Building")
	bool bCanBeBuiltInTown;

	/** Blueprint of the building actor to spawn */
	UPROPERTY(EditAnywhere, BlueprintReadWrite, Category = "Building")
	TSubclassOf<AActor> BuildingClass;
};

/**
 * FRTSResourceStorage
 * 
 * Storage for a single resource type.
 */
USTRUCT(BlueprintType)
struct RTS_API FRTSResourceStorage
{
	GENERATED_BODY()

	FRTSResourceStorage()
		: ResourceType(ERTSResourceType::None)
		, CurrentAmount(0)
		, MaxCapacity(1000)
	{
	}

	UPROPERTY(EditAnywhere, BlueprintReadWrite, Category = "Resource")
	ERTSResourceType ResourceType;

	UPROPERTY(EditAnywhere, BlueprintReadWrite, Category = "Resource")
	int32 CurrentAmount;

	UPROPERTY(EditAnywhere, BlueprintReadWrite, Category = "Resource")
	int32 MaxCapacity;

	int32 GetAvailableSpace() const { return MaxCapacity - CurrentAmount; }
	float GetFillPercent() const { return MaxCapacity > 0 ? (float)CurrentAmount / MaxCapacity : 0.0f; }
};

