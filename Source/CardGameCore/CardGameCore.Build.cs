// Copyright Epic Games, Inc. All Rights Reserved.

using UnrealBuildTool;

public class CardGameCore : ModuleRules
{
	public CardGameCore(ReadOnlyTargetRules Target) : base(Target)
	{
		PCHUsage = PCHUsageMode.UseExplicitOrSharedPCHs;
	
		PublicDependencyModuleNames.AddRange(new string[] { 
			"Core", 
			"CoreUObject", 
			"Engine", 
			"InputCore", 
			"EnhancedInput",
			"UMG",                    // Для Widgets
			"Slate",                  // Для UI
			"SlateCore",              // Для UI
			"AssetRegistry",          // Для загрузки Data Assets
			"GameplayTags",           // Для тегов (опционально, но полезно)
			"DeveloperSettings"       // Для настроек (опционально)
		});

		PrivateDependencyModuleNames.AddRange(new string[] {  });

		// Uncomment if you are using Slate UI
		// PrivateDependencyModuleNames.AddRange(new string[] { "Slate", "SlateCore" });
		
		// Uncomment if you are using online features
		// PrivateDependencyModuleNames.Add("OnlineSubsystem");

		// To include OnlineSubsystemSteam, add it to the plugins section in your uproject file with the Enabled attribute set to true
	}
}
