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
	/** Left-click: puts the aimed case on top of the pile, or places the top case on the aimed shelf slot. */
	void Interact();
	/** Right-click: drops the top case of the pile. */
	void Drop();
	/** Floats the cases in hand one on top of another at the right side of the screen. */
	void LayOutPile();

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
