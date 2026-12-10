#pragma once

// Engine
#include "Blueprint/UserWidget.h"
#include "CoreMinimal.h"

// Required
#include "UmgClockworkHexCharacterProfile.generated.h"


class AClockworkHexCharacter;


//-------------------------
// Class
//-------------------------

UCLASS()
class UUmgClockworkHexCharacterProfile : public UUserWidget
{
	GENERATED_BODY()


	//-------------------------
	// Member Variables
	//-------------------------

protected:
	UPROPERTY(BlueprintReadOnly)
	TObjectPtr<AClockworkHexCharacter> Character;


	//-------------------------
	// Constructor
	//-------------------------

public:
	UUmgClockworkHexCharacterProfile(const FObjectInitializer& ObjectInitializer);


	//-------------------------
	// Inherited
	//-------------------------

public:
	void NativeConstruct() override;


	//-------------------------
	// API
	//-------------------------

public:
	UFUNCTION()
	void InitializeWidget();


	UFUNCTION()
	void SetCharacter(AClockworkHexCharacter* NewCharacter);


	//-------------------------
	// Event Handler
	//-------------------------

protected:
	UFUNCTION()
	void HandleCharacterSelected(AClockworkHexCharacter* SelectedCharacter);

	UFUNCTION(BlueprintImplementableEvent)
	void OnCharacterSet();
};