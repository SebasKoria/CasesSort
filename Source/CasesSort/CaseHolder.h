// Copyright Epic Games, Inc. All Rights Reserved.

#pragma once

#include "CoreMinimal.h"
#include "Components/ActorComponent.h"
#include "CaseHolder.generated.h"

class ACase;

/** The pile of cases in the player's hand: cases go on top and come off the top, up to MaxCases. */
UCLASS(ClassGroup = (CasesSort), meta = (BlueprintSpawnableComponent))
class CASESSORT_API UCaseHolder : public UActorComponent
{
	GENERATED_BODY()

public:
	/** Puts the case on top of the pile unless the pile is full. Returns true when it was added. */
	bool TryAdd(ACase* Case);

	/** Takes the top case off the pile and returns it, or null if the pile is empty. */
	ACase* TakeTop();

	/** The case on top of the pile, or null if the pile is empty. */
	ACase* GetTop() const;

	/** The case at a height in the pile, counted from the bottom (0), or null if there is none. */
	ACase* GetCase(int32 Index) const;

	/** How many cases are in the pile. */
	int32 Num() const;

	/** True when the pile holds MaxCases cases. */
	bool IsFull() const;

private:
	/** Most cases the hand can carry. Change the default here, or on the character's CaseHolder component. */
	UPROPERTY(EditAnywhere, Category = "CasesSort", meta = (ClampMin = "1"))
	int32 MaxCases = 3;

	/** Bottom of the pile first. */
	UPROPERTY()
	TArray<TObjectPtr<ACase>> Cases;
};
