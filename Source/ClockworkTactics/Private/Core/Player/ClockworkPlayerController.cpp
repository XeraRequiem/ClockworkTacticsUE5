// Required
#include "Core/Player/ClockworkPlayerController.h"

// Engine
#include "Core/ClockworkTactics.h"
#include "EnhancedInputSubsystems.h"

// Game
#include "Entity/ClockworkHexCharacter.h"


//-------------------------
// Constructor
//-------------------------

AClockworkPlayerController::AClockworkPlayerController()
{
	bShowMouseCursor = true;
}


//-------------------------
// Inherited
//-------------------------

void AClockworkPlayerController::SetupInputComponent()
{
	Super::SetupInputComponent();

	if (!DefaultMappingContext)
	{
		return;
	}

	UEnhancedInputLocalPlayerSubsystem* InputSubsystem = ULocalPlayer::GetSubsystem<UEnhancedInputLocalPlayerSubsystem>(GetLocalPlayer());

	InputSubsystem->ClearAllMappings();
	InputSubsystem->AddMappingContext(DefaultMappingContext, 0);
}


//-------------------------
// API
//-------------------------

void AClockworkPlayerController::SetPendingHexCharacterClass(TSubclassOf<AClockworkHexCharacter> HexCharacterClass)
{
	PendingHexCharacterClass = HexCharacterClass;

	if (PendingHexCharacterClass)
	{
		UE_LOG(LogClockworkInput, Verbose, TEXT("AClockworkPlayerController::SetPendingHexCharacterClass: %s"), *PendingHexCharacterClass->GetName());
	}
	else
	{
		UE_LOG(LogClockworkInput, Verbose, TEXT("AClockworkPlayerController::SetPendingHexCharacterClass: nullptr"));
	}
}

TSubclassOf<AClockworkHexCharacter> AClockworkPlayerController::GetPendingHexCharacterClass()
{
	return PendingHexCharacterClass;
}


void AClockworkPlayerController::ClearPendingHexCharacterClass()
{
	SetPendingHexCharacterClass(nullptr);
}

bool AClockworkPlayerController::HasPendingHexCharacterClass()
{
	return PendingHexCharacterClass != nullptr;
}