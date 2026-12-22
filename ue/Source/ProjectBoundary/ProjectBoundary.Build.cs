using UnrealBuildTool;

public class ProjectBoundary : ModuleRules
{
	public ProjectBoundary(ReadOnlyTargetRules Target) : base(Target)
	{
		PCHUsage = PCHUsageMode.UseExplicitOrSharedPCHs;
		PrivateDependencyModuleNames.Add("AssetRegistry");
		PublicDependencyModuleNames.AddRange(new string[] { "Core", "CoreUObject", "Engine", "InputCore", "UMG", "Slate", "SlateCore", "GameplayTags", "GameplayAbilities", "GameplayTasks", "AIModule", "Niagara", "CommonUI", "CommonInput", "PhysicsCore", "Json", "CinematicCamera", "OnlineSubsystemUtils", "Lobby", "ReplicationGraph", "SignificanceManager", "GameplayCameras" });
	}
}





