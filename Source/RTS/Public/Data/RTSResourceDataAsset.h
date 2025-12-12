// Copyright Epic Games, Inc. All Rights Reserved.

#pragma once

#include "CoreMinimal.h"
#include "Engine/DataAsset.h"
#include "Buildings/RTSBuildingTypes.h"
#include "GameplayTagContainer.h"
#include "RTSResourceDataAsset.generated.h"

/**
 * ERTSResourceCategory
 * 
 * Category for organizing resources.
 */
UENUM(BlueprintType)
enum class ERTSResourceCategory : uint8
{
	RawMaterial     UMETA(DisplayName = "Raw Material"),
	ProcessedMaterial UMETA(DisplayName = "Processed Material"),
	Food            UMETA(DisplayName = "Food"),
	Currency        UMETA(DisplayName = "Currency"),
	Equipment       UMETA(DisplayName = "Equipment"),
	Special         UMETA(DisplayName = "Special")
};

/**
 * URTSResourceDataAsset
 * 
 * Data Asset that defines a resource type.
 */
UCLASS(BlueprintType)
class RTS_API URTSResourceDataAsset : public UPrimaryDataAsset
{
	GENERATED_BODY()

public:
	URTSResourceDataAsset();

	// ============================================
	// IDENTITY
	// ============================================

	/** Resource type enum */
	UPROPERTY(EditDefaultsOnly, BlueprintReadOnly, Category = "Resource|Identity")
	ERTSResourceType ResourceType = ERTSResourceType::None;

	/** Internal name */
	UPROPERTY(EditDefaultsOnly, BlueprintReadOnly, Category = "Resource|Identity")
	FName ResourceID;

	/** Display name */
	UPROPERTY(EditDefaultsOnly, BlueprintReadOnly, Category = "Resource|Identity")
	FText DisplayName;

	/** Description */
	UPROPERTY(EditDefaultsOnly, BlueprintReadOnly, Category = "Resource|Identity", meta = (MultiLine = true))
	FText Description;

	/** Category for UI organization */
	UPROPERTY(EditDefaultsOnly, BlueprintReadOnly, Category = "Resource|Identity")
	ERTSResourceCategory Category = ERTSResourceCategory::RawMaterial;

	/** Gameplay tags for this resource */
	UPROPERTY(EditDefaultsOnly, BlueprintReadOnly, Category = "Resource|Identity")
	FGameplayTagContainer ResourceTags;

	// ============================================
	// VISUAL
	// ============================================

	/** Icon for UI */
	UPROPERTY(EditDefaultsOnly, BlueprintReadOnly, Category = "Resource|Visual")
	TSoftObjectPtr<UTexture2D> Icon;

	/** Color for UI displays */
	UPROPERTY(EditDefaultsOnly, BlueprintReadOnly, Category = "Resource|Visual")
	FLinearColor DisplayColor = FLinearColor::White;

	/** World mesh (for dropped items) */
	UPROPERTY(EditDefaultsOnly, BlueprintReadOnly, Category = "Resource|Visual")
	TSoftObjectPtr<UStaticMesh> WorldMesh;

	// ============================================
	// ECONOMY
	// ============================================

	/** Base value per unit (in Cats) */
	UPROPERTY(EditDefaultsOnly, BlueprintReadOnly, Category = "Resource|Economy", meta = (ClampMin = "0"))
	int32 BaseValue = 1;

	/** Weight per unit (for encumbrance) */
	UPROPERTY(EditDefaultsOnly, BlueprintReadOnly, Category = "Resource|Economy", meta = (ClampMin = "0"))
	float WeightPerUnit = 1.0f;

	/** Stack size limit (0 = unlimited) */
	UPROPERTY(EditDefaultsOnly, BlueprintReadOnly, Category = "Resource|Economy", meta = (ClampMin = "0"))
	int32 MaxStackSize = 100;

	/** Can be sold to traders? */
	UPROPERTY(EditDefaultsOnly, BlueprintReadOnly, Category = "Resource|Economy")
	bool bCanBeSold = true;

	/** Can be bought from traders? */
	UPROPERTY(EditDefaultsOnly, BlueprintReadOnly, Category = "Resource|Economy")
	bool bCanBeBought = true;

	// ============================================
	// GATHERING
	// ============================================

	/** Time to gather one unit (seconds) */
	UPROPERTY(EditDefaultsOnly, BlueprintReadOnly, Category = "Resource|Gathering", meta = (ClampMin = "0.1"))
	float GatherTime = 2.0f;

	/** Tool required to gather (empty = no tool needed) */
	UPROPERTY(EditDefaultsOnly, BlueprintReadOnly, Category = "Resource|Gathering")
	FName RequiredTool;

	/** Skill used when gathering (for XP) */
	UPROPERTY(EditDefaultsOnly, BlueprintReadOnly, Category = "Resource|Gathering")
	FName GatheringSkill;

	// ============================================
	// PROCESSING
	// ============================================

	/** Can this be processed into another resource? */
	UPROPERTY(EditDefaultsOnly, BlueprintReadOnly, Category = "Resource|Processing")
	bool bCanBeProcessed = false;

	/** Resource type this processes into */
	UPROPERTY(EditDefaultsOnly, BlueprintReadOnly, Category = "Resource|Processing", meta = (EditCondition = "bCanBeProcessed"))
	ERTSResourceType ProcessedInto = ERTSResourceType::None;

	/** Units required for 1 processed output */
	UPROPERTY(EditDefaultsOnly, BlueprintReadOnly, Category = "Resource|Processing", meta = (EditCondition = "bCanBeProcessed", ClampMin = "1"))
	int32 UnitsPerProcessed = 2;

	/** Time to process (seconds) */
	UPROPERTY(EditDefaultsOnly, BlueprintReadOnly, Category = "Resource|Processing", meta = (EditCondition = "bCanBeProcessed", ClampMin = "0.1"))
	float ProcessingTime = 5.0f;

	// UPrimaryDataAsset interface
	virtual FPrimaryAssetId GetPrimaryAssetId() const override;
};

