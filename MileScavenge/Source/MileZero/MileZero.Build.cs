using UnrealBuildTool;
public class MileZero : ModuleRules {
 public MileZero(ReadOnlyTargetRules Target) : base(Target) {
 PCHUsage = PCHUsageMode.UseExplicitOrSharedPCHs;
 PublicDependencyModuleNames.AddRange(new string[]{"Core","CoreUObject","Engine","InputCore","ImageWrapper","ImageCore","Slate","SlateCore","AudioMixer"});
 }
}
