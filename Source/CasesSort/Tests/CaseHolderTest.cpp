// Copyright Epic Games, Inc. All Rights Reserved.

#include "Misc/AutomationTest.h"
#include "Case.h"
#include "CaseHolder.h"

#if WITH_DEV_AUTOMATION_TESTS

IMPLEMENT_SIMPLE_AUTOMATION_TEST(FCaseHolderAddPutsCaseOnTopTest,
	"CasesSort.CaseHolder.Add.PutsCaseOnTop",
	EAutomationTestFlags::EditorContext | EAutomationTestFlags::ClientContext | EAutomationTestFlags::ProductFilter)

bool FCaseHolderAddPutsCaseOnTopTest::RunTest(const FString& Parameters)
{
	UCaseHolder* Holder = NewObject<UCaseHolder>(GetTransientPackage());
	ACase* First = NewObject<ACase>(GetTransientPackage());
	ACase* Second = NewObject<ACase>(GetTransientPackage());

	TestEqual(TEXT("Pile starts empty"), Holder->Num(), 0);
	TestNull(TEXT("Empty pile has no top"), Holder->GetTop());

	TestTrue(TEXT("Adding to an empty pile succeeds"), Holder->TryAdd(First));
	TestTrue(TEXT("Adding to a pile of 1 succeeds"), Holder->TryAdd(Second));

	TestEqual(TEXT("Pile holds 2 cases"), Holder->Num(), 2);
	TestEqual(TEXT("Last case added is on top"), Holder->GetTop(), Second);
	TestEqual(TEXT("First case added is at the bottom"), Holder->GetCase(0), First);
	return true;
}

IMPLEMENT_SIMPLE_AUTOMATION_TEST(FCaseHolderAddIgnoredWhenFullTest,
	"CasesSort.CaseHolder.Add.IgnoredWhenFull",
	EAutomationTestFlags::EditorContext | EAutomationTestFlags::ClientContext | EAutomationTestFlags::ProductFilter)

bool FCaseHolderAddIgnoredWhenFullTest::RunTest(const FString& Parameters)
{
	UCaseHolder* Holder = NewObject<UCaseHolder>(GetTransientPackage());
	ACase* Third = nullptr;

	// The story caps the pile at 3 cases.
	for (int32 Added = 0; Added < 3; ++Added)
	{
		Third = NewObject<ACase>(GetTransientPackage());
		TestTrue(TEXT("Adding below the cap succeeds"), Holder->TryAdd(Third));
	}
	TestTrue(TEXT("Pile of 3 is full"), Holder->IsFull());

	ACase* Fourth = NewObject<ACase>(GetTransientPackage());
	TestFalse(TEXT("Adding a 4th case fails"), Holder->TryAdd(Fourth));
	TestEqual(TEXT("Pile still holds 3 cases"), Holder->Num(), 3);
	TestEqual(TEXT("Third case is still on top"), Holder->GetTop(), Third);
	return true;
}

IMPLEMENT_SIMPLE_AUTOMATION_TEST(FCaseHolderTakeTopReturnsLastAddedTest,
	"CasesSort.CaseHolder.TakeTop.ReturnsLastAdded",
	EAutomationTestFlags::EditorContext | EAutomationTestFlags::ClientContext | EAutomationTestFlags::ProductFilter)

bool FCaseHolderTakeTopReturnsLastAddedTest::RunTest(const FString& Parameters)
{
	UCaseHolder* Holder = NewObject<UCaseHolder>(GetTransientPackage());
	ACase* First = NewObject<ACase>(GetTransientPackage());
	ACase* Second = NewObject<ACase>(GetTransientPackage());

	TestNull(TEXT("Taking from an empty pile returns nothing"), Holder->TakeTop());

	Holder->TryAdd(First);
	Holder->TryAdd(Second);

	TestEqual(TEXT("Take returns the last case added"), Holder->TakeTop(), Second);
	TestEqual(TEXT("Pile holds 1 case after taking"), Holder->Num(), 1);
	TestEqual(TEXT("First case is now on top"), Holder->GetTop(), First);
	return true;
}

#endif // WITH_DEV_AUTOMATION_TESTS
