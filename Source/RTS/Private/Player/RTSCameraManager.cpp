// Copyright Epic Games, Inc. All Rights Reserved.

#include "Player/RTSCameraManager.h"
#include "Camera/CameraComponent.h"
#include "GameFramework/SpringArmComponent.h"
#include "EnhancedInputComponent.h"
#include "EnhancedInputSubsystems.h"
#include "InputActionValue.h"
#include "Engine/LocalPlayer.h"
#include "GameFramework/PlayerController.h"

ARTSCameraManager::ARTSCameraManager()
{
	PrimaryActorTick.bCanEverTick = true;

	// Create root component
	RootScene = CreateDefaultSubobject<USceneComponent>(TEXT("RootScene"));
	RootComponent = RootScene;

	// Create camera boom
	CameraBoom = CreateDefaultSubobject<USpringArmComponent>(TEXT("CameraBoom"));
	CameraBoom->SetupAttachment(RootComponent);
	CameraBoom->SetUsingAbsoluteRotation(true);
	CameraBoom->TargetArmLength = DefaultZoom;
	CameraBoom->SetRelativeRotation(FRotator(CameraPitch, 0.0f, 0.0f));
	CameraBoom->bDoCollisionTest = false;
	CameraBoom->bEnableCameraLag = true;
	CameraBoom->CameraLagSpeed = 10.0f;

	// Create camera
	CameraComponent = CreateDefaultSubobject<UCameraComponent>(TEXT("CameraComponent"));
	CameraComponent->SetupAttachment(CameraBoom, USpringArmComponent::SocketName);
	CameraComponent->bUsePawnControlRotation = false;

	// Initialize targets
	TargetZoom = DefaultZoom;
	TargetYaw = 0.0f;
	bIsRotating = false;

	// Don't rotate when controller rotates
	bUseControllerRotationPitch = false;
	bUseControllerRotationYaw = false;
	bUseControllerRotationRoll = false;
}

void ARTSCameraManager::BeginPlay()
{
	Super::BeginPlay();

	// Initialize target location to current position
	TargetLocation = GetActorLocation();
	TargetZoom = DefaultZoom;
	CameraBoom->TargetArmLength = DefaultZoom;
	CameraBoom->SetRelativeRotation(FRotator(CameraPitch, TargetYaw, 0.0f));

	// Add input mapping context
	if (APlayerController* PC = Cast<APlayerController>(GetController()))
	{
		if (UEnhancedInputLocalPlayerSubsystem* Subsystem = ULocalPlayer::GetSubsystem<UEnhancedInputLocalPlayerSubsystem>(PC->GetLocalPlayer()))
		{
			if (CameraMappingContext)
			{
				Subsystem->AddMappingContext(CameraMappingContext, 1);
			}
		}
	}
}

void ARTSCameraManager::SetupPlayerInputComponent(UInputComponent* PlayerInputComponent)
{
	Super::SetupPlayerInputComponent(PlayerInputComponent);

	if (UEnhancedInputComponent* EnhancedInputComponent = Cast<UEnhancedInputComponent>(PlayerInputComponent))
	{
		// Move
		if (MoveAction)
		{
			EnhancedInputComponent->BindAction(MoveAction, ETriggerEvent::Triggered, this, &ARTSCameraManager::HandleMove);
			EnhancedInputComponent->BindAction(MoveAction, ETriggerEvent::Completed, this, &ARTSCameraManager::HandleMove);
		}

		// Zoom
		if (ZoomAction)
		{
			EnhancedInputComponent->BindAction(ZoomAction, ETriggerEvent::Triggered, this, &ARTSCameraManager::HandleZoom);
		}

		// Rotate (middle mouse drag - Kenshi style)
		// Use Started/Completed to track when button is held
		if (RotateAction)
		{
			EnhancedInputComponent->BindAction(RotateAction, ETriggerEvent::Started, this, &ARTSCameraManager::HandleRotateStart);
			EnhancedInputComponent->BindAction(RotateAction, ETriggerEvent::Completed, this, &ARTSCameraManager::HandleRotateEnd);
		}

		// Rotate (Ctrl + mouse drag - Kenshi alternative)
		if (CtrlRotateAction && bEnableCtrlRotation)
		{
			EnhancedInputComponent->BindAction(CtrlRotateAction, ETriggerEvent::Started, this, &ARTSCameraManager::HandleCtrlRotateStart);
			EnhancedInputComponent->BindAction(CtrlRotateAction, ETriggerEvent::Completed, this, &ARTSCameraManager::HandleCtrlRotateEnd);
		}

		// Fast move
		if (FastMoveAction)
		{
			EnhancedInputComponent->BindAction(FastMoveAction, ETriggerEvent::Started, this, &ARTSCameraManager::HandleFastMove);
			EnhancedInputComponent->BindAction(FastMoveAction, ETriggerEvent::Completed, this, &ARTSCameraManager::HandleFastMove);
		}
	}
}

