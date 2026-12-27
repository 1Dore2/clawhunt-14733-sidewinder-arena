using UnrealBuildTool;
using System.Collections.Generic;

public class FightArenaStarterEditorTarget : TargetRules
{
    public FightArenaStarterEditorTarget(TargetInfo Target) : base(Target)
    {
        Type = TargetType.Editor;
        DefaultBuildSettings = BuildSettingsVersion.V4;
        IncludeOrderVersion = EngineIncludeOrderVersion.Unreal5_3;
        ExtraModuleNames.Add("FightArenaStarter");
    }
}