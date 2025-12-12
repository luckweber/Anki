// Copyright Epic Games, Inc. All Rights Reserved.

#pragma once

#include "CoreMinimal.h"
#include "Subsystems/GameInstanceSubsystem.h"
#include "RTSDataSubsystem.generated.h"

class URTSFactionDataAsset;
class URTSBuildingDataAsset;
class URTSResourceDataAsset;
class URTSCharacterDataAsset;
class URTSCombatConfigDataAsset;

/**
 * URTSDataSubsystem
 * 
 * Game Instance Subsystem that manages all Data Assets.
 * Loads and caches data assets for quick access throughout the game.
 * 
 * Access via: GetGameInstance()->GetSubsystem<URTSDataSubsystem>()
 */
UCLASS()
class RTS_API URTSDataSubsystem : public UGameInstanceSubsystem
{
	GENERATED_BODY()

public:
	virtual void Initialize(FSubsystemCollectionBase& Collection) override;
	virtual void Deinitialize() override;

	// ============================================
	// FACTIONS
	// ============================================

	/** Get all faction data assets */
	UFUNCTION(BlueprintPure, Category = "RTS|Data")
	TArray<URTSFactionDataAsset*> GetAllFactions() const;

	/** Get faction by ID */
	UFUNCTION(BlueprintPure, Category = "RTS|Data")
	URTSFactionDataAsset* GetFaction(int32 FactionID) const;

	/** Get faction by name */
	UFUNCTION(BlueprintPure, Category = "RTS|Data")
	URTSFactionDataAsset* GetFactionByName(FName FactionName) const;

	// ============================================
	// BUILDINGS
	// ============================================

	/** Get all building data assets */
	UFUNCTION(BlueprintPure, Category = "RTS|Data")
	TArray<URTSBuildingDataAsset*> GetAllBuildings() const;

	/** Get building by ID */
	UFUNCTION(BlueprintPure, Category = "RTS|Data")
	URTSBuildingDataAsset* GetBuilding(FName BuildingID) const;

	/** Get buildings by category */
	UFUNCTION(BlueprintPure, Category = "RTS|Data")
	TArray<URTSBuildingDataAsset*> GetBuildingsByCategory(ERTSBuildingCategory Category) const;

	// ============================================
	// RESOURCES
	// ============================================

	/** Get all resource data assets */
	UFUNCTION(BlueprintPure, Category = "RTS|Data")
	TArray<URTSResourceDataAsset*> GetAllResources() const;

	/** Get resource by type */
	UFUNCTION(BlueprintPure, Category = "RTS|Data")
	URTSResourceDataAsset* GetResource(ERTSResourceType ResourceType) const;

	/** Get resource by ID */
	UFUNCTION(BlueprintPure, Category = "RTS|Data")
	URTSResourceDataAsset* GetResourceByID(FName ResourceID) const;

	// ============================================
	// CHARACTERS
	// ============================================

	/** Get all character data assets */
	UFUNCTION(BlueprintPure, Category = "RTS|Data")
	TArray<URTSCharacterDataAsset*> GetAllCharacters() const;

	/** Get character by ID */
	UFUNCTION(BlueprintPure, Category = "RTS|Data")
	URTSCharacterDataAsset* GetCharacter(FName CharacterID) const;

	/** Get characters by race */
	UFUNCTION(BlueprintPure, Category = "RTS|Data")
	TArray<URTSCharacterDataAsset*> GetCharactersByRace(ERTSCharacterRace Race) const;

	// ============================================
	// COMBAT CONFIG
	// ============================================

	/** Get combat configuration */
	UFUNCTION(BlueprintPure, Category = "RTS|Data")
	URTSCombatConfigDataAsset* GetCombatConfig() const { return CombatConfig; }

	/** Set combat configuration (can override default) */
	UFUNCTION(BlueprintCallable, Category = "RTS|Data")
	void SetCombatConfig(URTSCombatConfigDataAsset* NewConfig);

	// ============================================
	// LOADING
	// ============================================

	/** Reload all data assets */
	UFUNCTION(BlueprintCallable, Category = "RTS|Data")
	void ReloadAllData();

	/** Is data loaded? */
	UFUNCTION(BlueprintPure, Category = "RTS|Data")
	bool IsDataLoaded() const { return bDataLoaded; }

	// ============================================
	// STATIC HELPER
	// ============================================

	/** Get subsystem from world context */
	UFUNCTION(BlueprintPure, Category = "RTS|Data", meta = (WorldContext = "WorldContextObject"))
	static URTSDataSubsystem* GetDataSubsystem(UObject* WorldContextObject);

protected:
	/** Load all data assets from Asset Manager */
	void LoadAllDataAssets();

	/** Load assets of a specific type */
	template<typename T>
	void LoadAssetsOfType(const FPrimaryAssetType& AssetType, TArray<T*>& OutArray);

private:
	/** Loaded faction data */
	UPROPERTY()
	TArray<URTSFactionDataAsset*> Factions;

	/** Faction lookup by ID */
	UPROPERTY()
	TMap<int32, URTSFactionDataAsset*> FactionsByID;

	/** Loaded building data */
	UPROPERTY()
	TArray<URTSBuildingDataAsset*> Buildings;

	/** Building lookup by ID */
	UPROPERTY()
	TMap<FName, URTSBuildingDataAsset*> BuildingsByID;

	/** Loaded resource data */
	UPROPERTY()
	TArray<URTSResourceDataAsset*> Resources;

	/** Resource lookup by type */
	UPROPERTY()
	TMap<ERTSResourceType, URTSResourceDataAsset*> ResourcesByType;

	/** Loaded character data */
	UPROPERTY()
	TArray<URTSCharacterDataAsset*> Characters;

	/** Character lookup by ID */
	UPROPERTY()
	TMap<FName, URTSCharacterDataAsset*> CharactersByID;

	/** Combat configuration */
	UPROPERTY()
	URTSCombatConfigDataAsset* CombatConfig;

	/** Is data loaded? */
	bool bDataLoaded = false;
};

