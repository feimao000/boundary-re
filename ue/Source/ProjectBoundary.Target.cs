using UnrealBuildTool;
using System.Collections.Generic;

public class ProjectBoundaryTarget : TargetRules
{
	public ProjectBoundaryTarget(TargetInfo Target) : base(Target)
	{
		Type = TargetType.Game;
		DefaultBuildSettings = BuildSettingsVersion.V2;
		ExtraModuleNames.Add("ProjectBoundary");
		ExtraModuleNames.Add("PBDataTable");
	}
}

