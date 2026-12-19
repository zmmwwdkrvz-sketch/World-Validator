using UnrealBuildTool;

public class WorldValidator : ModuleRules
{
	public WorldValidator(ReadOnlyTargetRules Target) : base(Target)
	{
		PCHUsage = PCHUsageMode.UseExplicitOrSharedPCHs;

		PublicDependencyModuleNames.AddRange(new string[]
		{
			"Core",
			"CoreUObject",
			"Engine",
			"UnrealEd",
			"Slate",
			"SlateCore",
			"EditorStyle",
			"ToolMenus",
			"DesktopPlatform"
		});

		PrivateDependencyModuleNames.AddRange(new string[]
		{
			"Projects",
			"InputCore",
			"LevelEditor",
			"SceneOutliner",
			"ContentBrowser",
			"NavigationSystem"
		});
	}
}

