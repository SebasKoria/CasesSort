// Copyright Epic Games, Inc. All Rights Reserved.

#pragma once

#include "CoreMinimal.h"
#include "Components/ActorComponent.h"
#include "CaseHolder.generated.h"

class ACase;

/** Holds at most one case at a time. */
UCLASS(ClassGroup = (CasesSort), meta = (BlueprintSpawnableComponent))
class CASESSORT_API UCaseHolder : public UActorComponent
{
	GENERATED_BODY()

public:
	/** Takes the case if the hand is empty. Returns true when it was picked up. */
	bool TryPickUp(ACase* Case);

	/** Empties the hand and returns the case that was held, or null if the hand was empty. */
	ACase* Drop();

	bool IsHolding() const;

	ACase* GetHeldCase() const;

private:
	UPROPERTY()
	TObjectPtr<ACase> HeldCase;
};
