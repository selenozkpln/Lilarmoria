// Lilarmoria - A special book the player can open

#include "Book.h"
#include "Components/StaticMeshComponent.h"

ABook::ABook()
{
	// The book doesn't need to update every frame
	PrimaryActorTick.bCanEverTick = false;

	// The book model is the root of the actor
	BookMesh = CreateDefaultSubobject<UStaticMeshComponent>(TEXT("BookMesh"));
	RootComponent = BookMesh;

	// The book will slide and float later, so it must be movable
	BookMesh->SetMobility(EComponentMobility::Movable);

	// Default prompt text
	PromptText = FText::FromString(TEXT("Open"));
}

void ABook::Interact_Implementation(AActor* Interactor)
{
	// Only open once
	if (bIsOpen)
	{
		return;
	}
	bIsOpen = true;

	// Let the interaction line pass through the book, so the "Open" prompt disappears
	BookMesh->SetCollisionResponseToChannel(ECC_Visibility, ECR_Ignore);

	// Tell Blueprint: "the book was opened!" (magic, light, sound happen there)
	OnBookOpened(Interactor);
}

FText ABook::GetInteractionText_Implementation() const
{
	return PromptText;
}