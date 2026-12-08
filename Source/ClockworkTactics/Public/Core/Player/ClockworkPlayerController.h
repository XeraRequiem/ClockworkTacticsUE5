#pragma once

// Engine
#include "CoreMinimal.h"
#include "GameFramework/PlayerController.h"

// Generated
#include "ClockworkPlayerController.generated.h"


// Engine
class UInputMappingContext;
class UInputAction;
struct FInputActionValue;

// Game
class AClockworkHexCharacter;


//-------------------------
// Class
//-------------------------

UCLASS(Config=Game)
class AClockworkPlayerController : public APlayerController
{
	 GENERATED_BODY()

	 //-------------------------
	 // Member Variables
	 //-------------------------

public:
	UPROPERTY(EditDefaultsOnly, Category = "Input")
	UInputMappingContext* DefaultMappingContext;

private:
	UPROPERTY()
	TSubclassOf<AClockworkHexCharacter> PendingHexCharacterClass;


	//-------------------------
	// Constructor
	//-------------------------

public:
	AClockworkPlayerController();


	//-------------------------
	// Inherited
	//-------------------------

protected:
	virtual void SetupInputComponent() override;


	//-------------------------
	// API
	//-------------------------

public:
	void SetPendingHexCharacterClass(TSubclassOf<AClockworkHexCharacter> HexCharacterClass);

	TSubclassOf<AClockworkHexCharacter> GetPendingHexCharacterClass();


	void ClearPendingHexCharacterClass();

	bool HasPendingHexCharacterClass();
};
