#include "WorldValidatorWindow.h"
#include "Editor.h"
#include "EngineUtils.h"
#include "Components/StaticMeshComponent.h"
#include "GameFramework/PlayerStart.h"
#include "NavigationSystem.h"
#include "Widgets/Input/SButton.h"
#include "Widgets/Text/STextBlock.h"
#include "DesktopPlatformModule.h"
#include "Misc/FileHelper.h"
#include "Framework/Application/SlateApplication.h"

void SWorldValidatorWindow::Construct(const FArguments& InArgs)
{
	ChildSlot
	[
		SNew(SVerticalBox)
		+ SVerticalBox::Slot()
		.AutoHeight()
		.Padding(5)
		[
			SNew(SHorizontalBox)
			+ SHorizontalBox::Slot()
			.AutoWidth()
			[
				SNew(SButton)
				.Text(FText::FromString("Run Validation"))
				.OnClicked(this, &SWorldValidatorWindow::OnRunValidation)
			]
			+ SHorizontalBox::Slot()
			.AutoWidth()
			.Padding(5, 0)
			[
				SNew(SButton)
				.Text(FText::FromString("Export Report"))
				.OnClicked(this, &SWorldValidatorWindow::OnExportReport)
			]
		]
		+ SVerticalBox::Slot()
		.FillHeight(1.0f)
		[
			SAssignNew(IssueList, SListView<TSharedPtr<FValidationIssue>>)
			.ListItemsSource(&Issues)
			.OnGenerateRow(this, &SWorldValidatorWindow::OnGenerateRow)
			.OnSelectionChanged(this, &SWorldValidatorWindow::OnIssueSelected)
			.SelectionMode(ESelectionMode::Single)
		]
	];
}

FReply SWorldValidatorWindow::OnRunValidation()
{
	Issues.Empty();
	RunChecks();
	IssueList->RequestListRefresh();
	return FReply::Handled();
}

void SWorldValidatorWindow::RunChecks()
{
	CheckMissingMaterials();
	CheckMissingCollision();
	CheckPlayerStarts();
	CheckOverlappingGeometry();
	CheckScaling();
	CheckNavigation();
}

void SWorldValidatorWindow::CheckMissingMaterials()
{
	UWorld* World = GEditor->GetEditorWorldContext().World();
	if (!World) return;

	for (TActorIterator<AActor> It(World); It; ++It)
	{
		AActor* Actor = *It;
		TArray<UStaticMeshComponent*> Comps;
		Actor->GetComponents(Comps);
		for (UStaticMeshComponent* Comp : Comps)
		{
			if (Comp && Comp->GetStaticMesh() && Comp->GetMaterial(0) == nullptr)
			{
				TSharedPtr<FValidationIssue> Issue = MakeShareable(new FValidationIssue);
				Issue->Category = "Materials";
				Issue->Description = FString::Printf(TEXT("%s has missing material on static mesh"), *Actor->GetName());
				Issue->RelatedActor = Actor;
				Issue->Color = FLinearColor::Red;
				Issues.Add(Issue);
			}
		}
	}
}

void SWorldValidatorWindow::CheckMissingCollision()
{
	UWorld* World = GEditor->GetEditorWorldContext().World();
	if (!World) return;

	for (TActorIterator<AActor> It(World); It; ++It)
	{
		AActor* Actor = *It;
		TArray<UStaticMeshComponent*> Comps;
		Actor->GetComponents(Comps);
		for (UStaticMeshComponent* Comp : Comps)
		{
			if (Comp && Comp->GetStaticMesh() && !Comp->GetStaticMesh()->GetBodySetup())
			{
				TSharedPtr<FValidationIssue> Issue = MakeShareable(new FValidationIssue);
				Issue->Category = "Collision";
				Issue->Description = FString::Printf(TEXT("%s static mesh has no collision"), *Actor->GetName());
				Issue->RelatedActor = Actor;
				Issue->Color = FLinearColor::Yellow;
				Issues.Add(Issue);
			}
		}
	}
}

void SWorldValidatorWindow::CheckPlayerStarts()
{
	UWorld* World = GEditor->GetEditorWorldContext().World();
	if (!World) return;

	int32 StartCount = 0;
	for (TActorIterator<APlayerStart> It(World); It; ++It)
	{
		StartCount++;
		if (It->GetActorLocation().Z < -10000.f || It->GetActorLocation().Z > 100000.f)
		{
			TSharedPtr<FValidationIssue> Issue = MakeShareable(new FValidationIssue);
			Issue->Category = "Player Start";
			Issue->Description = FString::Printf(TEXT("PlayerStart %s has extreme Z height"), *It->GetName());
			Issue->RelatedActor = *It;
			Issue->Color = FLinearColor::Orange;
			Issues.Add(Issue);
		}
	}
	if (StartCount == 0)
	{
		TSharedPtr<FValidationIssue> Issue = MakeShareable(new FValidationIssue);
		Issue->Category = "Player Start";
		Issue->Description = TEXT("No PlayerStart found in level");
		Issue->RelatedActor = nullptr;
		Issue->Color = FLinearColor::Red;
		Issues.Add(Issue);
	}
}

