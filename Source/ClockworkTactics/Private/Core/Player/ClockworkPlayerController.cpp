// Required
#include "Core/Player/ClockworkPlayerController.h"

// Engine
#include "EnhancedInputComponent.h"
#include "EnhancedInputSubsystems.h"

// Game
#include "Core/ClockworkWorldSubsystem.h"
#include "Core/ClockworkTactics.h"
#include "Entity/ClockworkHexCharacter.h"
#include "Grid/ClockworkGrid.h"
#include "Grid/ClockworkHex.h"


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

	if (UEnhancedInputComponent* Input = Cast<UEnhancedInputComponent>(InputComponent))
	{
		Input->BindAction(SelectAction, ETriggerEvent::Completed, this, &AClockworkPlayerController::Select);
	}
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


//-------------------------
// Event Handlers
//-------------------------

void AClockworkPlayerController::Select(const FInputActionValue& Value)
{
	//DrawDebugLine(GetWorld(), GetPawn()->GetActorLocation(), GetPawn()->GetActorLocation() + FVector(0, 0, 100), FColor::Green, false, 1.0f, 0, 5.0f);

	FHitResult HitResult;
	if (GetHitResultUnderCursorByChannel(ETraceTypeQuery::TraceTypeQuery1, false, HitResult))
	{
		// No Actor Hit
		if (HitResult.GetActor() == nullptr)
		{
			UE_LOG(LogClockworkInput, Verbose, TEXT("AClockworkPlayerController::SelectTile: Hit Actor: None"));
			return;
		}

		// Hit Hex - Attempt to spawn pending character
		AClockworkHex* HitHex = Cast<AClockworkHex>(HitResult.GetActor());
		if (HitHex != nullptr)
		{
			
			if (PendingHexCharacterClass == nullptr)
			{
				UE_LOG(LogClockworkInput, Verbose, TEXT("AClockworkPlayerController::SelectTile: Hit Hex: %s -- No Pending Character To Spawn"), *HitHex->GetFriendlyName());
				return;
			}

			UClockworkWorldSubsystem* WorldSubsystem = GetWorld()->GetSubsystem<UClockworkWorldSubsystem>();
			if (WorldSubsystem == nullptr)
			{
				UE_LOG(LogClockworkInput, Error, TEXT("AClockworkPlayerController::SelectTile: Failed to spawn Hex Character - WorldSubsystem is nullptr"));
				return;
			}

			AClockworkGrid* HexGrid = WorldSubsystem->GetHexGrid();
			if (HexGrid == nullptr)
			{
				UE_LOG(LogClockworkInput, Error, TEXT("AClockworkPlayerController::SelectTile: Failed to spawn Hex Character - HexGrid is nullptr"));
				return;
			}

			if (HitHex->CanBeOccupiedBy(PendingHexCharacterClass.GetDefaultObject()))
			{
				if (HexGrid->SpawnEntityOnHex(PendingHexCharacterClass, HitHex))
				{
					// Alert the UI that the character has been spawned
					OnCharacterSpawnedCallback.Broadcast(PendingHexCharacterClass);

					ClearPendingHexCharacterClass();
				}
			}
		}

		// Hit Character - Attempt to display character info (To be implemented)
		AClockworkHexCharacter* HitCharacter = Cast<AClockworkHexCharacter>(HitResult.GetActor());
		if (HitCharacter != nullptr)
		{
			UE_LOG(LogClockworkInput, Verbose, TEXT("AClockworkPlayerController::SelectTile: Hit Character: %s"), *HitCharacter->GetFriendlyName());

			if (HitCharacter == SelectedCharacter)
			{
				SelectedCharacter = nullptr;
			}
			else
			{
				SelectedCharacter = HitCharacter;
			}

			OnCharacterSelectedCallback.Broadcast(SelectedCharacter);
			return;
		}

		// Hit Other Actor
		UE_LOG(LogClockworkInput, Verbose, TEXT("AClockworkPlayerController::SelectTile: Hit Actor: %s"), *HitResult.GetActor()->GetName());
	}
}
