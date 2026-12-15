// Copyright Epic Games, Inc. All Rights Reserved.

#include "Misc/AutomationTest.h"
#include "Case.h"
#include "ShelfSlots.h"

#if WITH_DEV_AUTOMATION_TESTS

IMPLEMENT_SIMPLE_AUTOMATION_TEST(FShelfSlotsStartsSevenEmptyTest,
	"CasesSort.ShelfSlots.Starts.SevenEmpty",
	EAutomationTestFlags::EditorContext | EAutomationTestFlags::ClientContext | EAutomationTestFlags::ProductFilter)

bool FShelfSlotsStartsSevenEmptyTest::RunTest(const FString& Parameters)
{
	UShelfSlots* Slots = NewObject<UShelfSlots>(GetTransientPackage());

	TestEqual(TEXT("A shelf row has 7 slots"), Slots->GetSlotCount(), 7);
	for (int32 Index = 0; Index < 7; ++Index)
	{
		TestTrue(*FString::Printf(TEXT("Slot %d starts empty"), Index), Slots->IsSlotEmpty(Index));
	}
	return true;
}

IMPLEMENT_SIMPLE_AUTOMATION_TEST(FShelfSlotsPlaceInEmptySlotTest,
	"CasesSort.ShelfSlots.Place.InEmptySlot",
	EAutomationTestFlags::EditorContext | EAutomationTestFlags::ClientContext | EAutomationTestFlags::ProductFilter)

bool FShelfSlotsPlaceInEmptySlotTest::RunTest(const FString& Parameters)
{
	UShelfSlots* Slots = NewObject<UShelfSlots>(GetTransientPackage());
	ACase* Case = NewObject<ACase>(GetTransientPackage());

	const bool bPlaced = Slots->TryPlace(3, Case);

	TestTrue(TEXT("Placing in an empty slot succeeds"), bPlaced);
	TestFalse(TEXT("Slot 3 is occupied after placing"), Slots->IsSlotEmpty(3));
	TestEqual(TEXT("Slot 3 holds the placed case"), Slots->GetCase(3), Case);
	TestTrue(TEXT("Slot 2 is still empty"), Slots->IsSlotEmpty(2));
	TestTrue(TEXT("Slot 4 is still empty"), Slots->IsSlotEmpty(4));
	return true;
}

IMPLEMENT_SIMPLE_AUTOMATION_TEST(FShelfSlotsPlaceIgnoredWhenOccupiedTest,
	"CasesSort.ShelfSlots.Place.IgnoredWhenOccupied",
	EAutomationTestFlags::EditorContext | EAutomationTestFlags::ClientContext | EAutomationTestFlags::ProductFilter)

bool FShelfSlotsPlaceIgnoredWhenOccupiedTest::RunTest(const FString& Parameters)
{
	UShelfSlots* Slots = NewObject<UShelfSlots>(GetTransientPackage());
	ACase* First = NewObject<ACase>(GetTransientPackage());
	ACase* Second = NewObject<ACase>(GetTransientPackage());

	Slots->TryPlace(3, First);
	const bool bPlacedSecond = Slots->TryPlace(3, Second);

	TestFalse(TEXT("Placing in an occupied slot fails"), bPlacedSecond);
	TestEqual(TEXT("Slot 3 still holds the first case"), Slots->GetCase(3), First);
	return true;
}

IMPLEMENT_SIMPLE_AUTOMATION_TEST(FShelfSlotsTakeOutFreesSlotTest,
	"CasesSort.ShelfSlots.TakeOut.FreesSlot",
	EAutomationTestFlags::EditorContext | EAutomationTestFlags::ClientContext | EAutomationTestFlags::ProductFilter)

bool FShelfSlotsTakeOutFreesSlotTest::RunTest(const FString& Parameters)
{
	UShelfSlots* Slots = NewObject<UShelfSlots>(GetTransientPackage());
	ACase* Case = NewObject<ACase>(GetTransientPackage());

	TestNull(TEXT("Taking out of an empty slot returns nothing"), Slots->TakeOut(3));

	Slots->TryPlace(3, Case);
	ACase* TakenOut = Slots->TakeOut(3);

	TestEqual(TEXT("Take out returns the case that was in the slot"), TakenOut, Case);
	TestTrue(TEXT("Slot 3 is empty again"), Slots->IsSlotEmpty(3));
	TestNull(TEXT("Slot 3 holds no case"), Slots->GetCase(3));
	return true;
}

IMPLEMENT_SIMPLE_AUTOMATION_TEST(FShelfSlotsNearestSlotTest,
	"CasesSort.ShelfSlots.NearestSlot",
	EAutomationTestFlags::EditorContext | EAutomationTestFlags::ClientContext | EAutomationTestFlags::ProductFilter)

bool FShelfSlotsNearestSlotTest::RunTest(const FString& Parameters)
{
	// A case is 30 cm, so a slot is 34 cm and the 7 slots make a 238 cm shelf.
	// Offsets are measured from the shelf centre.
	UShelfSlots* Slots = NewObject<UShelfSlots>(GetTransientPackage());

	TestEqual(TEXT("Shelf is 7 slots of 34 cm"), Slots->GetShelfWidth(), 238.0f);
	TestEqual(TEXT("Centre of the shelf is slot 3"), Slots->NearestSlot(0.0f), 3);
	TestEqual(TEXT("Centre of the first slot is slot 0"), Slots->NearestSlot(-102.0f), 0);
	TestEqual(TEXT("Centre of the last slot is slot 6"), Slots->NearestSlot(102.0f), 6);
	TestEqual(TEXT("Just before the 3/4 boundary is slot 3"), Slots->NearestSlot(16.0f), 3);
	TestEqual(TEXT("Just after the 3/4 boundary is slot 4"), Slots->NearestSlot(18.0f), 4);
	TestEqual(TEXT("Just before the 2/3 boundary is slot 2"), Slots->NearestSlot(-18.0f), 2);
	TestEqual(TEXT("Past the left edge clamps to slot 0"), Slots->NearestSlot(-1000.0f), 0);
	TestEqual(TEXT("Past the right edge clamps to slot 6"), Slots->NearestSlot(1000.0f), 6);
	return true;
}

#endif // WITH_DEV_AUTOMATION_TESTS
