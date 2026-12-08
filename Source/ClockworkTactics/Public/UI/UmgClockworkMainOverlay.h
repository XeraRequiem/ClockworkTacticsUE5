#pragma once

// Engine
#include "Blueprint/UserWidget.h"
#include "UI/UmgClockworkHexCharacterButtonList.h"
#include "CoreMinimal.h"

// Required
#include "UmgClockworkMainOverlay.generated.h"


//-------------------------
// Class
//-------------------------

UCLASS()
class UUmgClockworkMainOverlay : public UUserWidget
{
	GENERATED_BODY()


	//-------------------------
	// Member Variables
	//-------------------------

private:
	UPROPERTY(meta = (EntryClass = UUmgClockworkHexCharacterButton))
	TObjectPtr<UUmgClockworkHexCharacterButtonList> CharacterList;


	//-------------------------
	// Constructor
	//-------------------------

public:
	UUmgClockworkMainOverlay(const FObjectInitializer& ObjectInitializer);


	//-------------------------
	// Inherited
	//-------------------------

protected:
	virtual void NativeConstruct() override;


	//-------------------------
	// API
	//-------------------------

public:


	//-------------------------
	// Implementation
	//-------------------------

private:

};