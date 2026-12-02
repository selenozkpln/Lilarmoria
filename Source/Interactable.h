// Lilarmoria - Interaction contract (interface)

#pragma once

#include "CoreMinimal.h"
#include "UObject/Interface.h"
#include "Interactable.generated.h"

// Required by Unreal's reflection system (do not modify)
UINTERFACE(MinimalAPI, Blueprintable)
class UInteractable : public UInterface
{
	GENERATED_BODY()
};

// The actual contract: every interactable object will implement these
class LILARMORIABOOKSTORE_API IInteractable
{
	GENERATED_BODY()

public:
	// Called when the player presses E
	UFUNCTION(BlueprintNativeEvent, BlueprintCallable, Category = "Interaction")
	void Interact(AActor* Interactor);

	// Text shown on screen, e.g. "Sit"
	UFUNCTION(BlueprintNativeEvent, BlueprintCallable, Category = "Interaction")
	FText GetInteractionText() const;
};