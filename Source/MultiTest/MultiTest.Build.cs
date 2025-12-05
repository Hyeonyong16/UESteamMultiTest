// Copyright Epic Games, Inc. All Rights Reserved.

using UnrealBuildTool;

public class MultiTest : ModuleRules
{
	public MultiTest(ReadOnlyTargetRules Target) : base(Target)
	{
		PCHUsage = PCHUsageMode.UseExplicitOrSharedPCHs;

		PublicDependencyModuleNames.AddRange(new string[] {
			"Core",
			"CoreUObject",
			"Engine",
			"InputCore",
			"EnhancedInput",
			"AIModule",
			"StateTreeModule",
			"GameplayStateTreeModule",
			"UMG",
			"Slate"
		});

		PrivateDependencyModuleNames.AddRange(new string[] { 
			"OnlineSubsystem",
			"OnlineSubsystemUtils",
			"OnlineSubsystemSteam" 
		});
		
		//DynamicallyLoadedModuleNames.Add("OnlineSubsystemSteam");

		PublicIncludePaths.AddRange(new string[] {
			"MultiTest",
			"MultiTest/Variant_Platforming",
			"MultiTest/Variant_Platforming/Animation",
			"MultiTest/Variant_Combat",
			"MultiTest/Variant_Combat/AI",
			"MultiTest/Variant_Combat/Animation",
			"MultiTest/Variant_Combat/Gameplay",
			"MultiTest/Variant_Combat/Interfaces",
			"MultiTest/Variant_Combat/UI",
			"MultiTest/Variant_SideScrolling",
			"MultiTest/Variant_SideScrolling/AI",
			"MultiTest/Variant_SideScrolling/Gameplay",
			"MultiTest/Variant_SideScrolling/Interfaces",
			"MultiTest/Variant_SideScrolling/UI"
		});
		
		// Uncomment if you are using Slate UI
		// PrivateDependencyModuleNames.AddRange(new string[] { "Slate", "SlateCore" });

		// Uncomment if you are using online features
		// PrivateDependencyModuleNames.Add("OnlineSubsystem");

		// To include OnlineSubsystemSteam, add it to the plugins section in your uproject file with the Enabled attribute set to true
	}
}
