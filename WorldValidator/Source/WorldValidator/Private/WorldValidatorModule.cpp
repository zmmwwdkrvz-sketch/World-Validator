#include "WorldValidatorModule.h"
#include "WorldValidatorStyle.h"
#include "WorldValidatorCommands.h"
#include "LevelEditor.h"
#include "Widgets/Docking/SDockTab.h"
#include "Widgets/Layout/SBox.h"
#include "Widgets/Text/STextBlock.h"
#include "ToolMenus.h"
#include "WorldValidatorWindow.h"

static const FName WorldValidatorTabName("WorldValidator");

#define LOCTEXT_NAMESPACE "FWorldValidatorModule"

void FWorldValidatorModule::StartupModule()
{
	FWorldValidatorStyle::Initialize();
	FWorldValidatorStyle::ReloadTextures();

	FWorldValidatorCommands::Register();

	FGlobalTabmanager::Get()->RegisterNomadTabSpawner(WorldValidatorTabName, FOnSpawnTab::CreateRaw(this, &FWorldValidatorModule::OnSpawnPluginTab))
		.SetDisplayName(LOCTEXT("FWorldValidatorTabTitle", "World Validator"))
		.SetMenuType(ETabSpawnerMenuType::Hidden);

	UToolMenus::RegisterStartupCallback(FSimpleMulticastDelegate::FDelegate::CreateRaw(this, &FWorldValidatorModule::RegisterMenus));
}

void FWorldValidatorModule::ShutdownModule()
{
	UToolMenus::UnRegisterStartupCallback(this);
	UToolMenus::UnregisterOwner(this);
	FWorldValidatorStyle::Shutdown();
	FWorldValidatorCommands::Unregister();
	FGlobalTabmanager::Get()->UnregisterNomadTabSpawner(WorldValidatorTabName);
}

TSharedRef<SDockTab> FWorldValidatorModule::OnSpawnPluginTab(const FSpawnTabArgs& SpawnTabArgs)
{
	return SNew(SDockTab)
		.TabRole(ETabRole::NomadTab)
		[
			SNew(SWorldValidatorWindow)
		];
}

void FWorldValidatorModule::RegisterMenus()
{
	FToolMenuOwnerScoped OwnerScoped(this);

	UToolMenu* Menu = UToolMenus::Get()->ExtendMenu("LevelEditor.MainMenu.Window");
	FToolMenuSection& Section = Menu->FindOrAddSection("WindowLayout");
	Section.AddMenuEntry(
		"OpenWorldValidator",
		LOCTEXT("OpenWindow", "World Validator"),
		LOCTEXT("OpenWindowTooltip", "Open the World Validator window"),
		FSlateIcon(),
		FUIAction(FExecuteAction::CreateLambda([]()
		{
			FGlobalTabmanager::Get()->TryInvokeTab(WorldValidatorTabName);
		}))
	);
}

#undef LOCTEXT_NAMESPACE

IMPLEMENT_MODULE(FWorldValidatorModule, WorldValidator)

