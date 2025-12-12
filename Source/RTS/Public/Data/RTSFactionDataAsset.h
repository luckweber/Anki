// Copyright Epic Games, Inc. All Rights Reserved.

#pragma once

#include "CoreMinimal.h"
#include "Engine/DataAsset.h"
#include "Factions/RTSFactionTypes.h"
#include "RTSFactionDataAsset.generated.h"

/**
 * FRTSFactionRelationshipEntry
 * 
 * Defines default relationship between this faction and another.
 */
USTRUCT(BlueprintType)
struct RTS_API FRTSFactionRelationshipEntry
{
	GENERATED_BODY()

	/** Target faction ID */
	UPROPERTY(EditAnywhere, BlueprintReadWrite, Category = "Relationship")
	int32 TargetFactionID = 0;

	/** Default relation with this faction */
	UPROPERTY(EditAnywhere, BlueprintReadWrite, Category = "Relationship")
	ERTSFactionRelation DefaultRelation = ERTSFactionRelation::Neutral;

	/** Starting reputation (-100 to 100) */
	UPROPERTY(EditAnywhere, BlueprintReadWrite, Category = "Relationship", meta = (ClampMin = "-100", ClampMax = "100"))
	int32 StartingReputation = 0;
};

/**
 * URTSFactionDataAsset
 * 
 * Data Asset that defines a faction's properties.
 * Create these in the Editor: Right-click > Miscellaneous > Data Asset > RTSFactionDataAsset
 */
UCLASS(BlueprintType)
class RTS_API URTSFactionDataAsset : public UPrimaryDataAsset
{
	GENERATED_BODY()

public:
	URTSFactionDataAsset();

	// ============================================
	// BASIC INFO
	// ============================================

	/** Unique faction identifier - must be unique across all factions */
	UPROPERTY(EditDefaultsOnly, BlueprintReadOnly, Category = "Faction|Identity")
	int32 FactionID = 0;

	/** Internal name for this faction */
	UPROPERTY(EditDefaultsOnly, BlueprintReadOnly, Category = "Faction|Identity")
	FName FactionName;

	/** Display name shown in UI */
	UPROPERTY(EditDefaultsOnly, BlueprintReadOnly, Category = "Faction|Identity")
	FText DisplayName;

	/** Faction description/lore */
	UPROPERTY(EditDefaultsOnly, BlueprintReadOnly, Category = "Faction|Identity", meta = (MultiLine = true))
	FText Description;

	// ============================================
	// VISUAL
	// ============================================

	/** Primary faction color */
	UPROPERTY(EditDefaultsOnly, BlueprintReadOnly, Category = "Faction|Visual")
	FLinearColor PrimaryColor = FLinearColor::Gray;

	/** Secondary faction color */
	UPROPERTY(EditDefaultsOnly, BlueprintReadOnly, Category = "Faction|Visual")
	FLinearColor SecondaryColor = FLinearColor::White;

	/** Faction icon for UI */
	UPROPERTY(EditDefaultsOnly, BlueprintReadOnly, Category = "Faction|Visual")
	TSoftObjectPtr<UTexture2D> FactionIcon;

	/** Faction banner/flag */
	UPROPERTY(EditDefaultsOnly, BlueprintReadOnly, Category = "Faction|Visual")
	TSoftObjectPtr<UTexture2D> FactionBanner;

	// ============================================
	// BEHAVIOR
	// ============================================

	/** Is this a player-controllable faction? */
	UPROPERTY(EditDefaultsOnly, BlueprintReadOnly, Category = "Faction|Behavior")
	bool bIsPlayerFaction = false;

	/** Can units of this faction be attacked? */
	UPROPERTY(EditDefaultsOnly, BlueprintReadOnly, Category = "Faction|Behavior")
	bool bCanBeAttacked = true;

	/** Can this faction engage in trade? */
	UPROPERTY(EditDefaultsOnly, BlueprintReadOnly, Category = "Faction|Behavior")
	bool bCanTrade = true;

	/** Does this faction raid player bases? */
	UPROPERTY(EditDefaultsOnly, BlueprintReadOnly, Category = "Faction|Behavior")
	bool bCanRaid = false;

	/** Does this faction capture prisoners? */
	UPROPERTY(EditDefaultsOnly, BlueprintReadOnly, Category = "Faction|Behavior")
	bool bTakesPrisoners = false;

	// ============================================
	// RELATIONSHIPS
	// ============================================

	/** Default relationships with other factions */
	UPROPERTY(EditDefaultsOnly, BlueprintReadOnly, Category = "Faction|Relationships")
	TArray<FRTSFactionRelationshipEntry> DefaultRelationships;

	// ============================================
	// REPUTATION THRESHOLDS
	// ============================================

	/** Reputation needed to be Allied (default: 75) */
	UPROPERTY(EditDefaultsOnly, BlueprintReadOnly, Category = "Faction|Reputation", meta = (ClampMin = "0", ClampMax = "100"))
	int32 AlliedThreshold = 75;

	/** Reputation needed to be Friendly (default: 25) */
	UPROPERTY(EditDefaultsOnly, BlueprintReadOnly, Category = "Faction|Reputation", meta = (ClampMin = "-100", ClampMax = "100"))
	int32 FriendlyThreshold = 25;

	/** Reputation below which is Hostile (default: -25) */
	UPROPERTY(EditDefaultsOnly, BlueprintReadOnly, Category = "Faction|Reputation", meta = (ClampMin = "-100", ClampMax = "100"))
	int32 HostileThreshold = -25;

	/** Reputation below which is At War (default: -75) */
	UPROPERTY(EditDefaultsOnly, BlueprintReadOnly, Category = "Faction|Reputation", meta = (ClampMin = "-100", ClampMax = "0"))
	int32 AtWarThreshold = -75;

	// ============================================
	// HELPERS
	// ============================================

	/** Get relation based on reputation value */
	UFUNCTION(BlueprintPure, Category = "Faction")
	ERTSFactionRelation GetRelationFromReputation(int32 Reputation) const;

	/** Convert to FRTSFactionInfo struct */
	UFUNCTION(BlueprintPure, Category = "Faction")
	FRTSFactionInfo ToFactionInfo() const;

	// UPrimaryDataAsset interface
	virtual FPrimaryAssetId GetPrimaryAssetId() const override;
};

