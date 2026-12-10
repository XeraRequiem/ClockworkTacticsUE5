#pragma once

// Engine
#include "CoreMinimal.h"

// Game
#include "Entity/ClockworkHexEntity.h"

// Generated
#include "ClockworkHexUnit.generated.h"


// -------------------------
// --- Structs
// -------------------------

USTRUCT(BlueprintType)
struct FClockworkHexUnitData
{
	 GENERATED_BODY()

	 /* Hit Point Capacity */
	 UPROPERTY(BlueprintReadOnly)
	 float Health;

	 /* Physical Damage Resistance */
	 UPROPERTY(BlueprintReadOnly)
	 float Defense;

	 /* Magic Damage Resistance */
	 UPROPERTY(BlueprintReadOnly)
	 float Resistance;

	 /* Physical Damage Per Attack */
	 UPROPERTY(BlueprintReadOnly)
	 float AttackDamage;

	 /* Physical Attack Range (Hexes) */
	 UPROPERTY(BlueprintReadOnly)
	 uint8 AttackRange;
	 	 
	 /* Physical Attacks/Second */
	 UPROPERTY(BlueprintReadOnly)
	 float AttackSpeed;

	 /* Magical Damage Per Spell */
	 UPROPERTY(BlueprintReadOnly)
	 float MagicDamage;	
};


// -------------------------
// --- Classes
// -------------------------

UCLASS()
class AClockworkHexUnit : public AClockworkHexEntity
{
	GENERATED_BODY()


	// -------------------------
	// --- Member Variables
	// -------------------------

	// -------------------- Serialization -------------------- //

protected:
	/* Unmodified Unit Stats */
	UPROPERTY(BlueprintReadOnly)
	FClockworkHexUnitData UnitData;

	/* Current Unit Stats (modified by buffs, debuffs, etc.) */
	UPROPERTY(BlueprintReadOnly)
	FClockworkHexUnitData ModifiedUnitData;

	uint16 Level{ 1 };

	// -------------------- Hexes -------------------- //
		
	UPROPERTY(BlueprintReadOnly)
	TObjectPtr<AClockworkHex> TargetedHex;

	UPROPERTY(BlueprintReadOnly)
	TObjectPtr<AClockworkHex> ReservedHex;

	// -------------------- Movement -------------------- //

	/* Tiles/Second */
	UPROPERTY(BlueprintReadOnly, EditAnywhere)
	float MoveSpeed{ 0.5f };

	UPROPERTY(BlueprintReadOnly)
	bool bMoving{ false };

	UPROPERTY(BlueprintReadOnly)
	float MoveTimeTotal{ 0.0f };


	// -------------------------
	// --- Constructors
	// -------------------------

public:
	 AClockworkHexUnit();


	// -------------------------
	// --- Inherited
	// -------------------------

public:
	virtual void Initialize(AClockworkHex* Hex) override;
	virtual void Tick(float dt) override;

	virtual void ParseJsonData(const TSharedPtr<FJsonObject>& EntityJson) override;
	virtual void ParseTableData() override;

	bool OccupyHex(AClockworkHex* Hex) override;

	void ApplyDamage(const FClockworkDamage& Damage) override;



	// -------------------------
	// --- Const API
	// -------------------------

public:
	UFUNCTION(BlueprintCallable)
	AClockworkHex* GetTargetHex() const;

	UFUNCTION(BlueprintCallable)
	AClockworkHex* GetReservedHex() const;

	UFUNCTION(BlueprintCallable)
	uint8 GetDistanceToTargetHex() const;


	// -------------------------
	// --- API
	// -------------------------

public:
	UFUNCTION(BlueprintCallable)
	bool TargetHex(AClockworkHex* Hex);
	
	UFUNCTION(BlueprintCallable)
	bool VacateHex(AClockworkHex* Hex);
	
	UFUNCTION(BlueprintCallable)
	bool ReserveHex(AClockworkHex* Hex);


	// -------------------------
	// --- Implementation
	// -------------------------

protected:
	void Move(float dt);
	void MoveToReservedHex(float dt);

	TArray<AClockworkHex*> GetPathToHexWithinTargetRange();
	TArray<AClockworkHex*> GetPathToHex(AClockworkHex* Hex);

	void ReachedTargetHex();


	// -------------------------
	// --- Event Handlers
	// -------------------------

protected:
	UFUNCTION()
	void HandleHexTargeted(AClockworkHex* Hex);
	
	UFUNCTION()
	void HandleHexVacated(AClockworkHex* Hex);
	
	UFUNCTION()
	void HandleHexReserved(AClockworkHex* Hex);
	
	UFUNCTION()
	void HandleHexOccupied(AClockworkHex* Hex);


	// -------------------------
	// --- Blueprint Events
	// -------------------------

protected:
	UFUNCTION(BlueprintImplementableEvent)
	void OnHexTargeted(AClockworkHex* Hex);
	
	UFUNCTION(BlueprintImplementableEvent)
	void OnHexVacated(AClockworkHex* Hex);
	
	UFUNCTION(BlueprintImplementableEvent)
	void OnHexReserved(AClockworkHex* Hex);
	
	UFUNCTION(BlueprintImplementableEvent)
	void OnHexOccupied(AClockworkHex* Hex);
};
