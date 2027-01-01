using UnrealBuildTool;
public class NiteTrial : ModuleRules {
 public NiteTrial(ReadOnlyTargetRules Target) : base(Target) {
  PCHUsage = PCHUsageMode.UseExplicitOrSharedPCHs;
  PrivateDependencyModuleNames.AddRange(new string[]{"Core","CoreUObject","Engine","Json","RenderCore","InputCore","Slate","SlateCore"});
 }
}
