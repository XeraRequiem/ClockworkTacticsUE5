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
	// Event Handlers 
	//-------------------------

protected:

	// Native Events

	UFUNCTION(BlueprintCallable)
	void HandleOnClicked();

	// Blueprint Events

	UFUNCTION(BlueprintImplementableEvent)
	void OnWidgetInitialized();

	UFUNCTION(BlueprintImplementableEvent)
	void OnWidgetSelected();
};
