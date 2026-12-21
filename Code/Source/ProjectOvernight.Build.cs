// Overnight | Niklas Mosbach | ProjectOvernight.Build.cs
// Project revision 17f6467 | Source/ProjectOvernight/ProjectOvernight.Build.cs
// Additional contributors in the file history: AesirSkadi.
// Shared file. Other contributors in this revision: BigMoneyMichael.
// Changes by teammates are identified below by original line number.
// BigMoneyMichael | 11

// Copyright Epic Games, Inc. All Rights Reserved.

using UnrealBuildTool;

public class ProjectOvernight : ModuleRules
{
	public ProjectOvernight(ReadOnlyTargetRules Target) : base(Target)
	{
		PCHUsage = PCHUsageMode.UseExplicitOrSharedPCHs;

		PublicDependencyModuleNames.AddRange(new string[] {"ArticyRuntime", "Core", "CoreUObject", "Engine", "InputCore", "EnhancedInput", "AIModule", "NavigationSystem", "LevelSequence", "MovieScene" });
	}
}
