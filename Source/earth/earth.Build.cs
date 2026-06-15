using UnrealBuildTool;

public class earth : ModuleRules
{
	public earth(ReadOnlyTargetRules Target) : base(Target)
	{
		PCHUsage = PCHUsageMode.UseExplicitOrSharedPCHs;

		PublicDependencyModuleNames.AddRange(new[]
		{
			"Core",
			"CoreUObject",
			"Engine",
			"InputCore",
			"Json",
			"RenderCore"
		});

		PrivateDependencyModuleNames.AddRange(new string[] { });
	}
}
