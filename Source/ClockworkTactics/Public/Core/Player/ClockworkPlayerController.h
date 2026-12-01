#pragma once

// Engine
#include "CoreMinimal.h"
#include "GameFramework/PlayerController.h"

// Generated
#include "ClockworkPlayerController.generated.h"

class UInputMappingContext;
class UInputAction;
struct FInputActionValue;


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
	// Implementation
	//-------------------------

protected:
	// Input Mapping
	void Zoom(const FInputActionValue& Value);
	void Move(const FInputActionValue& Value);
};
