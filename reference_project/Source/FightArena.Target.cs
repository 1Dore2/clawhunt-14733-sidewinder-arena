using UnrealBuildTool;
using System.Collections.Generic;

public class FightArenaTarget : TargetRules
{
    public FightArenaTarget(TargetInfo Target) : base(Target)
    {
        Type = TargetType.Game;
        DefaultBuildSettings = BuildSettingsVersion.V4;
        IncludeOrderVersion = EngineIncludeOrderVersion.Unreal5_3;
        ExtraModuleNames.Add("FightArena");
    }
}
