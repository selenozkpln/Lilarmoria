// Lilarmoria - A seat the player can sit on (press E to sit / stand up)

#pragma once

#include "CoreMinimal.h"
#include "GameFramework/Actor.h"
#include "Interactable.h"
#include "Seat.generated.h"

class UStaticMeshComponent;
class USceneComponent;
class ALilarmoriaBookstoreCharacter;

UCLASS()
class LILARMORIABOOKSTORE_API ASeat : public AActor, public IInteractable
{
	GENERATED_BODY()

public:
	ASeat();

	// --- Interactable contract ---
	virtual void Interact_Implementation(AActor* Interactor) override;
	virtual FText GetInteractionText_Implementation() const override;

protected:
	/** The visible chair / armchair model */
	UPROPERTY(VisibleAnywhere, BlueprintReadOnly, Category = "Seat")
	UStaticMeshComponent* SeatMesh;

	/** Where the player is placed when sitting (move it in the editor) */
	UPROPERTY(VisibleAnywhere, BlueprintReadOnly, Category = "Seat")
	USceneComponent* SitPoint;

private:
	/** The player currently sitting here (nullptr = seat is empty) */
	UPROPERTY()
	ALilarmoriaBookstoreCharacter* SeatedCharacter = nullptr;

	/** Where the player was standing before sitting down */
	FVector StandLocation;

	void SitDown(ALilarmoriaBookstoreCharacter* Character);
	void StandUp();
};