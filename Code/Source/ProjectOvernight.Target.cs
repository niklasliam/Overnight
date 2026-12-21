// Overnight | Niklas Mosbach | ProjectOvernight.Target.cs
// Project revision 17f6467 | Source/ProjectOvernight.Target.cs
// Git attributes this revision to niklasliam. Engine templates and team assets are separate.

// Copyright Epic Games, Inc. All Rights Reserved.

using UnrealBuildTool;
using System.Collections.Generic;

public class ProjectOvernightTarget : TargetRules
{
	public ProjectOvernightTarget(TargetInfo Target) : base(Target)
	{
		Type = TargetType.Game;
		DefaultBuildSettings = BuildSettingsVersion.V5;
		IncludeOrderVersion = EngineIncludeOrderVersion.Unreal5_5;
		ExtraModuleNames.Add("ProjectOvernight");
	}
}
