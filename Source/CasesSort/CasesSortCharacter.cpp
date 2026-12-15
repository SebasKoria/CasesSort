// Copyright Epic Games, Inc. All Rights Reserved.

#include "CasesSortCharacter.h"
#include "Camera/CameraComponent.h"
#include "Case.h"
#include "CaseHolder.h"
#include "Components/CapsuleComponent.h"
#include "Shelf.h"
#include "EnhancedInputComponent.h"
#include "EnhancedInputSubsystems.h"
#include "Engine/LocalPlayer.h"
#include "InputAction.h"
#include "InputActionValue.h"
#include "InputMappingContext.h"
#include "InputModifiers.h"

ACasesSortCharacter::ACasesSortCharacter()
{
	Camera = CreateDefaultSubobject<UCameraComponent>(TEXT("Camera"));
	Camera->SetupAttachment(GetCapsuleComponent());
	Camera->SetRelativeLocation(FVector(0.0f, 0.0f, 64.0f));
	Camera->bUsePawnControlRotation = true;

	CaseHolder = CreateDefaultSubobject<UCaseHolder>(TEXT("CaseHolder"));
}

void ACasesSortCharacter::BuildInput()
{
	if (MappingContext)
	{
		return;
	}

	MappingContext = NewObject<UInputMappingContext>(this);

	MoveAction = NewObject<UInputAction>(this);
	MoveAction->ValueType = EInputActionValueType::Axis2D;

	LookAction = NewObject<UInputAction>(this);
	LookAction->ValueType = EInputActionValueType::Axis2D;

	// Move value is (X = right, Y = forward). D is already +X; W/S need X and Y swapped.
	auto MapMove = [this](const FKey& Key, bool bSwapAxes, bool bNegate)
	{
		FEnhancedActionKeyMapping& Mapping = MappingContext->MapKey(MoveAction, Key);
		if (bSwapAxes)
		{
			UInputModifierSwizzleAxis* Swizzle = NewObject<UInputModifierSwizzleAxis>(this);
			Swizzle->Order = EInputAxisSwizzle::YXZ;
			Mapping.Modifiers.Add(Swizzle);
		}
		if (bNegate)
		{
			Mapping.Modifiers.Add(NewObject<UInputModifierNegate>(this));
		}
	};
	MapMove(EKeys::W, true, false);
	MapMove(EKeys::S, true, true);
	MapMove(EKeys::D, false, false);
	MapMove(EKeys::A, false, true);

	// Mouse up is +Y, but positive pitch input looks down, so flip Y.
	FEnhancedActionKeyMapping& LookMapping = MappingContext->MapKey(LookAction, EKeys::Mouse2D);
	UInputModifierNegate* FlipY = NewObject<UInputModifierNegate>(this);
	FlipY->bX = false;
	FlipY->bY = true;
	FlipY->bZ = false;
	LookMapping.Modifiers.Add(FlipY);

	InteractAction = NewObject<UInputAction>(this);
	InteractAction->ValueType = EInputActionValueType::Boolean;
	MappingContext->MapKey(InteractAction, EKeys::LeftMouseButton);

	DropAction = NewObject<UInputAction>(this);
	DropAction->ValueType = EInputActionValueType::Boolean;
	MappingContext->MapKey(DropAction, EKeys::RightMouseButton);
}

void ACasesSortCharacter::PawnClientRestart()
{
	BuildInput();
	Super::PawnClientRestart();

	if (const APlayerController* PC = Cast<APlayerController>(GetController()))
	{
		if (UEnhancedInputLocalPlayerSubsystem* Subsystem =
			ULocalPlayer::GetSubsystem<UEnhancedInputLocalPlayerSubsystem>(PC->GetLocalPlayer()))
		{
			Subsystem->AddMappingContext(MappingContext, 0);
		}
	}
}

void ACasesSortCharacter::SetupPlayerInputComponent(UInputComponent* PlayerInputComponent)
{
	Super::SetupPlayerInputComponent(PlayerInputComponent);
	BuildInput();

	if (UEnhancedInputComponent* Input = Cast<UEnhancedInputComponent>(PlayerInputComponent))
	{
		Input->BindAction(MoveAction, ETriggerEvent::Triggered, this, &ACasesSortCharacter::Move);
		Input->BindAction(LookAction, ETriggerEvent::Triggered, this, &ACasesSortCharacter::Look);
		Input->BindAction(InteractAction, ETriggerEvent::Started, this, &ACasesSortCharacter::Interact);
		Input->BindAction(DropAction, ETriggerEvent::Started, this, &ACasesSortCharacter::Drop);
	}
}

void ACasesSortCharacter::Move(const FInputActionValue& Value)
{
	const FVector2D Axis = Value.Get<FVector2D>();
	AddMovementInput(GetActorForwardVector(), Axis.Y);
	AddMovementInput(GetActorRightVector(), Axis.X);
}

void ACasesSortCharacter::Look(const FInputActionValue& Value)
{
	const FVector2D Axis = Value.Get<FVector2D>();
	AddControllerYawInput(Axis.X);
	AddControllerPitchInput(Axis.Y);
}

void ACasesSortCharacter::Interact()
{
	const FVector Start = Camera->GetComponentLocation();
	const FVector End = Start + Camera->GetForwardVector() * PickUpRange;

	FHitResult Hit;
	FCollisionQueryParams Params(SCENE_QUERY_STAT(PickUp), false, this);
	if (!GetWorld()->LineTraceSingleByChannel(Hit, Start, End, ECC_Visibility, Params))
	{
		return;
	}

	if (CaseHolder->IsHolding())
	{
		AShelf* Shelf = Cast<AShelf>(Hit.GetActor());
		if (Shelf && Shelf->TryPlace(Hit.ImpactPoint, CaseHolder->GetHeldCase()))
		{
			CaseHolder->Drop();
		}
		return;
	}

	ACase* Case = Cast<ACase>(Hit.GetActor());
	if (Case && CaseHolder->TryPickUp(Case))
	{
		// A case standing on a shelf is attached to it: free its slot before it goes to the hand.
		if (AShelf* Shelf = Cast<AShelf>(Case->GetAttachParentActor()))
		{
			Shelf->TryTakeOut(Case);
		}
		Case->AttachToHand(Camera, FVector(80.0f, 0.0f, -25.0f));
	}
}

void ACasesSortCharacter::Drop()
{
	if (ACase* Case = CaseHolder->Drop())
	{
		Case->Release();
	}
}
