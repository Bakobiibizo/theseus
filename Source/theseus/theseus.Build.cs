using UnrealBuildTool;
public class theseus : ModuleRules
{
    // Gameplay, combat, weapon presentation, collision, and explicit smoke-test sources share the runtime module.
    public theseus(ReadOnlyTargetRules Target) : base(Target)
    {
        PCHUsage = PCHUsageMode.UseExplicitOrSharedPCHs;
        PublicDependencyModuleNames.AddRange(new[] { "Core", "CoreUObject", "Engine", "InputCore" });
    }
}
