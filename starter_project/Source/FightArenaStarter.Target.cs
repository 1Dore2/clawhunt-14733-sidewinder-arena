using UnrealBuildTool;
using System.Collections.Generic;

public class FightArenaStarterTarget : TargetRules
{
    public FightArenaStarterTarget(TargetInfo Target) : base(Target)
    {
        Type = TargetType.Game;
        DefaultBuildSettings = BuildSettingsVersion.V4;
        IncludeOrderVersion = EngineIncludeOrderVersion.Unreal5_3;
        ExtraModuleNames.Add("FightArenaStarter");
    }
}