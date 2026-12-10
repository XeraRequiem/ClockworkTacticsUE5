// Required
#include "UI/UmgClockworkScore.h"

// Game
#include "Core/ClockworkGameMode.h"
#include "Core/Player/ClockworkPlayerController.h"


//-------------------------
// Constructor
//-------------------------

UUmgClockworkScore::UUmgClockworkScore(const FObjectInitializer& ObjectInitializer)
	: Super(ObjectInitializer)
{}


//-------------------------
// Inherited
//-------------------------

void UUmgClockworkScore::NativeConstruct()
{
	Super::NativeConstruct();

	AClockworkGameMode* GameMode = Cast<AClockworkGameMode>(GetWorld()->GetAuthGameMode());
	if (GameMode != nullptr)
	{
		GameMode->OnEntityDied.AddDynamic(this, &UUmgClockworkScore::HandleEntityDeath);
	}

}


//-------------------------
// Implementation
//-------------------------

float UUmgClockworkScore::GetTimeElapsed() const
{
	AClockworkGameMode* GameMode = Cast<AClockworkGameMode>(GetWorld()->GetAuthGameMode());
	if (GameMode != nullptr)
	{
		return GameMode->GetTimeData().GetTimeElapsed().GetTotalSeconds();
	}

	return 0.0f;
}

float UUmgClockworkScore::GetTimeRemaining() const
{
	AClockworkGameMode* GameMode = Cast<AClockworkGameMode>(GetWorld()->GetAuthGameMode());
	if (GameMode != nullptr)
	{
		return GameMode->GetTimeData().GetTimeRemaining().GetTotalSeconds();
	}

	return 0.0f;
}

int UUmgClockworkScore::GetMaxLives() const
{
	AClockworkGameMode* GameMode = Cast<AClockworkGameMode>(GetWorld()->GetAuthGameMode());
	if (GameMode != nullptr)
	{
		return GameMode->GetLivesData().GetMaxLives();
	}

	return 0;
}

int UUmgClockworkScore::GetLivesRemaining() const
{
	AClockworkGameMode* GameMode = Cast<AClockworkGameMode>(GetWorld()->GetAuthGameMode());
	if (GameMode != nullptr)
	{
		return GameMode->GetLivesData().GetRemainingLives();
	}

	return 0;
}

int UUmgClockworkScore::GetEnemiesDefeated() const
{
	AClockworkGameMode* GameMode = Cast<AClockworkGameMode>(GetWorld()->GetAuthGameMode());
	if (GameMode != nullptr)
	{
		return GameMode->GetTicketData().GetTicketCount();
	}

	return 0;
}


//-------------------------
// Event Handlers
//-------------------------

void UUmgClockworkScore::HandleEntityDeath(const FClockworkEntityDeathData& DeathData)
{
	OnEntityDeath(DeathData);
}
