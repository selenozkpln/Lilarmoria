// Lilarmoria - Player interaction code
//
// This file contains only the interaction code I added to the player character
// class (ALilarmoriaBookstoreCharacter). The rest of that class comes from the
// Unreal Engine First Person template by Epic Games and is not included here.

// ---------------------------------------------------------------------------
// Added to LilarmoriaBookstoreCharacter.h
// ---------------------------------------------------------------------------

protected:
	/** Interact Input Action (E key) */
	UPROPERTY(EditAnywhere, Category = "Input")
	UInputAction* InteractAction;

	/** How far the player can reach to interact (in cm) */
	UPROPERTY(EditAnywhere, Category = "Interaction")
	float InteractDistance = 250.f;

public:
	/** The seat the player is sitting on right now (nullptr = standing) */
	UPROPERTY(BlueprintReadOnly, Category = "Interaction")
	AActor* CurrentSeat = nullptr;

	/** The interactable object the player is looking at right now (nullptr = nothing) */
	UPROPERTY(BlueprintReadOnly, Category = "Interaction")
	AActor* FocusedActor = nullptr;

	/** Runs every frame */
	virtual void Tick(float DeltaTime) override;

protected:
	/** Handles interact input: interacts with the focused object */
	UFUNCTION(BlueprintCallable, Category = "Input")
	virtual void DoInteract();

	/** Shoots a short line from the camera and returns the interactable object it hits (or nullptr) */
	AActor* FindInteractable() const;


// ---------------------------------------------------------------------------
// Added to LilarmoriaBookstoreCharacter.cpp
// ---------------------------------------------------------------------------

#include "Interactable.h"

// Inside SetupPlayerInputComponent():
//
//     // Interacting (E key)
//     EnhancedInputComponent->BindAction(InteractAction, ETriggerEvent::Started, this, &ALilarmoriaBookstoreCharacter::DoInteract);

AActor* ALilarmoriaBookstoreCharacter::FindInteractable() const
{
	// Line starts at the camera and goes forward in the direction the player is looking
	const FVector Start = FirstPersonCameraComponent->GetComponentLocation();
	const FVector End = Start + GetControlRotation().Vector() * InteractDistance;

	// Ignore the player's own body
	FCollisionQueryParams Params;
	Params.AddIgnoredActor(this);

	FHitResult Hit;
	if (GetWorld()->LineTraceSingleByChannel(Hit, Start, End, ECC_Visibility, Params))
	{
		AActor* HitActor = Hit.GetActor();

		// Only return it if it implements the Interactable interface
		if (HitActor && HitActor->Implements<UInteractable>())
		{
			return HitActor;
		}
	}

	return nullptr;
}

void ALilarmoriaBookstoreCharacter::Tick(float DeltaTime)
{
	Super::Tick(DeltaTime);

	// While sitting, the seat is always the focus (so the prompt says "Stand up").
	// Otherwise, check what the player is looking at.
	FocusedActor = CurrentSeat ? CurrentSeat : FindInteractable();
}

void ALilarmoriaBookstoreCharacter::DoInteract()
{
	// Interact with whatever the player is focused on (if anything)
	if (FocusedActor)
	{
		IInteractable::Execute_Interact(FocusedActor, this);
	}
}
