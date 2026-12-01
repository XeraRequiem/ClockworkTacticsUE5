using UnrealBuildTool;
using System.IO;

public class ClockworkTactics : ModuleRules
{
	 public ClockworkTactics(ReadOnlyTargetRules Target) : base(Target)
	 {
		  PCHUsage = PCHUsageMode.UseExplicitOrSharedPCHs;

		  PublicDependencyModuleNames.AddRange(new string[] {
				"Core",
				"CoreUObject",
				"Engine",
				"EnhancedInput",
				"InputCore",
				"Json",
				"JsonUtilities",
				"UMG"
		  });

		  PrivateDependencyModuleNames.AddRange(new string[] {
				"HexLibrary",
				"OnlineSubsystem"
		  });
	 }
}
