using UnrealBuildTool;

public class NexoraHorizon : ModuleRules
{
    public NexoraHorizon(ReadOnlyTargetRules Target) : base(Target)
    {
        PCHUsage = PCHUsageMode.UseExplicitOrSharedPCHs;
        PublicDependencyModuleNames.AddRange(new string[]
        {
            "Core", "CoreUObject", "Engine", "InputCore", "UMG", "NavigationSystem"
        });
    }
}
