using UnrealBuildTool;
public class theseus : ModuleRules
{
    // Gameplay and explicit smoke-test sources share the same runtime module.
    public theseus(ReadOnlyTargetRules Target) : base(Target)
    {
        PCHUsage = PCHUsageMode.UseExplicitOrSharedPCHs;
        PublicDependencyModuleNames.AddRange(new[] { "Core", "CoreUObject", "Engine", "InputCore" });
    }
}
