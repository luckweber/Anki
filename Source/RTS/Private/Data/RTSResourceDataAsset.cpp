// Copyright Epic Games, Inc. All Rights Reserved.

#include "Data/RTSResourceDataAsset.h"

URTSResourceDataAsset::URTSResourceDataAsset()
{
	ResourceID = NAME_None;
	DisplayName = FText::FromString(TEXT("Unknown Resource"));
}

FPrimaryAssetId URTSResourceDataAsset::GetPrimaryAssetId() const
{
	return FPrimaryAssetId(TEXT("RTSResource"), ResourceID);
}

