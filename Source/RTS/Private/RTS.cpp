// Copyright Epic Games, Inc. All Rights Reserved.

#include "RTS.h"
#include "Modules/ModuleManager.h"
#include "GAS/RTSGameplayTags.h"

DEFINE_LOG_CATEGORY(LogRTS)

/**
 * FRTSModule
 * 
 * Custom game module that initializes native gameplay tags on startup.
 */
class FRTSModule : public FDefaultGameModuleImpl
{
public:
	virtual void StartupModule() override
	{
		FDefaultGameModuleImpl::StartupModule();

		// Initialize native gameplay tags
		FRTSGameplayTags::InitializeNativeTags();

		UE_LOG(LogRTS, Log, TEXT("RTS Module initialized with native gameplay tags"));
	}

	virtual void ShutdownModule() override
	{
		FDefaultGameModuleImpl::ShutdownModule();
	}
};

IMPLEMENT_PRIMARY_GAME_MODULE(FRTSModule, RTS, "RTS");
