// Copyright Epic Games, Inc. All Rights Reserved.

#include "ShelfSlots.h"
#include "Case.h"

UShelfSlots::UShelfSlots()
{
	Cases.SetNum(SlotCount);
}

float UShelfSlots::GetShelfWidth() const
{
	return SlotCount * (ACase::SizeCm + SlotMarginCm);
}

int32 UShelfSlots::NearestSlot(float OffsetFromCentre) const
{
	const float Width = GetShelfWidth();
	const int32 Index = FMath::FloorToInt((OffsetFromCentre + Width * 0.5f) / (Width / SlotCount));
	return FMath::Clamp(Index, 0, SlotCount - 1);
}

int32 UShelfSlots::GetSlotCount() const
{
	return Cases.Num();
}

bool UShelfSlots::IsSlotEmpty(int32 SlotIndex) const
{
	return Cases.IsValidIndex(SlotIndex) && Cases[SlotIndex] == nullptr;
}

ACase* UShelfSlots::GetCase(int32 SlotIndex) const
{
	return Cases.IsValidIndex(SlotIndex) ? Cases[SlotIndex].Get() : nullptr;
}

bool UShelfSlots::TryPlace(int32 SlotIndex, ACase* Case)
{
	if (!IsSlotEmpty(SlotIndex))
	{
		return false;
	}

	Cases[SlotIndex] = Case;
	return true;
}

ACase* UShelfSlots::TakeOut(int32 SlotIndex)
{
	ACase* TakenOut = GetCase(SlotIndex);
	if (TakenOut)
	{
		Cases[SlotIndex] = nullptr;
	}
	return TakenOut;
}
