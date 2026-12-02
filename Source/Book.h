// Lilarmoria - A special book the player can open (press E)

#pragma once

#include "CoreMinimal.h"
#include "GameFramework/Actor.h"
#include "Interactable.h"
#include "Book.generated.h"

class UStaticMeshComponent;

UCLASS()
class LILARMORIABOOKSTORE_API ABook : public AActor, public IInteractable
{
	GENERATED_BODY()

public:
	ABook();

	// --- Interactable contract ---
	virtual void Interact_Implementation(AActor* Interactor) override;
	virtual FText GetInteractionText_Implementation() const override;

protected:
	/** The visible book model */
	UPROPERTY(VisibleAnywhere, BlueprintReadOnly, Category = "Book")
	UStaticMeshComponent* BookMesh;

	/** Text shown on screen when looking at the book (editable in the editor) */
	UPROPERTY(EditAnywhere, BlueprintReadOnly, Category = "Book")
	FText PromptText;

	/** True after the player has opened the book */
	UPROPERTY(BlueprintReadOnly, Category = "Book")
	bool bIsOpen = false;

	/** Called when the player opens the book. The magic is built in Blueprint! */
	UFUNCTION(BlueprintImplementableEvent, Category = "Book")
	void OnBookOpened(AActor* Interactor);
};