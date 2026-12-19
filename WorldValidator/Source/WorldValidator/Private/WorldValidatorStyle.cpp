#include "WorldValidatorStyle.h"
#include "Styling/SlateStyleRegistry.h"
#include "Framework/Application/SlateApplication.h"
#include "Slate/SlateGameResources.h"
#include "Interfaces/IPluginManager.h"

TSharedPtr<FSlateStyleSet> FWorldValidatorStyle::StyleInstance = nullptr;

void FWorldValidatorStyle::Initialize()
{
	if (!StyleInstance.IsValid())
	{
		StyleInstance = Create();
		FSlateStyleRegistry::RegisterSlateStyle(*StyleInstance);
	}
}

void FWorldValidatorStyle::Shutdown()
{
	FSlateStyleRegistry::UnRegisterSlateStyle(*StyleInstance);
	ensure(StyleInstance.IsUnique());
	StyleInstance.Reset();
}

FName FWorldValidatorStyle::GetStyleSetName()
{
	static FName StyleSetName(TEXT("WorldValidatorStyle"));
	return StyleSetName;
}

const ISlateStyle& FWorldValidatorStyle::Get()
{
	return *StyleInstance;
}

void FWorldValidatorStyle::ReloadTextures()
{
	if (FSlateApplication::IsInitialized())
	{
		FSlateApplication::Get().GetRenderer()->ReloadTextureResources();
	}
}

TSharedRef<FSlateStyleSet> FWorldValidatorStyle::Create()
{
	TSharedRef<FSlateStyleSet> Style = MakeShareable(new FSlateStyleSet("WorldValidatorStyle"));
	Style->SetContentRoot(IPluginManager::Get().FindPlugin("WorldValidator")->GetBaseDir() / TEXT("Resources"));
	return Style;
}
