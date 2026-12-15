// Copyright Epic Games, Inc. All Rights Reserved.

#pragma once

#include "CoreMinimal.h"
#include "GameFramework/Actor.h"
#include "Shelf.generated.h"

class ACase;
class UShelfSlots;
class UStaticMeshComponent;

/**
 * A shelf with one row of case slots on top. Placeholder look: a single box from the engine's basic shapes.
 * The actor origin sits on the floor at the centre of the shelf; the length runs along the actor's X axis.
 */
UCLASS()
class CASESSORT_API AShelf : public AActor
{
	GENERATED_BODY()

public:
	AShelf();

	/**
	 * Puts the case in the slot nearest to the aimed point, if that slot is empty.
	 * Returns true when the case was placed (and now stands still on the shelf).
	 */
	bool TryPlace(const FVector& AimedPoint, ACase* Case);

	/** Empties the slot holding this case. Returns true when the case was on this shelf. */
	bool TryTakeOut(ACase* Case);

private:
	/** Front-to-back size of the box, in cm. */
	static constexpr float DepthCm = 50.0f;

	/** Floor-to-top size of the box, in cm. */
	static constexpr float HeightCm = 50.0f;

	UPROPERTY(VisibleAnywhere)
	TObjectPtr<UStaticMeshComponent> Mesh;

	UPROPERTY(VisibleAnywhere)
	TObjectPtr<UShelfSlots> Slots;
};
