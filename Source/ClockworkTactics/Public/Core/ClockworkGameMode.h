#pragma once

// Engine
#include "CoreMinimal.h"
#include "GameFramework/GameModeBase.h"

// Game"
#include "Core/ClockworkStatics.h"
#include "Grid/ClockworkGrid.h"

// Generated
#include "ClockworkGameMode.generated.h"


//-------------------------
// Enums
//-------------------------

UENUM(BlueprintType, meta = (Bitflags, UseEnumValuesAsMaskValuesInEditor = "true"))
enum class EGameType : uint8
{
	None		= 0 UMETA(Hidden),
	Time		= 1 << 0, /* Limited Time */
	Ticket	= 1 << 1, /* Limited Number of Enemies */
	Lives		= 4 << 2  /* Limited Lives */
};
ENUM_CLASS_FLAGS(EGameType);


//-------------------------
// Structs
//-------------------------

/*
* Time-Limited Game Mode. Defaults to 5min.
*/
USTRUCT(BlueprintType)
struct FClockworkTimeData
{
	GENERATED_BODY()

	//-------------------------
	// Member Variables
	//-------------------------

protected:
	UPROPERTY(BlueprintReadOnly)
	FTimespan Duration{ FTimespan::FromMinutes(0.0) };

	UPROPERTY(BlueprintReadOnly)
	FDateTime StartTime{ FDateTime::FDateTime() };

	UPROPERTY(BlueprintReadOnly)
	FDateTime EndTime{ FDateTime::FDateTime() };


	UPROPERTY()
	bool bTimeLimited{ true };


	//-------------------------
	// Constructors
	//-------------------------

public:
	FClockworkTimeData() {}

	FClockworkTimeData(FTimespan InDuration) :
		Duration(InDuration)
	{}


	//-------------------------
	// API
	//-------------------------

public:
	void Start()
	{
		StartTime = FDateTime::Now();

		if (bTimeLimited)
		{
			EndTime = StartTime + Duration;
		}
	}


	FTimespan GetTimeRemaining()
	{
		return (IsPastTime()) ? FTimespan::FromSeconds(0) : EndTime - FDateTime::Now();
	}

	FTimespan GetTimeElapsed()
	{
		return FDateTime::Now() - StartTime;
	}

	bool IsPastTime()
	{
		return FDateTime::Now() >= EndTime;
	}

	bool HasStarted()
	{
		return Duration.GetTicks() > 0;
	}
};

/*
* Ticket/Enemy limited Game Mode. Defaults to 10 Tickets
*/
USTRUCT(BlueprintType)
struct FClockworkTicketData
{
	GENERATED_BODY()

	//-------------------------
	// Member Variables
	//-------------------------

public:
	UPROPERTY(BlueprintReadOnly)
	int32 MaxTickets{ -1 };

	UPROPERTY(BlueprintReadOnly)
	int32 CurrentTickets{ 0 };


	//-------------------------
	// Constructors
	//-------------------------

public:
	FClockworkTicketData() {}

	FClockworkTicketData(uint8 InMaxTickets) :
		MaxTickets(InMaxTickets)
	{}


	//-------------------------
	// API
	//-------------------------

public:
	// --------------- Tickets --------------- //
	
	int32 GetRemainingTickets()
	{
		return MaxTickets - CurrentTickets;
	}

	int32 GetTicketCount()
	{
		return CurrentTickets;
	}

	int32 GetMaxTickets()
	{
		return MaxTickets;
	}

	void AddTickets(int32 TicketsToAdd = 1)
	{
		CurrentTickets = MaxTickets == -1 ? CurrentTickets + TicketsToAdd : FMath::Min(CurrentTickets + TicketsToAdd, MaxTickets);
	}
};

/*
* Unlimited Time & Tickets/Enemies. Limited Number of Lives Only.
* Defaults to 5 Lives
*/
USTRUCT(BlueprintType)
struct FClockworkLivesData
{
	GENERATED_BODY()

