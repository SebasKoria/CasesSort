// Copyright Epic Games, Inc. All Rights Reserved.

#include "Misc/AutomationTest.h"
#include "Case.h"
#include "CaseHolder.h"

#if WITH_DEV_AUTOMATION_TESTS

IMPLEMENT_SIMPLE_AUTOMATION_TEST(FCaseHolderPickUpWhenEmptyTest,
	"CasesSort.CaseHolder.PickUp.WhenEmpty",
	EAutomationTestFlags::EditorContext | EAutomationTestFlags::ClientContext | EAutomationTestFlags::ProductFilter)

bool FCaseHolderPickUpWhenEmptyTest::RunTest(const FString& Parameters)
{
	UCaseHolder* Holder = NewObject<UCaseHolder>(GetTransientPackage());
	ACase* Case = NewObject<ACase>(GetTransientPackage());

	TestFalse(TEXT("Hand starts empty"), Holder->IsHolding());

	const bool bPickedUp = Holder->TryPickUp(Case);

	TestTrue(TEXT("Picking up with an empty hand succeeds"), bPickedUp);
	TestTrue(TEXT("Holder is holding after pick up"), Holder->IsHolding());
	TestEqual(TEXT("Held case is the one picked up"), Holder->GetHeldCase(), Case);
	return true;
}

IMPLEMENT_SIMPLE_AUTOMATION_TEST(FCaseHolderPickUpIgnoredWhenHoldingTest,
	"CasesSort.CaseHolder.PickUp.IgnoredWhenHolding",
	EAutomationTestFlags::EditorContext | EAutomationTestFlags::ClientContext | EAutomationTestFlags::ProductFilter)

bool FCaseHolderPickUpIgnoredWhenHoldingTest::RunTest(const FString& Parameters)
{
	UCaseHolder* Holder = NewObject<UCaseHolder>(GetTransientPackage());
	ACase* First = NewObject<ACase>(GetTransientPackage());
	ACase* Second = NewObject<ACase>(GetTransientPackage());

	Holder->TryPickUp(First);
	const bool bPickedUpSecond = Holder->TryPickUp(Second);

	TestFalse(TEXT("Picking up a second case while holding one fails"), bPickedUpSecond);
	TestEqual(TEXT("Still holding the first case"), Holder->GetHeldCase(), First);
	return true;
}

IMPLEMENT_SIMPLE_AUTOMATION_TEST(FCaseHolderDropReleasesHeldCaseTest,
	"CasesSort.CaseHolder.Drop.ReleasesHeldCase",
	EAutomationTestFlags::EditorContext | EAutomationTestFlags::ClientContext | EAutomationTestFlags::ProductFilter)

bool FCaseHolderDropReleasesHeldCaseTest::RunTest(const FString& Parameters)
{
	UCaseHolder* Holder = NewObject<UCaseHolder>(GetTransientPackage());
	ACase* Case = NewObject<ACase>(GetTransientPackage());

	TestNull(TEXT("Dropping with an empty hand returns nothing"), Holder->Drop());

	Holder->TryPickUp(Case);
	ACase* Dropped = Holder->Drop();

	TestEqual(TEXT("Drop returns the case that was held"), Dropped, Case);
	TestFalse(TEXT("Hand is empty after dropping"), Holder->IsHolding());
	TestNull(TEXT("No held case after dropping"), Holder->GetHeldCase());
	return true;
}

#endif // WITH_DEV_AUTOMATION_TESTS
