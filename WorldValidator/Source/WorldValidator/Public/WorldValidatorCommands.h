#pragma once

#include "CoreMinimal.h"
#include "Framework/Commands/Commands.h"
#include "WorldValidatorStyle.h"

class FWorldValidatorCommands : public TCommands<FWorldValidatorCommands>
{
public:
	FWorldValidatorCommands()
		: TCommands<FWorldValidatorCommands>(TEXT("WorldValidator"), NSLOCTEXT("Contexts", "WorldValidator", "World Validator Plugin"), NAME_None, FWorldValidatorStyle::GetStyleSetName())
	{
	}

	virtual void RegisterCommands() override;

	TSharedPtr<FUICommandInfo> OpenPluginWindow;
};
