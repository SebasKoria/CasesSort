// Copyright Epic Games, Inc. All Rights Reserved.

#pragma once

#include "CoreMinimal.h"
#include "GameFramework/GameModeBase.h"
#include "CasesSortGameMode.generated.h"

/** Spawns the first-person player and shows the crosshair HUD. */
UCLASS()
class CASESSORT_API ACasesSortGameMode : public AGameModeBase
{
	GENERATED_BODY()

public:
	ACasesSortGameMode();
};
