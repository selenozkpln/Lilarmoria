// Lilarmoria - A seat the player can sit on

#include "Seat.h"
#include "Components/StaticMeshComponent.h"
#include "Components/CapsuleComponent.h"
#include "GameFramework/CharacterMovementComponent.h"
#include "GameFramework/Controller.h"
#include "LilarmoriaBookstoreCharacter.h"

ASeat::ASeat()
{
	// This seat doesn't need to update every frame
	PrimaryActorTick.bCanEverTick = false;

	// The chair model is the root of the actor
	SeatMesh = CreateDefaultSubobject<UStaticMeshComponent>(TEXT("SeatMesh"));
	RootComponent = SeatMesh;

	// The sitting spot, attached to the chair
	SitPoint = CreateDefaultSubobject<USceneComponent>(TEXT("SitPoint"));
	SitPoint->SetupAttachment(SeatMesh);
	SitPoint->SetRelativeLocation(FVector(0.0f, 0.0f, 100.0f));
}

void ASeat::Interact_Implementation(AActor* Interactor)
{
	// Only our player character can sit
	ALilarmoriaBookstoreCharacter* Character = Cast<ALilarmoriaBookstoreCharacter>(Interactor);
	if (!Character)
	{
		return;
	}

	if (SeatedCharacter == nullptr)
	{
		// Seat is empty -> sit down (only if the player isn't already sitting somewhere)
		if (Character->CurrentSeat == nullptr)
		{
			SitDown(Character);
		}
	}
	else if (SeatedCharacter == Character)
	{
		// The same player pressed E again -> stand up
		StandUp();
	}
}

FText ASeat::GetInteractionText_Implementation() const
{
	return SeatedCharacter ? FText::FromString(TEXT("Stand up")) : FText::FromString(TEXT("Sit"));
}

void ASeat::SitDown(ALilarmoriaBookstoreCharacter* Character)
{
	SeatedCharacter = Character;
	Character->CurrentSeat = this;

	// Remember where the player was standing
	StandLocation = Character->GetActorLocation();

	// Stop walking and turn off the body's collision so it doesn't bump into the chair
	Character->GetCharacterMovement()->DisableMovement();
	Character->GetCapsuleComponent()->SetCollisionEnabled(ECollisionEnabled::NoCollision);

	// Move the player onto the seat and face the same way as the seat
	Character->SetActorLocation(SitPoint->GetComponentLocation());
	if (AController* Controller = Character->GetController())
	{
		// Only use the seat's left/right direction (Yaw), so the camera never tilts
		const float SeatYaw = SitPoint->GetComponentRotation().Yaw;
		Controller->SetControlRotation(FRotator(0.0f, SeatYaw, 0.0f));
	}
}

void ASeat::StandUp()
{
	ALilarmoriaBookstoreCharacter* Character = SeatedCharacter;

	// Turn collision back on and put the player back where they stood
	Character->GetCapsuleComponent()->SetCollisionEnabled(ECollisionEnabled::QueryAndPhysics);
	Character->SetActorLocation(StandLocation);
	Character->GetCharacterMovement()->SetMovementMode(MOVE_Walking);

	// Make sure the camera is level again (no sideways tilt)
	if (AController* Controller = Character->GetController())
	{
		const FRotator Current = Controller->GetControlRotation();
		Controller->SetControlRotation(FRotator(Current.Pitch, Current.Yaw, 0.0f));
	}

	// The seat is empty again
	Character->CurrentSeat = nullptr;
	SeatedCharacter = nullptr;
}