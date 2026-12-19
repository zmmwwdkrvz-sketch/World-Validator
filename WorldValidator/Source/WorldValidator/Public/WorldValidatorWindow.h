#pragma once

#include "CoreMinimal.h"
#include "Widgets/SCompoundWidget.h"
#include "Widgets/Views/SListView.h"
#include "UObject/WeakObjectPtr.h"

struct FValidationIssue
{
	FString Category;
	FString Description;
	TWeakObjectPtr<AActor> RelatedActor;
	FLinearColor Color;
};

class SWorldValidatorWindow : public SCompoundWidget
{
public:
	SLATE_BEGIN_ARGS(SWorldValidatorWindow) {}
	SLATE_END_ARGS()

	void Construct(const FArguments& InArgs);

private:
	FReply OnRunValidation();
	FReply OnExportReport();
	void OnIssueSelected(TSharedPtr<FValidationIssue> Item, ESelectInfo::Type SelectInfo);
	TSharedRef<ITableRow> OnGenerateRow(TSharedPtr<FValidationIssue> Item, const TSharedRef<STableViewBase>& OwnerTable);

	void RunChecks();
	void CheckMissingMaterials();
	void CheckMissingCollision();
	void CheckPlayerStarts();
	void CheckOverlappingGeometry();
	void CheckScaling();
	void CheckNavigation();

	TArray<TSharedPtr<FValidationIssue>> Issues;
	TSharedPtr<SListView<TSharedPtr<FValidationIssue>>> IssueList;
};

