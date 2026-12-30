// Lilarmoria - Entrance door

#include "Door.h"
#include "Components/StaticMeshComponent.h"
#include "Components/BoxComponent.h"
#include "LevelSequenceActor.h"
#include "LevelSequencePlayer.h"
#include "LilarmoriaBookstoreCharacter.h"

ADoor::ADoor()
{
	PrimaryActorTick.bCanEverTick = false;

	DoorRoot = CreateDefaultSubobject<USceneComponent>(TEXT("DoorRoot"));
	RootComponent = DoorRoot;

	FrameMesh = CreateDefaultSubobject<UStaticMeshComponent>(TEXT("FrameMesh"));
	FrameMesh->SetupAttachment(DoorRoot);

	BigLeaf = CreateDefaultSubobject<UStaticMeshComponent>(TEXT("BigLeaf"));
	BigLeaf->SetupAttachment(DoorRoot);
	BigLeaf->SetMobility(EComponentMobility::Movable);

	SmallLeaf = CreateDefaultSubobject<UStaticMeshComponent>(TEXT("SmallLeaf"));
	SmallLeaf->SetupAttachment(DoorRoot);

	// Trigger box: detects the player, but never blocks anything or the interaction line
	EnterTrigger = CreateDefaultSubobject<UBoxComponent>(TEXT("EnterTrigger"));
	EnterTrigger->SetupAttachment(DoorRoot);
	EnterTrigger->SetBoxExtent(FVector(50.0f, 100.0f, 100.0f));
	EnterTrigger->SetCollisionProfileName(TEXT("Trigger"));
	EnterTrigger->SetCollisionResponseToChannel(ECC_Visibility, ECR_Ignore);

	PromptText = FText::FromString(TEXT("Open"));
}

void ADoor::BeginPlay()
{
	Super::BeginPlay();

	// "When something enters the box, call OnTriggerBeginOverlap"
	EnterTrigger->OnComponentBeginOverlap.AddDynamic(this, &ADoor::OnTriggerBeginOverlap);
}

void ADoor::Interact_Implementation(AActor* Interactor)
{
	// Only open once
	if (bIsOpen)
	{
		return;
	}
	bIsOpen = true;

	// Let the interaction line pass through the door, so the "Open" prompt disappears
	FrameMesh->SetCollisionResponseToChannel(ECC_Visibility, ECR_Ignore);
	BigLeaf->SetCollisionResponseToChannel(ECC_Visibility, ECR_Ignore);
	SmallLeaf->SetCollisionResponseToChannel(ECC_Visibility, ECR_Ignore);

	// Tell Blueprint: "open the door!"
	OnDoorOpened();
}

FText ADoor::GetInteractionText_Implementation() const
{
	return PromptText;
}

void ADoor::OnTriggerBeginOverlap(UPrimitiveComponent* OverlappedComponent, AActor* OtherActor,
	UPrimitiveComponent* OtherComp, int32 OtherBodyIndex, bool bFromSweep, const FHitResult& SweepResult)
{
	// Only react once, only after the door is open, and only to our player
	if (!bIsOpen || bPlayerEntered)
	{
		return;
	}
	if (!Cast<ALilarmoriaBookstoreCharacter>(OtherActor))
	{
		return;
	}
	bPlayerEntered = true;

	// Tell Blueprint: "close the door behind the player!"
	OnPlayerEntered();

	// Play the intro cinematic
	if (IntroSequence && IntroSequence->GetSequencePlayer())
	{
		IntroSequence->GetSequencePlayer()->Play();
	}
}