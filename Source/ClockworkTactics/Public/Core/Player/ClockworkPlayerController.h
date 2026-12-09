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
	TObjectPtr<UInputAction> TileSelectAction;

	UPROPERTY(BlueprintAssignable)
	FOnCharacterSpawned OnCharacterSpawnedCallback;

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
	void SelectTile(const FInputActionValue& Value);
};
