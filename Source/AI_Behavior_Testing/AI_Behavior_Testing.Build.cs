// Copyright Epic Games, Inc. All Rights Reserved.

using UnrealBuildTool;

public class AI_Behavior_Testing : ModuleRules
{
	public AI_Behavior_Testing(ReadOnlyTargetRules Target) : base(Target)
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

		PrivateDependencyModuleNames.AddRange(new string[] { });

		PublicIncludePaths.AddRange(new string[] {
			"AI_Behavior_Testing",
			"AI_Behavior_Testing/Variant_Platforming",
			"AI_Behavior_Testing/Variant_Platforming/Animation",
			"AI_Behavior_Testing/Variant_Combat",
			"AI_Behavior_Testing/Variant_Combat/AI",
			"AI_Behavior_Testing/Variant_Combat/Animation",
			"AI_Behavior_Testing/Variant_Combat/Gameplay",
			"AI_Behavior_Testing/Variant_Combat/Interfaces",
			"AI_Behavior_Testing/Variant_Combat/UI",
			"AI_Behavior_Testing/Variant_SideScrolling",
			"AI_Behavior_Testing/Variant_SideScrolling/AI",
			"AI_Behavior_Testing/Variant_SideScrolling/Gameplay",
			"AI_Behavior_Testing/Variant_SideScrolling/Interfaces",
			"AI_Behavior_Testing/Variant_SideScrolling/UI"
		});

		// Uncomment if you are using Slate UI
		// PrivateDependencyModuleNames.AddRange(new string[] { "Slate", "SlateCore" });

		// Uncomment if you are using online features
		// PrivateDependencyModuleNames.Add("OnlineSubsystem");

		// To include OnlineSubsystemSteam, add it to the plugins section in your uproject file with the Enabled attribute set to true
	}
}
