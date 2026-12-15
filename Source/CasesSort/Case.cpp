// Copyright Epic Games, Inc. All Rights Reserved.

#include "Case.h"
#include "Components/StaticMeshComponent.h"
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
