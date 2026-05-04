// Copyright Epic Games, Inc. All Rights Reserved.

using UnrealBuildTool;

public class Freehit : ModuleRules
{
	public Freehit(ReadOnlyTargetRules Target) : base(Target)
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
			"Slate",
			"NavigationSystem",
			"PCG"
        });

		PrivateDependencyModuleNames.AddRange(new string[] { });

		PublicIncludePaths.AddRange(new string[] {
			"Freehit",
			"Freehit/Variant_Shooter",
			"Freehit/Variant_Shooter/AI",
			"Freehit/Variant_Shooter/AI/Behavior Tree",
            "Freehit/Variant_Shooter/UI",
			"Freehit/Variant_Shooter/Weapons",
            "Freehit/Variant_Shooter/Chaos",
            "Freehit/Variant_Shooter/PCG"
        });

		// Uncomment if you are using Slate UI
		// PrivateDependencyModuleNames.AddRange(new string[] { "Slate", "SlateCore" });

		// Uncomment if you are using online features
		// PrivateDependencyModuleNames.Add("OnlineSubsystem");

		// To include OnlineSubsystemSteam, add it to the plugins section in your uproject file with the Enabled attribute set to true
	}
}
