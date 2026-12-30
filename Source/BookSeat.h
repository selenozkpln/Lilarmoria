#pragma once

#include "CoreMinimal.h"
#include "Seat.h"
#include "BookSeat.generated.h"

class ALevelSequenceActor;

// A seat in the book world: the player starts here, cannot stand up,
// and pressing E closes the book and returns to the bookstore.
UCLASS()
class LILARMORIABOOKSTORE_API ABookSeat : public ASeat
{
	GENERATED_BODY()

public:
	virtual void Interact_Implementation(AActor* Interactor) override;
	virtual FText GetInteractionText_Implementation() const override;

protected:
	virtual void BeginPlay() override;

	// Optional cinematic that plays before the player is seated
	UPROPERTY(EditInstanceOnly, Category = "Book World")
	ALevelSequenceActor* IntroSequence = nullptr;

	// The bookstore level to go back to
	UPROPERTY(EditAnywhere, Category = "Book World")
	TSoftObjectPtr<UWorld> ReturnLevel;

	// How far the player can turn left while seated (degrees)
	UPROPERTY(EditAnywhere, Category = "Book World")
	float YawLimitLeft = 70.f;

	// How far the player can turn right while seated (degrees)
	UPROPERTY(EditAnywhere, Category = "Book World")
	float YawLimitRight = 40.f;

	// How far the player can look down/up while seated (degrees)
	UPROPERTY(EditAnywhere, Category = "Book World")
	float PitchMin = -30.f;

	UPROPERTY(EditAnywhere, Category = "Book World")
	float PitchMax = 25.f;

	// Fade duration in seconds
	UPROPERTY(EditAnywhere, Category = "Book World")
	float FadeTime = 2.f;

	UFUNCTION()
	void SeatPlayer();

	void ReturnToBookstore();

	bool bClosing = false;
	FTimerHandle TimerHandle;
};