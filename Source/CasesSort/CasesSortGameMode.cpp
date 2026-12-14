// Copyright Epic Games, Inc. All Rights Reserved.

#include "CasesSortGameMode.h"
#include "CasesSortCharacter.h"
#include "CasesSortHUD.h"

ACasesSortGameMode::ACasesSortGameMode()
{
	DefaultPawnClass = ACasesSortCharacter::StaticClass();
	HUDClass = ACasesSortHUD::StaticClass();
}
