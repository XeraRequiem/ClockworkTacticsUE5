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
// Inherited
//-------------------------

void AClockworkGameMode::BeginPlay()
{
	TimeData.Start();
	GameType = 255;
}


//-------------------------
// Const API
//-------------------------

FClockworkTicketData AClockworkGameMode::GetTicketData() const
{
	return TicketData;
}

FClockworkTimeData AClockworkGameMode::GetTimeData() const
{
	return TimeData;
}

FClockworkLivesData AClockworkGameMode::GetLivesData() const
{
	return LifeData;
}


//-------------------------
// API
//-------------------------

void AClockworkGameMode::NotifyEntityDestruction(const FClockworkEntityDeathData& DeathData)
{
	UE_LOG(LogGameMode, Verbose, TEXT("%s Killed %s"), *DeathData.KillerEntity, *DeathData.DeadEntity);

	TicketData.AddTickets();

	OnEntityDied.Broadcast(DeathData);
}
