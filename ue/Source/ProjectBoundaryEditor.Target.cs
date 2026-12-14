using UnrealBuildTool;
using System.Collections.Generic;

public class ProjectBoundaryEditorTarget : TargetRules
{
	public ProjectBoundaryEditorTarget(TargetInfo Target) : base(Target)
	{
		Type = TargetType.Editor;
		DefaultBuildSettings = BuildSettingsVersion.V2;
		ExtraModuleNames.Add("ProjectBoundary");
		ExtraModuleNames.Add("PBDataTable");
	}
}

