// Copyright Epic Games, Inc. All Rights Reserved.

#include "Shelf.h"
#include "Case.h"
#include "Components/StaticMeshComponent.h"
#include "Components/TextRenderComponent.h"
#include "Engine/StaticMesh.h"
#include "ShelfSlots.h"
#include "UObject/ConstructorHelpers.h"

AShelf::AShelf()
{
	static ConstructorHelpers::FObjectFinder<UStaticMesh> CubeMesh(TEXT("/Engine/BasicShapes/Cube.Cube"));

	USceneComponent* Root = CreateDefaultSubobject<USceneComponent>(TEXT("Root"));
	SetRootComponent(Root);

	Mesh = CreateDefaultSubobject<UStaticMeshComponent>(TEXT("Mesh"));
	Mesh->SetupAttachment(Root);
	if (CubeMesh.Succeeded())
	{
		Mesh->SetStaticMesh(CubeMesh.Object);
	}

	Slots = CreateDefaultSubobject<UShelfSlots>(TEXT("Slots"));

	// The engine cube is 100 cm on each side and centred on its origin, so lift it by half its height
	// to make the actor origin sit on the floor.
	Mesh->SetRelativeScale3D(FVector(Slots->GetShelfWidth() / 100.0f, DepthCm / 100.0f, HeightCm / 100.0f));
	Mesh->SetRelativeLocation(FVector(0.0f, 0.0f, HeightCm * 0.5f));

	// Attached to the root, not the mesh, so the box's uneven scale doesn't stretch the letters. The text faces
	// along its local X axis, so a 90 degree turn puts it on the +Y face of the box.
	FrontText = CreateDefaultSubobject<UTextRenderComponent>(TEXT("FrontText"));
	FrontText->SetupAttachment(Root);
	FrontText->SetRelativeRotation(FRotator(0.0f, 90.0f, 0.0f));
	FrontText->SetRelativeLocation(FVector(0.0f, DepthCm * 0.5f + 0.5f, HeightCm * 0.5f));
	FrontText->SetHorizontalAlignment(EHTA_Center);
	FrontText->SetVerticalAlignment(EVRTA_TextCenter);
	FrontText->SetWorldSize(20.0f);
}

void AShelf::OnConstruction(const FTransform& Transform)
{
	Super::OnConstruction(Transform);
	SetModelName(ModelName);
}

void AShelf::SetModelName(const FText& NewModelName)
{
	ModelName = NewModelName;
	FrontText->SetText(ModelName);
}

bool AShelf::TryPlace(const FVector& AimedPoint, ACase* Case)
{
	const FTransform ShelfTransform = GetActorTransform();
	const int32 SlotIndex = Slots->NearestSlot(ShelfTransform.InverseTransformPosition(AimedPoint).X);
	if (!Slots->TryPlace(SlotIndex, Case))
	{
		return false;
	}

	const float Width = Slots->GetShelfWidth();
	const float SlotX = (SlotIndex + 0.5f) * (Width / Slots->GetSlotCount()) - Width * 0.5f;
	const FVector SlotCentre(SlotX, 0.0f, HeightCm + ACase::SizeCm * 0.5f);
	Case->PlaceAt(ShelfTransform.TransformPosition(SlotCentre), GetActorRotation());
	// Attached to the shelf, so a case that is aimed at later can tell which shelf it stands on.
	Case->AttachToActor(this, FAttachmentTransformRules::KeepWorldTransform);
	return true;
}

bool AShelf::TryTakeOut(ACase* Case)
{
	for (int32 SlotIndex = 0; SlotIndex < Slots->GetSlotCount(); ++SlotIndex)
	{
		if (Slots->GetCase(SlotIndex) == Case)
		{
			Slots->TakeOut(SlotIndex);
			return true;
		}
	}
	return false;
}
