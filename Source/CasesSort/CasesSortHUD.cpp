// Copyright Epic Games, Inc. All Rights Reserved.

#include "CasesSortHUD.h"
#include "Engine/Canvas.h"

void ACasesSortHUD::DrawHUD()
{
	Super::DrawHUD();

	constexpr float DotSize = 4.0f;
	const float X = Canvas->ClipX * 0.5f - DotSize * 0.5f;
	const float Y = Canvas->ClipY * 0.5f - DotSize * 0.5f;
	DrawRect(FLinearColor::White, X, Y, DotSize, DotSize);
}
