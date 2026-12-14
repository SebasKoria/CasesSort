// Copyright Epic Games, Inc. All Rights Reserved.

#include "CaseHolder.h"
#include "Case.h"

bool UCaseHolder::TryPickUp(ACase* Case)
{
	if (IsHolding())
	{
		return false;
	}

	HeldCase = Case;
	return true;
}

bool UCaseHolder::IsHolding() const
{
	return HeldCase != nullptr;
}

ACase* UCaseHolder::GetHeldCase() const
{
	return HeldCase;
}

ACase* UCaseHolder::Drop()
{
	ACase* Dropped = HeldCase;
	HeldCase = nullptr;
	return Dropped;
}
