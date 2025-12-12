// Copyright Epic Games, Inc. All Rights Reserved.

using UnrealBuildTool;

public class RTS : ModuleRules
{
	public RTS(ReadOnlyTargetRules Target) : base(Target)
	{
		PCHUsage = PCHUsageMode.UseExplicitOrSharedPCHs;

		PublicIncludePaths.AddRange(new string[] { "RTS/Public" });
		PrivateIncludePaths.AddRange(new string[] { "RTS/Private" });

		PublicDependencyModuleNames.AddRange(new string[] { 
			"Core", 
			"CoreUObject", 
			"Engine", 
			"InputCore", 
			"NavigationSystem", 
			"AIModule", 
			"Niagara", 
			"EnhancedInput",
			// GAS - Gameplay Ability System
			"GameplayAbilities",
			"GameplayTags",
			"GameplayTasks",
			// Networking
			"NetCore",
			// UI/Slate
			"Slate",
			"SlateCore",
			"UMG"
		});
	}
}
