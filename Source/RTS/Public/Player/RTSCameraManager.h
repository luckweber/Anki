// Copyright Epic Games, Inc. All Rights Reserved.

#pragma once

#include "CoreMinimal.h"
#include "GameFramework/Pawn.h"
#include "RTSCameraManager.generated.h"

class UCameraComponent;
class USpringArmComponent;
class UInputAction;
class UInputMappingContext;
struct FInputActionValue;

/**
 * ARTSCameraManager
 * 
 * RTS-style free camera that is independent of characters.
 * Features:
 * - WASD / Arrow key movement
 * - Edge scrolling (move when mouse near screen edge)
 * - Mouse wheel zoom
 * - Optional rotation
 * - Smooth movement interpolation
 */
UCLASS()
class RTS_API ARTSCameraManager : public APawn
{
	GENERATED_BODY()

public:
	ARTSCameraManager();

	virtual void SetupPlayerInputComponent(UInputComponent* PlayerInputComponent) override;
	virtual void Tick(float DeltaTime) override;

	// ============================================
	// COMPONENTS
	// ============================================

	/** Root scene component */
	UPROPERTY(VisibleAnywhere, BlueprintReadOnly, Category = "Components")
	USceneComponent* RootScene;

	/** Camera boom for zoom control */
	UPROPERTY(VisibleAnywhere, BlueprintReadOnly, Category = "Components")
	USpringArmComponent* CameraBoom;

	/** The actual camera */
	UPROPERTY(VisibleAnywhere, BlueprintReadOnly, Category = "Components")
	UCameraComponent* CameraComponent;

	// ============================================
	// MOVEMENT SETTINGS
	// ============================================

	/** Base movement speed */
	UPROPERTY(EditAnywhere, BlueprintReadWrite, Category = "RTS Camera|Movement")
	float MoveSpeed = 1500.0f;

	/** Movement speed multiplier when holding shift */
	UPROPERTY(EditAnywhere, BlueprintReadWrite, Category = "RTS Camera|Movement")
	float FastMoveMultiplier = 2.0f;

	/** How quickly the camera reaches target position (lerp speed) */
	UPROPERTY(EditAnywhere, BlueprintReadWrite, Category = "RTS Camera|Movement")
	float MovementSmoothness = 10.0f;

	// ============================================
	// EDGE SCROLLING SETTINGS
	// ============================================

	/** Enable edge scrolling */
	UPROPERTY(EditAnywhere, BlueprintReadWrite, Category = "RTS Camera|Edge Scroll")
	bool bEnableEdgeScrolling = true;

	/** Distance from screen edge to trigger scrolling (in pixels) */
	UPROPERTY(EditAnywhere, BlueprintReadWrite, Category = "RTS Camera|Edge Scroll")
	float EdgeScrollThreshold = 50.0f;

	/** Speed multiplier for edge scrolling */
	UPROPERTY(EditAnywhere, BlueprintReadWrite, Category = "RTS Camera|Edge Scroll")
	float EdgeScrollSpeed = 1.0f;

	// ============================================
	// ZOOM SETTINGS
	// ============================================

	/** Minimum zoom distance (closest) - Kenshi allows very close zoom */
	UPROPERTY(EditAnywhere, BlueprintReadWrite, Category = "RTS Camera|Zoom")
	float MinZoom = 200.0f;

	/** Maximum zoom distance (furthest) */
	UPROPERTY(EditAnywhere, BlueprintReadWrite, Category = "RTS Camera|Zoom")
	float MaxZoom = 5000.0f;

	/** Default/starting zoom distance */
	UPROPERTY(EditAnywhere, BlueprintReadWrite, Category = "RTS Camera|Zoom")
	float DefaultZoom = 1200.0f;

	/** How much each scroll tick changes zoom */
	UPROPERTY(EditAnywhere, BlueprintReadWrite, Category = "RTS Camera|Zoom")
	float ZoomStep = 150.0f;

	/** How quickly zoom changes (lerp speed) */
	UPROPERTY(EditAnywhere, BlueprintReadWrite, Category = "RTS Camera|Zoom")
	float ZoomSmoothness = 8.0f;

	// ============================================
	// ROTATION SETTINGS
	// ============================================

	/** Camera pitch angle (tilt) - Kenshi uses ~-45 to -60 degrees */
	UPROPERTY(EditAnywhere, BlueprintReadWrite, Category = "RTS Camera|Rotation")
	float CameraPitch = -50.0f;

