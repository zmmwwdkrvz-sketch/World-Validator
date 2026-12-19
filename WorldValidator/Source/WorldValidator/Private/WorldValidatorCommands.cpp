#include "WorldValidatorCommands.h"

#define LOCTEXT_NAMESPACE "FWorldValidatorModule"

void FWorldValidatorCommands::RegisterCommands()
{
	UI_COMMAND(OpenPluginWindow, "World Validator", "Open the World Validator window", EUserInterfaceActionType::Button, FInputChord());
}

#undef LOCTEXT_NAMESPACE
