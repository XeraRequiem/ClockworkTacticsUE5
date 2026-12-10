#pragma once

// Engine
#include "Blueprint/UserWidget.h"
#include "CoreMinimal.h"

// Required
#include "UmgClockworkScore.generated.h"


//-------------------------
// Class
//-------------------------

UCLASS()
class UUmgClockworkScore : public UUserWidget
{
	GENERATED_BODY()


	//-------------------------
	// Member Variables
	//-------------------------


	//-------------------------
	// Constructor
	//-------------------------

public:
	UUmgClockworkScore(const FObjectInitializer& ObjectInitializer);


	//-------------------------
	// Inherited
	//-------------------------

protected:
	virtual void NativeConstruct() override;


	//-------------------------
	// Implementation
	//-------------------------

protected:
	UFUNCTION(BlueprintCallable)
	float GetTimeElapsed() const;

	UFUNCTION(BlueprintCallable)
	float GetTimeRemaining() const;

	UFUNCTION(BlueprintCallable)
	int GetMaxLives() const;

	UFUNCTION(BlueprintCallable)
	int GetLivesRemaining() const;

	UFUNCTION(BlueprintCallable)
	int GetEnemiesDefeated() const;


	//-------------------------
	// Event Handlers
	//-------------------------

protected:
	UFUNCTION()
	void HandleEntityDeath(const FClockworkEntityDeathData& DeathData);

	UFUNCTION(BlueprintImplementableEvent)
	void OnEntityDeath(const FClockworkEntityDeathData& DeathData);
};