void SWorldValidatorWindow::CheckOverlappingGeometry()
{
	// Simplified bounds overlap check (production version would use more precise tests)
	UWorld* World = GEditor->GetEditorWorldContext().World();
	if (!World) return;

	TArray<AActor*> Actors;
	for (TActorIterator<AActor> It(World); It; ++It)
	{
		if (It->GetComponentsByClass(UStaticMeshComponent::StaticClass()).Num() > 0)
		{
			Actors.Add(*It);
		}
	}

	for (int32 i = 0; i < Actors.Num(); ++i)
	{
		for (int32 j = i + 1; j < Actors.Num(); ++j)
		{
			FBox BoundsA = Actors[i]->GetComponentsBoundingBox();
			FBox BoundsB = Actors[j]->GetComponentsBoundingBox();
			if (BoundsA.Intersect(BoundsB) && BoundsA.GetVolume() > 0 && BoundsB.GetVolume() > 0)
			{
				float OverlapVol = (BoundsA.Overlap(BoundsB)).GetVolume();
				if (OverlapVol > 100.f) // threshold for "tight" overlap
				{
					TSharedPtr<FValidationIssue> Issue = MakeShareable(new FValidationIssue);
					Issue->Category = "Overlap";
					Issue->Description = FString::Printf(TEXT("%s overlaps %s"), *Actors[i]->GetName(), *Actors[j]->GetName());
					Issue->RelatedActor = Actors[i];
					Issue->Color = FLinearColor::Yellow;
					Issues.Add(Issue);
					break;
				}
			}
		}
	}
}

void SWorldValidatorWindow::CheckScaling()
{
	UWorld* World = GEditor->GetEditorWorldContext().World();
	if (!World) return;

	for (TActorIterator<AActor> It(World); It; ++It)
	{
		FVector Scale = It->GetActorScale3D();
		if (Scale.GetAbsMax() > 100.f || Scale.GetAbsMin() < 0.01f)
		{
			TSharedPtr<FValidationIssue> Issue = MakeShareable(new FValidationIssue);
			Issue->Category = "Scale";
			Issue->Description = FString::Printf(TEXT("%s has extreme scale: %s"), *It->GetName(), *Scale.ToString());
			Issue->RelatedActor = *It;
			Issue->Color = FLinearColor::Orange;
			Issues.Add(Issue);
		}
	}
}

void SWorldValidatorWindow::CheckNavigation()
{
	UWorld* World = GEditor->GetEditorWorldContext().World();
	if (!World) return;

	UNavigationSystemV1* NavSys = FNavigationSystem::GetCurrent<UNavigationSystemV1>(World);
	if (!NavSys)
	{
		TSharedPtr<FValidationIssue> Issue = MakeShareable(new FValidationIssue);
		Issue->Category = "Navigation";
		Issue->Description = TEXT("No Navigation System present");
		Issue->RelatedActor = nullptr;
		Issue->Color = FLinearColor::Yellow;
		Issues.Add(Issue);
	}
	// Additional NavMeshBoundsVolume check could be added
}

void SWorldValidatorWindow::OnIssueSelected(TSharedPtr<FValidationIssue> Item, ESelectInfo::Type SelectInfo)
{
	if (Item.IsValid() && Item->RelatedActor.IsValid() && GEditor)
	{
		AActor* Actor = Item->RelatedActor.Get();
		GEditor->SelectNone(false, true);
		GEditor->SelectActor(Actor, true, true);
		GEditor->MoveViewportCamerasToActor(*Actor, false);
	}
}

TSharedRef<ITableRow> SWorldValidatorWindow::OnGenerateRow(TSharedPtr<FValidationIssue> Item, const TSharedRef<STableViewBase>& OwnerTable)
{
	return SNew(STableRow<TSharedPtr<FValidationIssue>>, OwnerTable)
		[
			SNew(SHorizontalBox)
			+ SHorizontalBox::Slot()
			.AutoWidth()
			.Padding(5)
			[
				SNew(STextBlock)
				.Text(FText::FromString(Item->Category))
				.ColorAndOpacity(Item->Color)
			]
			+ SHorizontalBox::Slot()
			.FillWidth(1.0f)
			[
				SNew(STextBlock)
				.Text(FText::FromString(Item->Description))
			]
		];
}

FReply SWorldValidatorWindow::OnExportReport()
{
	IDesktopPlatform* DesktopPlatform = FDesktopPlatformModule::Get();
	if (DesktopPlatform)
	{
		TArray<FString> OutFiles;
		if (DesktopPlatform->SaveFileDialog(nullptr, TEXT("Export Validation Report"), TEXT(""), TEXT("validation_report.txt"), TEXT("Text Files (*.txt)|*.txt"), 0, OutFiles))
		{
			if (OutFiles.Num() > 0)
			{
				FString Report;
				for (const auto& Issue : Issues)
				{
					Report += FString::Printf(TEXT("[%s] %s\n"), *Issue->Category, *Issue->Description);
				}
				FFileHelper::SaveStringToFile(Report, *OutFiles[0]);
			}
		}
	}
	return FReply::Handled();
}
