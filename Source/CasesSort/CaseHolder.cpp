// Copyright Epic Games, Inc. All Rights Reserved.

#include "CaseHolder.h"
#include "Case.h"

bool UCaseHolder::TryAdd(ACase* Case)
{
	if (IsFull())
	{
		return false;
	}

	Cases.Add(Case);
	return true;
}

ACase* UCaseHolder::TakeTop()
{
	return Cases.IsEmpty() ? nullptr : Cases.Pop().Get();
}

ACase* UCaseHolder::GetTop() const
{
	return Cases.IsEmpty() ? nullptr : Cases.Last().Get();
}

ACase* UCaseHolder::GetCase(int32 Index) const
{
	return Cases.IsValidIndex(Index) ? Cases[Index].Get() : nullptr;
}

int32 UCaseHolder::Num() const
{
	return Cases.Num();
}

bool UCaseHolder::IsFull() const
{
	return Cases.Num() >= MaxCases;
}
