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
// Delegates
//-------------------------

DECLARE_DYNAMIC_MULTICAST_DELEGATE_OneParam(FOnCharacterSpawned, TSubclassOf<AClockworkHexCharacter>, SpawnedCharacter);
DECLARE_DYNAMIC_MULTICAST_DELEGATE_OneParam(FOnCharacterSelected, AClockworkHexCharacter*, SelectedCharacter);
 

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
	/* Defaults */
	UPROPERTY(EditDefaultsOnly, Category = "Input")
	TObjectPtr<UInputMappingContext> DefaultMappingContext;

	UPROPERTY(EditDefaultsOnly, Category = "Input")
	TObjectPtr<UInputAction> SelectAction;

	UPROPERTY(BlueprintAssignable)
	FOnCharacterSpawned OnCharacterSpawnedCallback;

	UPROPERTY(BlueprintAssignable)
	FOnCharacterSelected OnCharacterSelectedCallback;

private:
	UPROPERTY()
	TSubclassOf<AClockworkHexCharacter> PendingHexCharacterClass;

	UPROPERTY()
	TObjectPtr<AClockworkHexCharacter> SelectedCharacter;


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
	UFUNCTION(BlueprintCallable)
	bool HasPendingHexCharacterClass();

	UFUNCTION(BlueprintCallable)
	void ClearPendingHexCharacterClass();

	UFUNCTION(BlueprintCallable)
	void SetPendingHexCharacterClass(TSubclassOf<AClockworkHexCharacter> HexCharacterClass);

	UFUNCTION(BlueprintCallable)
	TSubclassOf<AClockworkHexCharacter> GetPendingHexCharacterClass();


	//-------------------------
	// Implementation
	//-------------------------

protected:
	UFUNCTION()
	void Select(const FInputActionValue& Value);
};
