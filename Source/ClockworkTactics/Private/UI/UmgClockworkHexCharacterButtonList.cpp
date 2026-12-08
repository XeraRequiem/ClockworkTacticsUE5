// Required
#include "UI/UmgClockworkHexCharacterButtonList.h"

// Game
#include "Core/ClockworkTactics.h"
#include "Entity/ClockworkHexCharacter.h"
#include "UI/UmgClockworkHexCharacterButton.h"


//-------------------------
// Constructor
//-------------------------

UUmgClockworkHexCharacterButtonList::UUmgClockworkHexCharacterButtonList(const FObjectInitializer& ObjectInitializer)
	: Super(ObjectInitializer)
{}


//-------------------------
// API
//-------------------------

void UUmgClockworkHexCharacterButtonList::InitializeWidget(TArray<TSubclassOf<AClockworkHexCharacter>>& CharacterClasses)
{
    GenerateCharacterButtons(CharacterClasses);
}


//-------------------------
// Implementation
//-------------------------

void UUmgClockworkHexCharacterButtonList::GenerateCharacterButtons(TArray<TSubclassOf<AClockworkHexCharacter>>& CharacterClasses)
{
	if (CharacterClasses.Num() == 0)
	{
		CharacterClasses = DefaultCharacterClasses;
	}

    for (TSubclassOf<AClockworkHexCharacter> CharacterClass : CharacterClasses)
    {
        UUmgClockworkHexCharacterButton* CharacterButton = GenerateCharacterButton(CharacterClass);
		  OnListEntryGenerated(CharacterButton);
    }
}

UUmgClockworkHexCharacterButton* UUmgClockworkHexCharacterButtonList::GenerateCharacterButton(TSubclassOf<AClockworkHexCharacter> CharacterClass)
{
	if (ButtonClass == nullptr)
	{
		UE_LOG(LogClockworkUI, Error, TEXT("UUmgClockworkHexCharacterButtonList::GenerateCharacterButton: ButtonClass is not set!"));
		return nullptr;
	}

	UUmgClockworkHexCharacterButton* CharacterButton = CreateWidget<UUmgClockworkHexCharacterButton>(GetWorld(), ButtonClass);
	CharacterButton->InitializeWidget(CharacterClass);
	CharacterButton->ButtonSelectedCallback.AddDynamic(this, &UUmgClockworkHexCharacterButtonList::HandleButtonSelected);

	return CharacterButton;
}


//-------------------------
// Event Handlers
//-------------------------

void UUmgClockworkHexCharacterButtonList::HandleButtonSelected(UUmgClockworkHexCharacterButton* InSelectedButton)
{
	if (InSelectedButton == SelectedButton)
	{
		SelectedButton = nullptr;
	}
	else
	{
		if (SelectedButton != nullptr)
		{
			SelectedButton->Deselect();
		}

		SelectedButton = InSelectedButton;
	}
}
