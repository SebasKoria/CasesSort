// Copyright Epic Games, Inc. All Rights Reserved.

#include "Case.h"
#include "Components/StaticMeshComponent.h"
#include "Components/TextRenderComponent.h"
#include "Engine/StaticMesh.h"
#include "UObject/ConstructorHelpers.h"

ACase::ACase()
{
	static ConstructorHelpers::FObjectFinder<UStaticMesh> CubeMesh(TEXT("/Engine/BasicShapes/Cube.Cube"));

	Mesh = CreateDefaultSubobject<UStaticMeshComponent>(TEXT("Mesh"));
	SetRootComponent(Mesh);
	if (CubeMesh.Succeeded())
	{
		Mesh->SetStaticMesh(CubeMesh.Object);
	}
	Mesh->SetMobility(EComponentMobility::Movable);
	// The engine cube is 100 cm on each side.
	Mesh->SetRelativeScale3D(FVector(SizeCm / 100.0f));
	Mesh->SetSimulatePhysics(true);

	// One text on each side face. The mesh is the cube scaled down, so these offsets are in the cube's own
	// 100 cm units; the text faces along its local X axis, so turning it by 90 degrees steps puts it on each side.
	for (int32 Face = 0; Face < 4; ++Face)
	{
		const FRotator FaceRotation(0.0f, Face * 90.0f, 0.0f);
		UTextRenderComponent* FaceText = CreateDefaultSubobject<UTextRenderComponent>(*FString::Printf(TEXT("FaceText%d"), Face));
		FaceText->SetupAttachment(Mesh);
		FaceText->SetRelativeRotation(FaceRotation);
		FaceText->SetRelativeLocation(FaceRotation.RotateVector(FVector(50.5f, 0.0f, 0.0f)));
		FaceText->SetHorizontalAlignment(EHTA_Center);
		FaceText->SetVerticalAlignment(EVRTA_TextCenter);
		FaceText->SetWorldSize(18.0f);
		FaceTexts.Add(FaceText);
	}
}

void ACase::OnConstruction(const FTransform& Transform)
{
	Super::OnConstruction(Transform);
	SetModelName(ModelName);
}

void ACase::SetModelName(const FText& NewModelName)
{
	ModelName = NewModelName;
	for (UTextRenderComponent* FaceText : FaceTexts)
	{
		FaceText->SetText(ModelName);
	}
}

void ACase::AttachToHand(USceneComponent* Parent, const FVector& RelativeLocation)
{
	Mesh->SetSimulatePhysics(false);
	Mesh->SetCollisionEnabled(ECollisionEnabled::NoCollision);
	AttachToComponent(Parent, FAttachmentTransformRules::SnapToTargetNotIncludingScale);
	SetActorRelativeLocation(RelativeLocation);
}

void ACase::PlaceAt(const FVector& Location, const FRotator& Rotation)
{
	DetachFromActor(FDetachmentTransformRules::KeepWorldTransform);
	SetActorLocationAndRotation(Location, Rotation);
	// Physics stays off so the case holds still; collision comes back so it can be aimed at later.
	Mesh->SetCollisionEnabled(ECollisionEnabled::QueryAndPhysics);
}

void ACase::Release()
{
	DetachFromActor(FDetachmentTransformRules::KeepWorldTransform);
	Mesh->SetCollisionEnabled(ECollisionEnabled::QueryAndPhysics);
	Mesh->SetSimulatePhysics(true);
}
