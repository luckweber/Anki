// Copyright Epic Games, Inc. All Rights Reserved.

#include "Data/RTSDataSubsystem.h"
#include "Data/RTSFactionDataAsset.h"
#include "Data/RTSBuildingDataAsset.h"
#include "Data/RTSResourceDataAsset.h"
#include "Data/RTSCharacterDataAsset.h"
#include "Data/RTSCombatConfigDataAsset.h"
#include "Engine/AssetManager.h"

void URTSDataSubsystem::Initialize(FSubsystemCollectionBase& Collection)
{
	Super::Initialize(Collection);
	LoadAllDataAssets();
}

void URTSDataSubsystem::Deinitialize()
{
	Factions.Empty();
	FactionsByID.Empty();
	Buildings.Empty();
	BuildingsByID.Empty();
	Resources.Empty();
	ResourcesByType.Empty();
	Characters.Empty();
	CharactersByID.Empty();
	CombatConfig = nullptr;
	bDataLoaded = false;
	
	Super::Deinitialize();
}

void URTSDataSubsystem::LoadAllDataAssets()
{
	UAssetManager& AssetManager = UAssetManager::Get();

	// Load Factions
	{
		TArray<FPrimaryAssetId> AssetIds;
		AssetManager.GetPrimaryAssetIdList(FPrimaryAssetType(TEXT("RTSFaction")), AssetIds);

		for (const FPrimaryAssetId& AssetId : AssetIds)
		{
			FSoftObjectPath AssetPath = AssetManager.GetPrimaryAssetPath(AssetId);
			if (URTSFactionDataAsset* Asset = Cast<URTSFactionDataAsset>(AssetPath.TryLoad()))
			{
				Factions.Add(Asset);
				FactionsByID.Add(Asset->FactionID, Asset);
			}
		}
		UE_LOG(LogTemp, Log, TEXT("RTSDataSubsystem: Loaded %d faction assets"), Factions.Num());
	}

	// Load Buildings
	{
		TArray<FPrimaryAssetId> AssetIds;
		AssetManager.GetPrimaryAssetIdList(FPrimaryAssetType(TEXT("RTSBuilding")), AssetIds);

		for (const FPrimaryAssetId& AssetId : AssetIds)
		{
			FSoftObjectPath AssetPath = AssetManager.GetPrimaryAssetPath(AssetId);
			if (URTSBuildingDataAsset* Asset = Cast<URTSBuildingDataAsset>(AssetPath.TryLoad()))
			{
				Buildings.Add(Asset);
				BuildingsByID.Add(Asset->BuildingID, Asset);
			}
		}
		UE_LOG(LogTemp, Log, TEXT("RTSDataSubsystem: Loaded %d building assets"), Buildings.Num());
	}

	// Load Resources
	{
		TArray<FPrimaryAssetId> AssetIds;
		AssetManager.GetPrimaryAssetIdList(FPrimaryAssetType(TEXT("RTSResource")), AssetIds);

		for (const FPrimaryAssetId& AssetId : AssetIds)
		{
			FSoftObjectPath AssetPath = AssetManager.GetPrimaryAssetPath(AssetId);
			if (URTSResourceDataAsset* Asset = Cast<URTSResourceDataAsset>(AssetPath.TryLoad()))
			{
				Resources.Add(Asset);
				ResourcesByType.Add(Asset->ResourceType, Asset);
			}
		}
		UE_LOG(LogTemp, Log, TEXT("RTSDataSubsystem: Loaded %d resource assets"), Resources.Num());
	}

	// Load Characters
	{
		TArray<FPrimaryAssetId> AssetIds;
		AssetManager.GetPrimaryAssetIdList(FPrimaryAssetType(TEXT("RTSCharacter")), AssetIds);

		for (const FPrimaryAssetId& AssetId : AssetIds)
		{
			FSoftObjectPath AssetPath = AssetManager.GetPrimaryAssetPath(AssetId);
			if (URTSCharacterDataAsset* Asset = Cast<URTSCharacterDataAsset>(AssetPath.TryLoad()))
			{
				Characters.Add(Asset);
				CharactersByID.Add(Asset->CharacterID, Asset);
			}
		}
		UE_LOG(LogTemp, Log, TEXT("RTSDataSubsystem: Loaded %d character assets"), Characters.Num());
	}

	// Load Combat Config
	{
		TArray<FPrimaryAssetId> AssetIds;
		AssetManager.GetPrimaryAssetIdList(FPrimaryAssetType(TEXT("RTSCombatConfig")), AssetIds);

		if (AssetIds.Num() > 0)
		{
			FSoftObjectPath AssetPath = AssetManager.GetPrimaryAssetPath(AssetIds[0]);
			CombatConfig = Cast<URTSCombatConfigDataAsset>(AssetPath.TryLoad());
			if (CombatConfig)
			{
				UE_LOG(LogTemp, Log, TEXT("RTSDataSubsystem: Loaded combat config"));
			}
		}

		// Create default if none found
		if (!CombatConfig)
		{
			CombatConfig = NewObject<URTSCombatConfigDataAsset>(this);
			UE_LOG(LogTemp, Log, TEXT("RTSDataSubsystem: Using default combat config"));
		}
	}

	bDataLoaded = true;
}

