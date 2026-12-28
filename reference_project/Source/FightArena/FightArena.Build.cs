using UnrealBuildTool;

public class FightArena : ModuleRules
{
    public FightArena(ReadOnlyTargetRules Target) : base(Target)
    {
        PCHUsage = PCHUsageMode.UseExplicitOrSharedPCHs;
        PublicIncludePaths.Add(ModuleDirectory);
        PublicDependencyModuleNames.AddRange(new string[]
        {
            "Core",
            "CoreUObject",
            "Engine",
            "InputCore",
            "ApplicationCore"
        });
        PublicSystemLibraries.Add("winmm.lib");
    }
}
