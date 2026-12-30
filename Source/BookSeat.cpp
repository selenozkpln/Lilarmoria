#include "BookSeat.h"
#include "LilarmoriaBookstoreCharacter.h"
#include "Kismet/GameplayStatics.h"
#include "Camera/PlayerCameraManager.h"
#include "LevelSequenceActor.h"
#include "LevelSequencePlayer.h"
#include "TimerManager.h"
#include "Blueprint/WidgetLayoutLibrary.h"
#include "Blueprint/WidgetBlueprintLibrary.h"
#include "Blueprint/UserWidget.h"

void ABookSeat::BeginPlay()
{
	Super::BeginPlay();

	// Start fully black so the world can finish loading behind it
	if (APlayerCameraManager* Cam = UGameplayStatics::GetPlayerCameraManager(this, 0))
	{
		Cam->SetManualCameraFade(1.f, FLinearColor::Black, false);
	}

	// After a short wait, fade in and start the scene
	const float LoadingHoldTime = 10.f;
	FTimerHandle StartHandle;
	GetWorldTimerManager().SetTimer(StartHandle, FTimerDelegate::CreateWeakLambda(this, [this]()
		{
			if (APlayerCameraManager* Cam = UGameplayStatics::GetPlayerCameraManager(this, 0))
			{
				Cam->StartCameraFade(1.f, 0.f, FadeTime, FLinearColor::Black, false, false);
			}

			// Play the cinematic first if there is one, then seat the player
			if (IntroSequence && IntroSequence->GetSequencePlayer())
			{
				IntroSequence->GetSequencePlayer()->OnFinished.AddDynamic(this, &ABookSeat::SeatPlayer);
				IntroSequence->GetSequencePlayer()->Play();
			}
			else
			{
				SeatPlayer();
			}
		}), LoadingHoldTime, false);
}

void ABookSeat::SeatPlayer()
{
	ALilarmoriaBookstoreCharacter* Player =
		Cast<ALilarmoriaBookstoreCharacter>(UGameplayStatics::GetPlayerCharacter(this, 0));
	if (!Player)
	{
		return;
	}

	// Use the normal seat logic to sit down
	ASeat::Interact_Implementation(Player);

	// Limit how far the player can look around, centred on the seat direction
	if (APlayerCameraManager* Cam = UGameplayStatics::GetPlayerCameraManager(this, 0))
	{
		const float CenterYaw = Player->GetControlRotation().Yaw;
		Cam->ViewYawMin = CenterYaw - YawLimitLeft;
		Cam->ViewYawMax = CenterYaw + YawLimitRight;
		Cam->ViewPitchMin = PitchMin;
		Cam->ViewPitchMax = PitchMax;
	}
}

void ABookSeat::Interact_Implementation(AActor* Interactor)
{
	ALilarmoriaBookstoreCharacter* Player = Cast<ALilarmoriaBookstoreCharacter>(Interactor);

	// Only the seated player can close the book, and only once
	if (!Player || Player->CurrentSeat != this || bClosing)
	{
		return;
	}
	bClosing = true;

	// Remove the on-screen prompt so it doesn't stay visible on the black screen
	TArray<UUserWidget*> Widgets;
	UWidgetBlueprintLibrary::GetAllWidgetsOfClass(this, Widgets, UUserWidget::StaticClass(), false);
	for (UUserWidget* Widget : Widgets)
	{
		if (Widget)
		{
			Widget->SetVisibility(ESlateVisibility::Hidden);
			Widget->RemoveFromParent();
		}
	}

	// Fade to black, then go back to the bookstore
	if (APlayerCameraManager* Cam = UGameplayStatics::GetPlayerCameraManager(this, 0))
	{
		Cam->StartCameraFade(0.f, 1.f, FadeTime, FLinearColor::Black, true, true);
	}
	GetWorldTimerManager().SetTimer(TimerHandle, this, &ABookSeat::ReturnToBookstore, FadeTime, false);
}

void ABookSeat::ReturnToBookstore()
{
	// "Return" tells the bookstore to start the player next to the bookshelf
	UGameplayStatics::OpenLevelBySoftObjectPtr(this, ReturnLevel, true, TEXT("Return"));
}

FText ABookSeat::GetInteractionText_Implementation() const
{
	return FText::FromString(TEXT("Close the book"));
}