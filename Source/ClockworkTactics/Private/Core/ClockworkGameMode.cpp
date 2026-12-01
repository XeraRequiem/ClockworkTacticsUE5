// Required
#include "Core/ClockworkGameMode.h"

// Game
#include "Core/Player/ClockworkPawn.h"
#include "Core/Player/ClockworkPlayerController.h"


//-------------------------
// Constructor
//-------------------------

AClockworkGameMode::AClockworkGameMode() :
	Super()
{
	DefaultPawnClass = AClockworkPawn::StaticClass();
	PlayerControllerClass = AClockworkPlayerController::StaticClass();
}


//-------------------------
// Public API
//-------------------------

void AClockworkGameMode::NotifyEntityDestruction(const FClockworkEntityDeathData& DeathData)
{
	UE_LOG(LogGameMode, Verbose, TEXT("%s Killed %s"), *DeathData.KillerEntity, *DeathData.DeadEntity);

	TicketData.AddTickets();
}
