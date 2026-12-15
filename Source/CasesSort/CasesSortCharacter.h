// Copyright Epic Games, Inc. All Rights Reserved.

#pragma once

#include "CoreMinimal.h"
#include "GameFramework/Character.h"
#include "CasesSortCharacter.generated.h"

class UCameraComponent;
class UCaseHolder;
class UInputAction;
class UInputMappingContext;
struct FInputActionValue;

/** First-person player: walks with WASD and looks with the mouse. */
UCLASS()
class CASESSORT_API ACasesSortCharacter : public ACharacter
{
	GENERATED_BODY()

public:
	ACasesSortCharacter();

	virtual void PawnClientRestart() override;
	virtual void SetupPlayerInputComponent(UInputComponent* PlayerInputComponent) override;

private:
	/** Creates the input actions and key mapping in code, so no input assets are needed. */
	void BuildInput();

	void Move(const FInputActionValue& Value);
	void Look(const FInputActionValue& Value);
	/** Left-click: places the held case on the aimed shelf slot, or picks up the aimed case with an empty hand. */
	void Interact();
	void Drop();

	UPROPERTY(VisibleAnywhere)
	TObjectPtr<UCameraComponent> Camera;

	UPROPERTY()
	TObjectPtr<UInputMappingContext> MappingContext;

	UPROPERTY()
	TObjectPtr<UInputAction> MoveAction;

	UPROPERTY()
	TObjectPtr<UInputAction> LookAction;

	UPROPERTY()
	TObjectPtr<UInputAction> InteractAction;

	UPROPERTY()
	TObjectPtr<UInputAction> DropAction;

	UPROPERTY(VisibleAnywhere)
	TObjectPtr<UCaseHolder> CaseHolder;

	/** How far in front of the camera a case can be picked up from, in cm. */
	static constexpr float PickUpRange = 300.0f;
};
