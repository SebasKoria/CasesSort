// Copyright Epic Games, Inc. All Rights Reserved.

#pragma once

#include "CoreMinimal.h"
#include "GameFramework/Actor.h"
#include "Case.generated.h"

class UStaticMeshComponent;
class UTextRenderComponent;

/** A phone case lying in the shop. Placeholder look: a small cube from the engine's basic shapes. */
UCLASS()
class CASESSORT_API ACase : public AActor
{
	GENERATED_BODY()

public:
	/** Edge length of the placeholder cube, in cm. */
	static constexpr float SizeCm = 30.0f;

	ACase();

	virtual void OnConstruction(const FTransform& Transform) override;

	UStaticMeshComponent* GetMesh() const { return Mesh; }

	const FText& GetModelName() const { return ModelName; }

	/** Sets the phone model this case is for and shows it on every text face. */
	void SetModelName(const FText& NewModelName);

	/** The text components on the case's faces, all showing the model name. */
	const TArray<TObjectPtr<UTextRenderComponent>>& GetFaceTexts() const { return FaceTexts; }

	/** Stops physics and floats the case at an offset from the given component (e.g. the camera). */
	void AttachToHand(USceneComponent* Parent, const FVector& RelativeLocation);

	/** Detaches from the hand and lets physics drop the case where it is. */
	void Release();

	/** Detaches from the hand and leaves the case standing still at the given place, e.g. in a shelf slot. */
	void PlaceAt(const FVector& Location, const FRotator& Rotation);

private:
	UPROPERTY(VisibleAnywhere)
	TObjectPtr<UStaticMeshComponent> Mesh;

	/** Placeholder phone model name, set on each case placed in the shop. */
	UPROPERTY(EditAnywhere)
	FText ModelName;

	UPROPERTY(VisibleAnywhere)
	TArray<TObjectPtr<UTextRenderComponent>> FaceTexts;
};
