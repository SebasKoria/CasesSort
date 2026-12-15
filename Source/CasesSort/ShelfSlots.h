// Copyright Epic Games, Inc. All Rights Reserved.

#pragma once

#include "CoreMinimal.h"
#include "Components/ActorComponent.h"
#include "ShelfSlots.generated.h"

class ACase;

/** Occupancy of the case slots in a row on a shelf. No visuals: it only knows which slot holds which case. */
UCLASS(ClassGroup = (CasesSort), meta = (BlueprintSpawnableComponent))
class CASESSORT_API UShelfSlots : public UActorComponent
{
	GENERATED_BODY()

public:
	UShelfSlots();

	/** Length of the shelf row, in cm: every slot is as wide as a case plus a small margin. */
	float GetShelfWidth() const;

	/**
	 * The slot closest to an aimed point on the shelf.
	 * @param OffsetFromCentre Distance of the point from the shelf centre along its length, in cm.
	 */
	int32 NearestSlot(float OffsetFromCentre) const;

	/** How many slots the row has. */
	int32 GetSlotCount() const;

	/** True when the slot exists and holds no case. */
	bool IsSlotEmpty(int32 SlotIndex) const;

	/** The case in the slot, or null if it is empty or doesn't exist. */
	ACase* GetCase(int32 SlotIndex) const;

	/** Puts the case in the slot if it is empty. Returns true when it was placed. */
	bool TryPlace(int32 SlotIndex, ACase* Case);

	/** Empties the slot and returns the case that was in it, or null if it was empty. */
	ACase* TakeOut(int32 SlotIndex);

private:
	static constexpr int32 SlotCount = 7;

	/** Room left around a case inside its slot, in cm. */
	static constexpr float SlotMarginCm = 4.0f;

	UPROPERTY()
	TArray<TObjectPtr<ACase>> Cases;
};