	/** Enable camera rotation with middle mouse (Kenshi style) */
	UPROPERTY(EditAnywhere, BlueprintReadWrite, Category = "RTS Camera|Rotation")
	bool bEnableRotation = true;

	/** Rotation speed - Kenshi uses smooth rotation (degrees per pixel of mouse movement) */
	UPROPERTY(EditAnywhere, BlueprintReadWrite, Category = "RTS Camera|Rotation")
	float RotationSpeed = 0.5f;

	/** Enable rotation with Ctrl key (Kenshi alternative) */
	UPROPERTY(EditAnywhere, BlueprintReadWrite, Category = "RTS Camera|Rotation")
	bool bEnableCtrlRotation = true;

	// ============================================
	// BOUNDS SETTINGS
	// ============================================

	/** Enable camera bounds */
	UPROPERTY(EditAnywhere, BlueprintReadWrite, Category = "RTS Camera|Bounds")
	bool bUseCameraBounds = false;

	/** Minimum camera position */
	UPROPERTY(EditAnywhere, BlueprintReadWrite, Category = "RTS Camera|Bounds", meta = (EditCondition = "bUseCameraBounds"))
	FVector CameraBoundsMin = FVector(-10000.0f, -10000.0f, 0.0f);

	/** Maximum camera position */
	UPROPERTY(EditAnywhere, BlueprintReadWrite, Category = "RTS Camera|Bounds", meta = (EditCondition = "bUseCameraBounds"))
	FVector CameraBoundsMax = FVector(10000.0f, 10000.0f, 0.0f);

	// ============================================
	// INPUT (Enhanced Input)
	// ============================================

	UPROPERTY(EditAnywhere, BlueprintReadOnly, Category = "RTS Camera|Input")
	UInputMappingContext* CameraMappingContext;

	UPROPERTY(EditAnywhere, BlueprintReadOnly, Category = "RTS Camera|Input")
	UInputAction* MoveAction;

	UPROPERTY(EditAnywhere, BlueprintReadOnly, Category = "RTS Camera|Input")
	UInputAction* ZoomAction;

	UPROPERTY(EditAnywhere, BlueprintReadOnly, Category = "RTS Camera|Input")
	UInputAction* RotateAction;

	UPROPERTY(EditAnywhere, BlueprintReadOnly, Category = "RTS Camera|Input")
	UInputAction* FastMoveAction;

	UPROPERTY(EditAnywhere, BlueprintReadOnly, Category = "RTS Camera|Input")
	UInputAction* CtrlRotateAction;

	// ============================================
	// FUNCTIONS
	// ============================================

	/** Move camera to a world location */
	UFUNCTION(BlueprintCallable, Category = "RTS Camera")
	void MoveCameraTo(FVector NewLocation, bool bInstant = false);

	/** Set zoom level */
	UFUNCTION(BlueprintCallable, Category = "RTS Camera")
	void SetZoom(float NewZoom, bool bInstant = false);

	/** Get current zoom level */
	UFUNCTION(BlueprintPure, Category = "RTS Camera")
	float GetCurrentZoom() const { return TargetZoom; }

protected:
	virtual void BeginPlay() override;

	// Input handlers
	void HandleMove(const FInputActionValue& Value);
	void HandleZoom(const FInputActionValue& Value);
	void HandleRotateStart(const FInputActionValue& Value);
	void HandleRotateEnd(const FInputActionValue& Value);
	void HandleCtrlRotateStart(const FInputActionValue& Value);
	void HandleCtrlRotateEnd(const FInputActionValue& Value);
	void HandleFastMove(const FInputActionValue& Value);

	// Movement processing
	void ProcessEdgeScrolling(float DeltaTime);
	void ProcessMovement(float DeltaTime);
	void ProcessZoom(float DeltaTime);
	void ProcessRotation(float DeltaTime);

	// Apply bounds to position
	FVector ClampToBounds(const FVector& Position) const;

private:
	/** Target position for smooth movement */
	FVector TargetLocation;

	/** Target zoom for smooth zooming */
	float TargetZoom;

	/** Target yaw for smooth rotation */
	float TargetYaw;

	/** Current movement input */
	FVector2D MovementInput;

	/** Is fast move active */
	bool bFastMove = false;

	/** Is rotating */
	bool bIsRotating = false;

	/** Last mouse position for rotation delta calculation */
	float LastRotateMouseX = 0.0f;
	float LastRotateMouseY = 0.0f;
};

