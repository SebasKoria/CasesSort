// Copyright Epic Games, Inc. All Rights Reserved.

#pragma once

#include "CoreMinimal.h"
#include "GameFramework/Actor.h"
#include "Case.generated.h"

class UStaticMeshComponent;

/** A phone case lying in the shop. Placeholder look: a small cube from the engine's basic shapes. */
UCLASS()
class CASESSORT_API ACase : public AActor
{
	GENERATED_BODY()

public:
	ACase();

	UStaticMeshComponent* GetMesh() const { return Mesh; }

	/** Stops physics and floats the case at an offset from the given component (e.g. the camera). */
	void AttachToHand(USceneComponent* Parent, const FVector& RelativeLocation);

	/** Detaches from the hand and lets physics drop the case where it is. */
	void Release();

private:
	UPROPERTY(VisibleAnywhere)
	TObjectPtr<UStaticMeshComponent> Mesh;
};
