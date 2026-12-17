// Copyright Epic Games, Inc. All Rights Reserved.

#include "Misc/AutomationTest.h"
#include "Shelf.h"
#include "Components/TextRenderComponent.h"

#if WITH_DEV_AUTOMATION_TESTS

IMPLEMENT_SIMPLE_AUTOMATION_TEST(FShelfModelNameShowsOnFrontTest,
	"CasesSort.Shelf.ModelName.ShowsOnFront",
	EAutomationTestFlags::EditorContext | EAutomationTestFlags::ClientContext | EAutomationTestFlags::ProductFilter)

bool FShelfModelNameShowsOnFrontTest::RunTest(const FString& Parameters)
{
	AShelf* Shelf = NewObject<AShelf>(GetTransientPackage());

	Shelf->SetModelName(FText::FromString(TEXT("Model C")));

	TestEqual(TEXT("The shelf keeps its model name"), Shelf->GetModelName().ToString(), FString(TEXT("Model C")));
	if (!TestNotNull(TEXT("The shelf has a text on its front"), Shelf->GetFrontText()))
	{
		return false;
	}
	TestEqual(TEXT("The front text shows the model name"), Shelf->GetFrontText()->Text.ToString(), FString(TEXT("Model C")));
	return true;
}

#endif // WITH_DEV_AUTOMATION_TESTS
