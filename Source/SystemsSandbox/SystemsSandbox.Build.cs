// Copyright Epic Games, Inc. All Rights Reserved.

using UnrealBuildTool;
using UnrealBuildTool.Rules;

public class SystemsSandbox : ModuleRules
{
	public SystemsSandbox(ReadOnlyTargetRules Target) : base(Target)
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
            "GameplayTags",
            "GameplayStateTreeModule",
			"UMG",
			"Slate"
		});

		PrivateDependencyModuleNames.AddRange(new string[] { });

		PublicIncludePaths.AddRange(new string[] {
			"SystemsSandbox",
			"SystemsSandbox/Variant_Platforming",
			"SystemsSandbox/Variant_Platforming/Animation",
			"SystemsSandbox/Variant_Combat",
			"SystemsSandbox/Variant_Combat/AI",
			"SystemsSandbox/Variant_Combat/Animation",
			"SystemsSandbox/Variant_Combat/Gameplay",
			"SystemsSandbox/Variant_Combat/Interfaces",
			"SystemsSandbox/Variant_Combat/UI",
			"SystemsSandbox/Variant_SideScrolling",
			"SystemsSandbox/Variant_SideScrolling/AI",
			"SystemsSandbox/Variant_SideScrolling/Gameplay",
			"SystemsSandbox/Variant_SideScrolling/Interfaces",
			"SystemsSandbox/Variant_SideScrolling/UI"
		});

		// Uncomment if you are using Slate UI
		// PrivateDependencyModuleNames.AddRange(new string[] { "Slate", "SlateCore" });

		// Uncomment if you are using online features
		// PrivateDependencyModuleNames.Add("OnlineSubsystem");

		// To include OnlineSubsystemSteam, add it to the plugins section in your uproject file with the Enabled attribute set to true
	}
}