void ARTSCameraManager::Tick(float DeltaTime)
{
	Super::Tick(DeltaTime);

	ProcessEdgeScrolling(DeltaTime);
	ProcessMovement(DeltaTime);
	ProcessZoom(DeltaTime);
	ProcessRotation(DeltaTime);
}

void ARTSCameraManager::HandleMove(const FInputActionValue& Value)
{
	MovementInput = Value.Get<FVector2D>();
}

void ARTSCameraManager::HandleZoom(const FInputActionValue& Value)
{
	float ZoomValue = Value.Get<float>();
	TargetZoom = FMath::Clamp(TargetZoom - (ZoomValue * ZoomStep), MinZoom, MaxZoom);
}

void ARTSCameraManager::HandleRotateStart(const FInputActionValue& Value)
{
	if (bEnableRotation)
	{
		bIsRotating = true;
		// Store initial mouse position for delta calculation
		if (APlayerController* PC = Cast<APlayerController>(GetController()))
		{
			PC->GetMousePosition(LastRotateMouseX, LastRotateMouseY);
		}
	}
}

void ARTSCameraManager::HandleRotateEnd(const FInputActionValue& Value)
{
	bIsRotating = false;
}

void ARTSCameraManager::HandleCtrlRotateStart(const FInputActionValue& Value)
{
	if (bEnableRotation && bEnableCtrlRotation)
	{
		bIsRotating = true;
		// Store initial mouse position for delta calculation
		if (APlayerController* PC = Cast<APlayerController>(GetController()))
		{
			PC->GetMousePosition(LastRotateMouseX, LastRotateMouseY);
		}
	}
}

void ARTSCameraManager::HandleCtrlRotateEnd(const FInputActionValue& Value)
{
	bIsRotating = false;
}

void ARTSCameraManager::HandleFastMove(const FInputActionValue& Value)
{
	bFastMove = Value.Get<bool>();
}

void ARTSCameraManager::ProcessEdgeScrolling(float DeltaTime)
{
	if (!bEnableEdgeScrolling)
	{
		return;
	}

	APlayerController* PC = Cast<APlayerController>(GetController());
	if (!PC)
	{
		return;
	}

	// Get mouse position
	float MouseX, MouseY;
	if (!PC->GetMousePosition(MouseX, MouseY))
	{
		return;
	}

	// Get viewport size
	int32 ViewportX, ViewportY;
	PC->GetViewportSize(ViewportX, ViewportY);

	FVector2D EdgeScrollInput = FVector2D::ZeroVector;

	// Check edges
	if (MouseX < EdgeScrollThreshold)
	{
		EdgeScrollInput.Y = -1.0f * (1.0f - MouseX / EdgeScrollThreshold);
	}
	else if (MouseX > ViewportX - EdgeScrollThreshold)
	{
		EdgeScrollInput.Y = 1.0f * (1.0f - (ViewportX - MouseX) / EdgeScrollThreshold);
	}

	if (MouseY < EdgeScrollThreshold)
	{
		EdgeScrollInput.X = 1.0f * (1.0f - MouseY / EdgeScrollThreshold);
	}
	else if (MouseY > ViewportY - EdgeScrollThreshold)
	{
		EdgeScrollInput.X = -1.0f * (1.0f - (ViewportY - MouseY) / EdgeScrollThreshold);
	}

	// Add edge scroll to movement input
	if (!EdgeScrollInput.IsNearlyZero())
	{
		MovementInput += EdgeScrollInput * EdgeScrollSpeed;
		MovementInput = MovementInput.ClampAxes(-1.0f, 1.0f);
	}
}

