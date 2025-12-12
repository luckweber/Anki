// Copyright Epic Games, Inc. All Rights Reserved.

#include "Data/RTSBuildingDataAsset.h"
#include "Buildings/RTSBuildingBase.h"

URTSBuildingDataAsset::URTSBuildingDataAsset()
{
	BuildingID = NAME_None;
	DisplayName = FText::FromString(TEXT("Unknown Building"));
}

FRTSBuildingData URTSBuildingDataAsset::ToBuildingData() const
{
	FRTSBuildingData Data;
	Data.BuildingID = BuildingID;
	Data.DisplayName = DisplayName.ToString();
	Data.Description = Description;
	Data.MaxHealth = MaxHealth;
	Data.BuildTime = BuildTime;
	Data.BuildingSize = BuildingSize;
	Data.BuildCosts = BuildCosts;
	Data.bRequiresFlatGround = bRequiresFlatGround;
	Data.bCanBeBuiltInTown = bCanBeBuiltInTown;
	Data.BuildingClass = BuildingClass;
	
	// Load icon if set
	if (!Icon.IsNull())
	{
		Data.Icon = Icon.LoadSynchronous();
	}
	
	return Data;
}

FPrimaryAssetId URTSBuildingDataAsset::GetPrimaryAssetId() const
{
	return FPrimaryAssetId(TEXT("RTSBuilding"), BuildingID);
}

