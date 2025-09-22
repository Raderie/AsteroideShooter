// Copyright Epic Games, Inc. All Rights Reserved.

using UnrealBuildTool;

public class AsteroideGame : ModuleRules
{
	public AsteroideGame(ReadOnlyTargetRules Target) : base(Target)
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
			"AsteroideGame",
			"AsteroideGame/Variant_Platforming",
			"AsteroideGame/Variant_Platforming/Animation",
			"AsteroideGame/Variant_Combat",
			"AsteroideGame/Variant_Combat/AI",
			"AsteroideGame/Variant_Combat/Animation",
			"AsteroideGame/Variant_Combat/Gameplay",
			"AsteroideGame/Variant_Combat/Interfaces",
			"AsteroideGame/Variant_Combat/UI",
			"AsteroideGame/Variant_SideScrolling",
			"AsteroideGame/Variant_SideScrolling/AI",
			"AsteroideGame/Variant_SideScrolling/Gameplay",
			"AsteroideGame/Variant_SideScrolling/Interfaces",
			"AsteroideGame/Variant_SideScrolling/UI",
			"EnhancedInput/Public" 
		});

		// Uncomment if you are using Slate UI
		// PrivateDependencyModuleNames.AddRange(new string[] { "Slate", "SlateCore" });

		// Uncomment if you are using online features
		// PrivateDependencyModuleNames.Add("OnlineSubsystem");

		// To include OnlineSubsystemSteam, add it to the plugins section in your uproject file with the Enabled attribute set to true
	}
}
