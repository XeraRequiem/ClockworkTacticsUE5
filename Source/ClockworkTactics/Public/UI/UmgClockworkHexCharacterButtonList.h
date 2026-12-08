#pragma once

// Engine
#include "Blueprint/UserWidget.h"

// Required
#include "UmgClockworkHexCharacterButtonList.generated.h"


// Game
class AClockworkHexCharacter;
class UUmgClockworkHexCharacterButton;


//-------------------------
// Class
//-------------------------

UCLASS()
class UUmgClockworkHexCharacterButtonList : public UUserWidget
{
	GENERATED_BODY()


	//-------------------------
	// Member Variables
	//-------------------------

public:
	UPROPERTY(BlueprintReadOnly, EditDefaultsOnly)
	TSubclassOf<UUmgClockworkHexCharacterButton> ButtonClass;

	UPROPERTY(BlueprintReadOnly, EditDefaultsOnly)
	TArray<TSubclassOf<AClockworkHexCharacter>> DefaultCharacterClasses;

private:
	UPROPERTY()
	TObjectPtr<UUmgClockworkHexCharacterButton> SelectedButton;

	UPROPERTY()
	TObjectPtr<AClockworkHexCharacter> SelectedHexCharacter;

	UPROPERTY()
	TArray<TObjectPtr<UUmgClockworkHexCharacterButton>> Buttons;


	//-------------------------
	// Constructor
	//-------------------------

public:
	UUmgClockworkHexCharacterButtonList(const FObjectInitializer& ObjectInitializer);


	//-------------------------
	// API
	//-------------------------

public:
	UFUNCTION(BlueprintCallable)
	virtual void InitializeWidget(TArray<TSubclassOf<AClockworkHexCharacter>>& CharacterClasses);


	//-------------------------
	// Implementation
	//-------------------------

private:
	void GenerateCharacterButtons(TArray<TSubclassOf<AClockworkHexCharacter>>& CharacterClasses);

	UUmgClockworkHexCharacterButton* GenerateCharacterButton(TSubclassOf<AClockworkHexCharacter> CharacterClass);


//-------------------------
// Event Handlers
//-------------------------

protected:

	// Native

	UFUNCTION()
	void HandleButtonSelected(UUmgClockworkHexCharacterButton* InSelectedButton);

	// Blueprint

	UFUNCTION(BlueprintImplementableEvent)
	void OnListEntryGenerated(UUmgClockworkHexCharacterButton* Entry);
};
