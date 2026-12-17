// Copyright Epic Games, Inc. All Rights Reserved.

#include "Misc/AutomationTest.h"
#include "Case.h"
#include "Shelf.h"

#if WITH_DEV_AUTOMATION_TESTS

IMPLEMENT_SIMPLE_AUTOMATION_TEST(FShelfPlaceTakeOutIgnoresModelTest,
	"CasesSort.Shelf.PlaceTakeOut.IgnoresModel",
	EAutomationTestFlags::EditorContext | EAutomationTestFlags::ClientContext | EAutomationTestFlags::ProductFilter)

bool FShelfPlaceTakeOutIgnoresModelTest::RunTest(const FString& Parameters)
{
	AShelf* Shelf = NewObject<AShelf>(GetTransientPackage());
	Shelf->SetModelName(FText::FromString(TEXT("Model A")));
	ACase* MatchingCase = NewObject<ACase>(GetTransientPackage());
	MatchingCase->SetModelName(FText::FromString(TEXT("Model A")));
	ACase* OtherCase = NewObject<ACase>(GetTransientPackage());
	OtherCase->SetModelName(FText::FromString(TEXT("Model B")));

	// Slot 0 is the leftmost one and slot 6 the rightmost, so aiming far left and far right picks different slots.
	const FVector AimedLeft(-1000.0f, 0.0f, 50.0f);
	const FVector AimedRight(1000.0f, 0.0f, 50.0f);

	TestTrue(TEXT("A case of the shelf's model can be placed"), Shelf->TryPlace(AimedLeft, MatchingCase));
	TestTrue(TEXT("A case of another model can be placed"), Shelf->TryPlace(AimedRight, OtherCase));
	TestEqual(TEXT("The other-model case stands on the shelf"), OtherCase->GetAttachParentActor(), static_cast<AActor*>(Shelf));

	TestTrue(TEXT("The other-model case can be taken out"), Shelf->TryTakeOut(OtherCase));
	TestTrue(TEXT("The matching case can be taken out"), Shelf->TryTakeOut(MatchingCase));
	TestFalse(TEXT("A case already taken out is not on the shelf"), Shelf->TryTakeOut(OtherCase));
	return true;
}

#endif // WITH_DEV_AUTOMATION_TESTS