// ============================================
// FACTIONS
// ============================================

TArray<URTSFactionDataAsset*> URTSDataSubsystem::GetAllFactions() const
{
	return Factions;
}

URTSFactionDataAsset* URTSDataSubsystem::GetFaction(int32 FactionID) const
{
	const URTSFactionDataAsset* const* Found = FactionsByID.Find(FactionID);
	return Found ? const_cast<URTSFactionDataAsset*>(*Found) : nullptr;
}

URTSFactionDataAsset* URTSDataSubsystem::GetFactionByName(FName FactionName) const
{
	for (URTSFactionDataAsset* Faction : Factions)
	{
		if (Faction && Faction->FactionName == FactionName)
		{
			return Faction;
		}
	}
	return nullptr;
}

// ============================================
// BUILDINGS
// ============================================

TArray<URTSBuildingDataAsset*> URTSDataSubsystem::GetAllBuildings() const
{
	return Buildings;
}

URTSBuildingDataAsset* URTSDataSubsystem::GetBuilding(FName BuildingID) const
{
	const URTSBuildingDataAsset* const* Found = BuildingsByID.Find(BuildingID);
	return Found ? const_cast<URTSBuildingDataAsset*>(*Found) : nullptr;
}

TArray<URTSBuildingDataAsset*> URTSDataSubsystem::GetBuildingsByCategory(ERTSBuildingCategory Category) const
{
	TArray<URTSBuildingDataAsset*> Result;
	for (URTSBuildingDataAsset* Building : Buildings)
	{
		if (Building && Building->Category == Category)
		{
			Result.Add(Building);
		}
	}
	return Result;
}

// ============================================
// RESOURCES
// ============================================

TArray<URTSResourceDataAsset*> URTSDataSubsystem::GetAllResources() const
{
	return Resources;
}

URTSResourceDataAsset* URTSDataSubsystem::GetResource(ERTSResourceType ResourceType) const
{
	const URTSResourceDataAsset* const* Found = ResourcesByType.Find(ResourceType);
	return Found ? const_cast<URTSResourceDataAsset*>(*Found) : nullptr;
}

URTSResourceDataAsset* URTSDataSubsystem::GetResourceByID(FName ResourceID) const
{
	for (URTSResourceDataAsset* Resource : Resources)
	{
		if (Resource && Resource->ResourceID == ResourceID)
		{
			return Resource;
		}
	}
	return nullptr;
}

// ============================================
// CHARACTERS
// ============================================

TArray<URTSCharacterDataAsset*> URTSDataSubsystem::GetAllCharacters() const
{
	return Characters;
}

URTSCharacterDataAsset* URTSDataSubsystem::GetCharacter(FName CharacterID) const
{
	const URTSCharacterDataAsset* const* Found = CharactersByID.Find(CharacterID);
	return Found ? const_cast<URTSCharacterDataAsset*>(*Found) : nullptr;
}

TArray<URTSCharacterDataAsset*> URTSDataSubsystem::GetCharactersByRace(ERTSCharacterRace Race) const
{
	TArray<URTSCharacterDataAsset*> Result;
	for (URTSCharacterDataAsset* Character : Characters)
	{
		if (Character && Character->Race == Race)
		{
			Result.Add(Character);
		}
	}
	return Result;
}

// ============================================
// COMBAT CONFIG
// ============================================

void URTSDataSubsystem::SetCombatConfig(URTSCombatConfigDataAsset* NewConfig)
{
	if (NewConfig)
	{
		CombatConfig = NewConfig;
	}
}

// ============================================
// LOADING
// ============================================

void URTSDataSubsystem::ReloadAllData()
{
	Factions.Empty();
	FactionsByID.Empty();
	Buildings.Empty();
	BuildingsByID.Empty();
	Resources.Empty();
	ResourcesByType.Empty();
	Characters.Empty();
	CharactersByID.Empty();
	bDataLoaded = false;

	LoadAllDataAssets();
}

// ============================================
// STATIC
// ============================================

URTSDataSubsystem* URTSDataSubsystem::GetDataSubsystem(UObject* WorldContextObject)
{
	if (!WorldContextObject)
	{
		return nullptr;
	}

	UWorld* World = WorldContextObject->GetWorld();
	if (!World)
	{
		return nullptr;
	}

	UGameInstance* GameInstance = World->GetGameInstance();
	if (!GameInstance)
	{
		return nullptr;
	}

	return GameInstance->GetSubsystem<URTSDataSubsystem>();
}

