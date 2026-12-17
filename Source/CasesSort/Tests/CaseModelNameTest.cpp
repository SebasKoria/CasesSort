// Copyright Epic Games, Inc. All Rights Reserved.

#include "Misc/AutomationTest.h"
#include "Case.h"
#include "Components/TextRenderComponent.h"

#if WITH_DEV_AUTOMATION_TESTS

IMPLEMENT_SIMPLE_AUTOMATION_TEST(FCaseModelNameShowsOnFacesTest,
	"CasesSort.Case.ModelName.ShowsOnFaces",
	EAutomationTestFlags::EditorContext | EAutomationTestFlags::ClientContext | EAutomationTestFlags::ProductFilter)

bool FCaseModelNameShowsOnFacesTest::RunTest(const FString& Parameters)
{
	ACase* Case = NewObject<ACase>(GetTransientPackage());

	Case->SetModelName(FText::FromString(TEXT("Model B")));

	TestEqual(TEXT("The case keeps its model name"), Case->GetModelName().ToString(), FString(TEXT("Model B")));
	TestEqual(TEXT("The case has 4 text faces"), Case->GetFaceTexts().Num(), 4);
	for (int32 Index = 0; Index < Case->GetFaceTexts().Num(); ++Index)
	{
		TestEqual(*FString::Printf(TEXT("Face %d shows the model name"), Index),
			Case->GetFaceTexts()[Index]->Text.ToString(), FString(TEXT("Model B")));
	}
	return true;
}

#endif // WITH_DEV_AUTOMATION_TESTS
