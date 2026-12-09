#pragma once

// Engine
#include "CoreMinimal.h"

// Generated
#include "ClockworkPawn.generated.h"

// Components
class UCameraComponent;
class UCapsuleComponent;
class UFloatingPawnMovement;
class USpringArmComponent;

// Input
class UInputComponent;
class UInputAction;
struct FInputActionValue;


//-------------------------
// Class
//-------------------------

UCLASS(Config=Game)
class AClockworkPawn : public APawn
{
	GENERATED_BODY()


	//-------------------------
	// Member Variables
	//-------------------------

protected:

	/** Maximum distance camera can be from pawn */
	UPROPERTY(EditDefaultsOnly, BlueprintReadOnly, Category = Input)
	float MaxCameraDistance{ 250.0f };

	/** Minimum distance camera can be from pawn */
	UPROPERTY(EditDefaultsOnly, BlueprintReadOnly, Category = Input)
	float MinCameraDistance{ 50.0f };

	/** Rate at which to zoom in/out */
	UPROPERTY(EditDefaultsOnly, BlueprintReadOnly, Category = Input)
	float ZoomScalar{ 5.0f };

	/** Rate at which to zoom in/out */
	UPROPERTY(EditDefaultsOnly, BlueprintReadOnly, Category = Input)
	float MoveScalar{ 5.0f };

	/** Rate at which to zoom in/out */
	UPROPERTY(EditDefaultsOnly, BlueprintReadOnly, Category = Input)
	float RotateScalar{ 0.5f };

	//----- Input Mapping -----//

	UPROPERTY(EditDefaultsOnly, BlueprintReadOnly, Category = "Input|Actions")
	TObjectPtr<UInputAction> ZoomAction;

	UPROPERTY(EditDefaultsOnly, BlueprintReadOnly, Category = "Input|Actions")
	TObjectPtr<UInputAction> MoveAction;

	UPROPERTY(EditDefaultsOnly, BlueprintReadOnly, Category = "Input|Actions")
	TObjectPtr<UInputAction> RotateAction;

private:
	// Components

	UPROPERTY(VisibleAnywhere, BlueprintReadOnly, Category = Camera, meta = (AllowPrivateAccess = "true"))
	TObjectPtr<UCapsuleComponent> CapsuleComponent;

	/** Camera boom positioning the camera behind the character */
	UPROPERTY(VisibleAnywhere, BlueprintReadOnly, Category = Camera, meta = (AllowPrivateAccess = "true"))
	TObjectPtr<USpringArmComponent> CameraBoom;

	/** Follow camera */
	UPROPERTY(VisibleAnywhere, BlueprintReadOnly, Category = Camera, meta = (AllowPrivateAccess = "true"))
	TObjectPtr<UCameraComponent> FollowCamera;

	UPROPERTY(VisibleAnywhere, BlueprintReadOnly, Category = Camera, meta = (AllowPrivateAccess = "true"))
	TObjectPtr<UFloatingPawnMovement> FloatingPawnMovement;


	//-------------------------
	// Constructor
	//-------------------------

public:
	AClockworkPawn();


	 //-------------------------
	 // Inherited
	 //-------------------------

protected:
	void SetupPlayerInputComponent(UInputComponent* PlayerInputComponent) override;


	//-------------------------
	// Implementation
	//-------------------------

private:
	// Input Mapping
	void Zoom(const FInputActionValue& Value);
	void Move(const FInputActionValue& Value);
	void Rotate(const FInputActionValue& Value);
};

