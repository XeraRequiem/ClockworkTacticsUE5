// Required
#include "UI/UmgClockworkHexCharacterProfile.h"

// Engine
#include "Kismet/GameplayStatics.h"

// Game
#include "Core/Player/ClockworkPlayerController.h"
#include "Entity/ClockworkHexCharacter.h"


//-------------------------
// Constructor
//-------------------------

UUmgClockworkHexCharacterProfile::UUmgClockworkHexCharacterProfile(const FObjectInitializer& ObjectInitializer)
	: Super(ObjectInitializer)
{}


//-------------------------
// API
//-------------------------

void UUmgClockworkHexCharacterProfile::NativeConstruct()
{
	Super::NativeConstruct();

	InitializeWidget();
}

//-------------------------
// API
//-------------------------

void UUmgClockworkHexCharacterProfile::InitializeWidget()
{
	AClockworkPlayerController* PlayerController = Cast<AClockworkPlayerController>(UGameplayStatics::GetPlayerController(GetWorld(), 0));
	if (PlayerController != nullptr)
	{
		PlayerController->OnCharacterSelectedCallback.AddDynamic(this, &UUmgClockworkHexCharacterProfile::HandleCharacterSelected);
	}
}



void UUmgClockworkHexCharacterProfile::SetCharacter(AClockworkHexCharacter* NewCharacter)
{
	Character = NewCharacter;

	OnCharacterSet();
}


//-------------------------
// API
//-------------------------

void UUmgClockworkHexCharacterProfile::HandleCharacterSelected(AClockworkHexCharacter* SelectedCharacter)
{
	SetCharacter(SelectedCharacter);
}
