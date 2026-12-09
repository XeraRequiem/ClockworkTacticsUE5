// Required
#include "UI/UmgClockworkHexCharacterButton.h"

// Engine
#include "Kismet/GameplayStatics.h"

// Game
#include "Core/Player/ClockworkPlayerController.h"
#include "Entity/ClockworkHexCharacter.h"


//-------------------------
// Constructor
//-------------------------

UUmgClockworkHexCharacterButton::UUmgClockworkHexCharacterButton(const FObjectInitializer& ObjectInitializer)
    : Super(ObjectInitializer)
{
}	


//-------------------------
// API
//-------------------------

void UUmgClockworkHexCharacterButton::InitializeWidget(TSubclassOf<AClockworkHexCharacter> InCharacterClass)
{
    CharacterClass = InCharacterClass;

    OnWidgetInitialized();

	 AClockworkPlayerController* PlayerController = Cast<AClockworkPlayerController>(UGameplayStatics::GetPlayerController(GetWorld(), 0));
	 if (PlayerController != nullptr)
	 {
		 PlayerController->OnCharacterSpawnedCallback.AddDynamic(this, &UUmgClockworkHexCharacterButton::HandleCharacterSpawned);
	 }
}


void UUmgClockworkHexCharacterButton::Deselect()
{
	bSelected = false;
	OnWidgetSelected();
}

void UUmgClockworkHexCharacterButton::UpdatePlacementCount(bool bIncrement)
{
	CurrentPlacementCount += bIncrement ? 1 : -1;
}


//-------------------------
// Event Handlers
//-------------------------

void UUmgClockworkHexCharacterButton::HandleOnClicked()
{
	bSelected = !bSelected;

	// Handle the button click event
	AClockworkPlayerController* PlayerController = Cast<AClockworkPlayerController>(UGameplayStatics::GetPlayerController(GetWorld(), 0));
	if (PlayerController != nullptr)
	{
		if (bSelected)
		{
			PlayerController->SetPendingHexCharacterClass(CharacterClass);
		}
		else
		{
			PlayerController->ClearPendingHexCharacterClass();
		}
	}

	ButtonSelectedCallback.Broadcast(this);
	OnWidgetSelected();
}

void UUmgClockworkHexCharacterButton::HandleCharacterSpawned(TSubclassOf<AClockworkHexCharacter> SpawnedCharacterClass)
{
	if (bSelected && SpawnedCharacterClass == CharacterClass)
	{
		UpdatePlacementCount(true);

		if (bLimitedPlacement && CurrentPlacementCount >= MaxPlacementCount)
		{
			Deselect();
			SetIsEnabled(false);

			ButtonSelectedCallback.Broadcast(this);
			OnWidgetSelected();
		}
		else
		{
			SetIsEnabled(true);
		}
	}
}