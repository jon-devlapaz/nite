using UnrealBuildTool;
public class MileZeroTarget : TargetRules {
 public MileZeroTarget(TargetInfo Target) : base(Target) {
 Type = TargetType.Game;
 DefaultBuildSettings = BuildSettingsVersion.V8;
 IncludeOrderVersion = EngineIncludeOrderVersion.Unreal5_9;
 ExtraModuleNames.Add("MileZero");
 }
}
