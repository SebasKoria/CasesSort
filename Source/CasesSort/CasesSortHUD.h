// Copyright Epic Games, Inc. All Rights Reserved.

#pragma once

#include "CoreMinimal.h"
#include "GameFramework/HUD.h"
#include "CasesSortHUD.generated.h"

/** Draws the dot crosshair in the center of the screen. */
UCLASS()
class CASESSORT_API ACasesSortHUD : public AHUD
{
	GENERATED_BODY()

public:
	virtual void DrawHUD() override;
};
