// Required
#include "Core/Player/ClockworkPawn.h"

// Engine
#include "Camera/CameraComponent.h"
#include "Components/CapsuleComponent.h"
#include "Components/InputComponent.h"
#include "EnhancedInputComponent.h"
#include "GameFramework/FloatingPawnMovement.h"
#include "GameFramework/SpringArmComponent.h"

// Game
#include "Core/ClockworkTactics.h"


//-------------------------
// Constructor
//-------------------------

AClockworkPawn::AClockworkPawn()
{
	CapsuleComponent = CreateDefaultSubobject<UCapsuleComponent>("CapsuleComponent");
	RootComponent = CapsuleComponent;

	// Don't rotate when the controller rotates. Let that just affect the camera.
	bUseControllerRotationPitch = false;
	bUseControllerRotationYaw = false;
	bUseControllerRotationRoll = false;

	// Create a camera boom (pulls in towards the player if there is a collision)
	CameraBoom = CreateDefaultSubobject<USpringArmComponent>(TEXT("CameraBoom"));
	CameraBoom->SetupAttachment(RootComponent);
	CameraBoom->TargetArmLength = 400.0f; // The camera follows at this distance behind the Pawn	

	// Create a follow camera
	FollowCamera = CreateDefaultSubobject<UCameraComponent>(TEXT("FollowCamera"));
	FollowCamera->SetupAttachment(CameraBoom, USpringArmComponent::SocketName); // Attach the camera to the end of the boom and let the boom adjust to match the controller orientation
	FollowCamera->bUsePawnControlRotation = false; // Camera does not rotate relative to arm

	// Movement
	FloatingPawnMovement = CreateDefaultSubobject<UFloatingPawnMovement>(TEXT("FloatingPawnMovement"));
}


//-------------------------
// Inherited
//-------------------------

void AClockworkPawn::SetupPlayerInputComponent(class UInputComponent* PlayerInputComponent)
{
	Super::SetupPlayerInputComponent(PlayerInputComponent);

	if (UEnhancedInputComponent* Input = Cast<UEnhancedInputComponent>(PlayerInputComponent))
	{
		// Camera Zoom
		Input->BindAction(ZoomAction, ETriggerEvent::Triggered, this, &AClockworkPawn::Zoom);

		// Movement
		Input->BindAction(MoveAction, ETriggerEvent::Triggered, this, &AClockworkPawn::Move);

		// Rotation
		Input->BindAction(RotateAction, ETriggerEvent::Triggered, this, &AClockworkPawn::Rotate);
	}
}


//-------------------------
// Implementation
//-------------------------

void AClockworkPawn::Zoom(const FInputActionValue& Value)
{
	float ZoomValue = Value.Get<float>() * ZoomScalar;
	if (CameraBoom != nullptr && ZoomValue != 0.0f)
	{
		CameraBoom->TargetArmLength = FMath::Clamp(CameraBoom->TargetArmLength + ZoomValue, MinCameraDistance, MaxCameraDistance);
	}
}

void AClockworkPawn::Move(const FInputActionValue& Value)
{
	FVector2D MovementVector = Value.Get<FVector2D>() * MoveScalar;

	if ((Controller != nullptr) && (MovementVector != FVector2D::ZeroVector))
	{
		AddMovementInput(GetActorForwardVector(), MovementVector.Y);
		AddMovementInput(GetActorRightVector(), MovementVector.X);
	}
}

void AClockworkPawn::Rotate(const FInputActionValue& Value)
{
	float RotationValue = Value.Get<float>() * RotateScalar;
	if (Controller != nullptr && RotationValue != 0.0f)
	{
		AddControllerYawInput(RotationValue);
	}
}