	//-------------------------
	// Member Variables
	//-------------------------

private:
	uint8 MaxLives{ 5 };
	uint8 CurrentLives{ 5 };


	//-------------------------
	// Constructors
	//-------------------------

public:
	FClockworkLivesData() {}

	FClockworkLivesData(uint8 Lives) :
		MaxLives(Lives),
		CurrentLives(Lives)
	{}


	//-------------------------
	// API
	//-------------------------

public:
	uint8 GetMaxLives()
	{
		return MaxLives;
	}

	uint8 GetRemainingLives()
	{
		return CurrentLives;
	}

	bool HasLivesRemaining()
	{
		return CurrentLives > 0;
	}

	void ReduceLives(uint8 Lives = 1)
	{
		CurrentLives -= (Lives > CurrentLives) ? CurrentLives : Lives;
	}
};


//-------------------------
// Delegates
//-------------------------

DECLARE_DYNAMIC_MULTICAST_DELEGATE_OneParam(FOnEntityDied, const FClockworkEntityDeathData&, DeathData);


//-------------------------
// Classes
//-------------------------

UCLASS(minimalapi)
class AClockworkGameMode : public AGameModeBase
{
	GENERATED_BODY()


	//-------------------------
	// Member Variables
	//-------------------------

public:
	// --------------- Class Defaults --------------- //

	UPROPERTY(EditDefaultsOnly)
	TSubclassOf<AClockworkGrid> GridClass;

	UPROPERTY(EditDefaultsOnly)
	TObjectPtr<AActor> GridSpawnPoint;

	// --------------- Grid Data --------------- //

	UPROPERTY(BlueprintReadOnly, EditDefaultsOnly)
	int32 GridWidth{ 5 };

	UPROPERTY(BlueprintReadOnly, EditDefaultsOnly)
	int32 GridDepth{ 5 };

	UPROPERTY(BlueprintReadOnly, EditDefaultsOnly)
	bool bGridVariableHeight{ false };

	// --------------- File Layout --------------- //

	UPROPERTY(BlueprintReadOnly, EditDefaultsOnly)
	bool bGenerateGridFromLayoutFile{ false };

	UPROPERTY(BlueprintReadOnly, EditDefaultsOnly)
	FString GridLayoutFile;

	UPROPERTY(BlueprintReadOnly, EditDefaultsOnly)
	FString EntityLayoutFile;

	// --------------- Scoring --------------- //

	UPROPERTY(EditAnywhere, BlueprintReadOnly, meta = (Bitmask, BitmaskEnum = "/Script/ClockworkTactics.EGameType"))
	uint8 GameType { 7 };

	UPROPERTY(BlueprintReadOnly)
	FClockworkTicketData TicketData;

	UPROPERTY(BlueprintReadOnly)
	FClockworkTimeData TimeData;

	UPROPERTY(BlueprintReadOnly)
	FClockworkLivesData LifeData;

	// --------------- Delegates --------------- //

	UPROPERTY(BlueprintAssignable)
	FOnEntityDied OnEntityDied;

	// --------------- Debug --------------- //

	UPROPERTY(BlueprintReadOnly, EditAnywhere)
	bool bDebugMode{ false };


	//-------------------------
	// Constructor
	//-------------------------

public:
	AClockworkGameMode();


	//-------------------------
	// Inherited
	//-------------------------

public:
	void BeginPlay() override;


	//-------------------------
	// Const API
	//-------------------------

public:
	UFUNCTION(BlueprintCallable)
	FClockworkTicketData GetTicketData() const;
	
	UFUNCTION(BlueprintCallable)
	FClockworkTimeData GetTimeData() const;
	
	UFUNCTION(BlueprintCallable)
	FClockworkLivesData GetLivesData() const;


	//-------------------------
	// API
	//-------------------------

public:
	void NotifyEntityDestruction(const FClockworkEntityDeathData& DeathData);
};
