// Lilarmoria - Entrance door: press E to open, walking in plays the intro cinematic

#pragma once

#include "CoreMinimal.h"
#include "GameFramework/Actor.h"
#include "Interactable.h"
#include "Door.generated.h"

class UStaticMeshComponent;
class UBoxComponent;
class ALevelSequenceActor;

UCLASS()
class LILARMORIABOOKSTORE_API ADoor : public AActor, public IInteractable
{
	GENERATED_BODY()

public:
	ADoor();

	// --- Interactable contract ---
	virtual void Interact_Implementation(AActor* Interactor) override;
	virtual FText GetInteractionText_Implementation() const override;

protected:
	virtual void BeginPlay() override;

	/** Root of the actor (the door pieces are attached to it) */
	UPROPERTY(VisibleAnywhere, BlueprintReadOnly, Category = "Door")
	USceneComponent* DoorRoot;

	/** Door frame (never moves) */
	UPROPERTY(VisibleAnywhere, BlueprintReadOnly, Category = "Door")
	UStaticMeshComponent* FrameMesh;

	/** Big leaf (this one opens) */
	UPROPERTY(VisibleAnywhere, BlueprintReadOnly, Category = "Door")
	UStaticMeshComponent* BigLeaf;

	/** Small leaf (stays closed) */
	UPROPERTY(VisibleAnywhere, BlueprintReadOnly, Category = "Door")
	UStaticMeshComponent* SmallLeaf;

	/** Invisible box inside the shop: walking through it starts the intro */
	UPROPERTY(VisibleAnywhere, BlueprintReadOnly, Category = "Door")
	UBoxComponent* EnterTrigger;

	/** Text shown on screen when looking at the door */
	UPROPERTY(EditAnywhere, BlueprintReadOnly, Category = "Door")
	FText PromptText;

	/** The intro cinematic placed in the level (LS_Intro) */
	UPROPERTY(EditInstanceOnly, Category = "Door")
	ALevelSequenceActor* IntroSequence = nullptr;

	/** True after the player opened the door */
	UPROPERTY(BlueprintReadOnly, Category = "Door")
	bool bIsOpen = false;

	/** True after the player walked in (so the intro only plays once) */
	bool bPlayerEntered = false;

	/** Called when the door is opened. The opening animation is built in Blueprint */
	UFUNCTION(BlueprintImplementableEvent, Category = "Door")
	void OnDoorOpened();

	/** Called when the player walks in. The closing animation is built in Blueprint */
	UFUNCTION(BlueprintImplementableEvent, Category = "Door")
	void OnPlayerEntered();

	/** Runs when something enters the trigger box */
	UFUNCTION()
	void OnTriggerBeginOverlap(UPrimitiveComponent* OverlappedComponent, AActor* OtherActor,
		UPrimitiveComponent* OtherComp, int32 OtherBodyIndex, bool bFromSweep, const FHitResult& SweepResult);
};