void ARTSCameraManager::ProcessMovement(float DeltaTime)
{
	if (!MovementInput.IsNearlyZero())
	{
		// Calculate movement direction based on camera yaw
		float YawRad = FMath::DegreesToRadians(TargetYaw);
		FVector Forward = FVector(FMath::Cos(YawRad), FMath::Sin(YawRad), 0.0f);
		FVector Right = FVector(-FMath::Sin(YawRad), FMath::Cos(YawRad), 0.0f);

		// Calculate movement
		float Speed = MoveSpeed * (bFastMove ? FastMoveMultiplier : 1.0f);
		FVector Movement = (Forward * MovementInput.X + Right * MovementInput.Y) * Speed * DeltaTime;

		TargetLocation += Movement;

		// Apply bounds
		if (bUseCameraBounds)
		{
			TargetLocation = ClampToBounds(TargetLocation);
		}

		// Reset input for next frame
		MovementInput = FVector2D::ZeroVector;
	}

	// Smoothly move to target
	FVector CurrentLocation = GetActorLocation();
	FVector NewLocation = FMath::VInterpTo(CurrentLocation, TargetLocation, DeltaTime, MovementSmoothness);
	SetActorLocation(NewLocation);

	// Smoothly rotate to target yaw
	FRotator CurrentRotation = CameraBoom->GetRelativeRotation();
	FRotator TargetRotation = FRotator(CameraPitch, TargetYaw, 0.0f);
	FRotator NewRotation = FMath::RInterpTo(CurrentRotation, TargetRotation, DeltaTime, MovementSmoothness);
	CameraBoom->SetRelativeRotation(NewRotation);
}

void ARTSCameraManager::ProcessZoom(float DeltaTime)
{
	float CurrentZoom = CameraBoom->TargetArmLength;
	float NewZoom = FMath::FInterpTo(CurrentZoom, TargetZoom, DeltaTime, ZoomSmoothness);
	CameraBoom->TargetArmLength = NewZoom;
}

void ARTSCameraManager::ProcessRotation(float DeltaTime)
{
	if (!bEnableRotation || !bIsRotating)
	{
		return;
	}

	APlayerController* PC = Cast<APlayerController>(GetController());
	if (!PC)
	{
		return;
	}

	// Get current mouse position
	float CurrentMouseX, CurrentMouseY;
	if (!PC->GetMousePosition(CurrentMouseX, CurrentMouseY))
	{
		return;
	}

	// Calculate delta (movement in pixels)
	float MouseDeltaX = CurrentMouseX - LastRotateMouseX;

	// Apply rotation based on mouse drag (Kenshi-style)
	TargetYaw += MouseDeltaX * RotationSpeed;

	// Update last mouse position for next frame
	LastRotateMouseX = CurrentMouseX;
	LastRotateMouseY = CurrentMouseY;
}

FVector ARTSCameraManager::ClampToBounds(const FVector& Position) const
{
	return FVector(
		FMath::Clamp(Position.X, CameraBoundsMin.X, CameraBoundsMax.X),
		FMath::Clamp(Position.Y, CameraBoundsMin.Y, CameraBoundsMax.Y),
		Position.Z
	);
}

void ARTSCameraManager::MoveCameraTo(FVector NewLocation, bool bInstant)
{
	if (bUseCameraBounds)
	{
		NewLocation = ClampToBounds(NewLocation);
	}

	TargetLocation = NewLocation;

	if (bInstant)
	{
		SetActorLocation(NewLocation);
	}
}

void ARTSCameraManager::SetZoom(float NewZoom, bool bInstant)
{
	TargetZoom = FMath::Clamp(NewZoom, MinZoom, MaxZoom);

	if (bInstant)
	{
		CameraBoom->TargetArmLength = TargetZoom;
	}
}

