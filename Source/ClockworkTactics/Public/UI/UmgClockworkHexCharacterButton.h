#pragma once

// Engine
#include "CoreMinimal.h"
#include "Blueprint/UserWidget.h"

// Required	
#include "UmgClockworkHexCharacterButton.generated.h"


// Game
class AClockworkHexCharacter;


//-------------------------
// Delegates
//-------------------------

DECLARE_DYNAMIC_MULTICAST_DELEGATE_OneParam(FOnButtonPressed, UUmgClockworkHexCharacterButton*, PressedButton);


//-------------------------
// Classes
//-------------------------

UCLASS()
class UUmgClockworkHexCharacterButton : public UUserWidget
{
	GENERATED_BODY()


	//-------------------------
	// Member Variables
	//-------------------------

public:
	UPROPERTY(BlueprintAssignable)
	FOnButtonPressed ButtonSelectedCallback;

	UPROPERTY(EditAnywhere, BlueprintReadOnly)
	TSubclassOf<AClockworkHexCharacter> CharacterClass;

	UPROPERTY(BlueprintReadOnly)
	bool bSelected{ false };

	/* Whether or not this character can be placed multiple times */
	UPROPERTY(BlueprintReadOnly)
	bool bLimitedPlacement{ true };

	/* Max Amount of Times This Character Can Be Placed */
	UPROPERTY(BlueprintReadOnly)
	uint8 MaxPlacementCount{ 1 };

	/* Current Amount of Times This Character Has Been Placed */
	UPROPERTY(BlueprintReadOnly)
	uint8 CurrentPlacementCount{ 0 };


	//-------------------------
	// Constructor
	//-------------------------

public:
	UUmgClockworkHexCharacterButton(const FObjectInitializer& ObjectInitializer);


	//-------------------------
	// API
	//-------------------------

public:
	/*
		 Initialize Button with Basic Information
	*/
	UFUNCTION()
	void InitializeWidget(TSubclassOf<AClockworkHexCharacter> InCharacterClass);


	UFUNCTION()
	void Deselect();



	//-------------------------
	// Implementation 
	//-------------------------

private:
	UFUNCTION()
	void UpdatePlacementCount(bool bIncrement);


	//-------------------------
	// Event Handlers 
	//-------------------------

protected:

	// Native Events

	UFUNCTION(BlueprintCallable)
	void HandleOnClicked();

	UFUNCTION()
	void HandleCharacterSpawned(TSubclassOf<AClockworkHexCharacter> SpawnedCharacter);

	// Blueprint Events

	UFUNCTION(BlueprintImplementableEvent)
	void OnWidgetInitialized();

	UFUNCTION(BlueprintImplementableEvent)
	void OnWidgetSelected();
};
