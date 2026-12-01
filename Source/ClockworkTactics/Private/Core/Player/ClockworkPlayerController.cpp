// Required
#include "Core/Player/ClockworkPlayerController.h"

// Engine
#include "EnhancedInputSubsystems.h"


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
