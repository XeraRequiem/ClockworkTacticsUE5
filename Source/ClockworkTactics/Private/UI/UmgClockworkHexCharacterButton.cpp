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
}

void UUmgClockworkHexCharacterButton::Deselect()
{
	bSelected = false;
	OnWidgetSelected();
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
