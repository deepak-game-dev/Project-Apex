
// Copyright Epic Games, Inc. All Rights Reserved.

#pragma once

#include "CoreMinimal.h"
#include "WheeledVehicle.h"
#include "TimerManager.h"
#include "ProjectApexPawn.generated.h"

class UPhysicalMaterial;
class UCameraComponent;
class USpringArmComponent;
class UTextRenderComponent;
class UInputComponent;
class UAudioComponent;

PRAGMA_DISABLE_DEPRECATION_WARNINGS

UCLASS(config = Game)
class AProjectApexPawn : public AWheeledVehicle
{
    GENERATED_BODY()

        /** Spring arm that will offset the camera */
        UPROPERTY(Category = Camera, VisibleDefaultsOnly, BlueprintReadOnly, meta = (AllowPrivateAccess = "true"))
        USpringArmComponent* SpringArm;

    /** Camera component that will be our viewpoint */
    UPROPERTY(Category = Camera, VisibleDefaultsOnly, BlueprintReadOnly, meta = (AllowPrivateAccess = "true"))
        UCameraComponent* Camera;

    /** Scene component for the In-Car view origin */
    UPROPERTY(Category = Camera, VisibleDefaultsOnly, BlueprintReadOnly, meta = (AllowPrivateAccess = "true"))
        class USceneComponent* InternalCameraBase;

    /** Camera component for the In-Car view */
    UPROPERTY(Category = Camera, VisibleDefaultsOnly, BlueprintReadOnly, meta = (AllowPrivateAccess = "true"))
        UCameraComponent* InternalCamera;

    /** Text component for the In-Car speed */
    UPROPERTY(Category = Display, VisibleDefaultsOnly, BlueprintReadOnly, meta = (AllowPrivateAccess = "true"))
        UTextRenderComponent* InCarSpeed;

    /** Text component for the In-Car gear */
    UPROPERTY(Category = Display, VisibleDefaultsOnly, BlueprintReadOnly, meta = (AllowPrivateAccess = "true"))
        UTextRenderComponent* InCarGear;

    /** Audio component for the engine sound */
    UPROPERTY(Category = Display, VisibleDefaultsOnly, BlueprintReadOnly, meta = (AllowPrivateAccess = "true"))
        UAudioComponent* EngineSoundComponent;

public:

    AProjectApexPawn();

    /** The current speed as a string eg 10 km/h */
    UPROPERTY(Category = Display, VisibleDefaultsOnly, BlueprintReadOnly)
        FText SpeedDisplayString;

    /** The current gear as a string (R,N, 1,2 etc) */
    UPROPERTY(Category = Display, VisibleDefaultsOnly, BlueprintReadOnly)
        FText GearDisplayString;

    /** The color of the incar gear text in forward gears */
    UPROPERTY(Category = Display, VisibleDefaultsOnly, BlueprintReadOnly)
        FColor GearDisplayColor;

    /** The color of the incar gear text when in reverse */
    UPROPERTY(Category = Display, VisibleDefaultsOnly, BlueprintReadOnly)
        FColor GearDisplayReverseColor;

    /** Are we using incar camera */
    UPROPERTY(Category = Camera, VisibleDefaultsOnly, BlueprintReadOnly)
        bool bInCarCameraActive;

    /** Are we in reverse gear */
    UPROPERTY(Category = Camera, VisibleDefaultsOnly, BlueprintReadOnly)
        bool bInReverseGear;

    // Turbo system properties
    UPROPERTY(EditAnywhere, BlueprintReadWrite, Category = "Turbo")
        bool bIsTurboAvailable;

    UPROPERTY(EditAnywhere, BlueprintReadWrite, Category = "Turbo")
        bool bIsTurboActive;

    UPROPERTY(EditAnywhere, BlueprintReadWrite, Category = "Turbo")
        float TurboDuration;

    UPROPERTY(EditAnywhere, BlueprintReadWrite, Category = "Turbo")
        float TurboCooldown;

    UPROPERTY(EditAnywhere, BlueprintReadWrite, Category = "Turbo")
        float TurboForce;

    /** Initial offset of incar camera */
    FVector InternalCameraOrigin;

    // Begin Pawn interface
    virtual void SetupPlayerInputComponent(UInputComponent* InputComponent) override;
    // End Pawn interface

    // Begin Actor interface
    virtual void Tick(float Delta) override;
    // End Actor interface

protected:

    virtual void BeginPlay() override;

public:

    /** Handle pressing forwards */
    void MoveForward(float Val);

    /** Setup the strings used on the HUD */
    void SetupInCarHUD();

    /** Update the physics material used by the vehicle mesh */
    void UpdatePhysicsMaterial();

    /** Handle pressing right */
    void MoveRight(float Val);

    /** Handle handbrake pressed */
    void OnHandbrakePressed();

    /** Handle handbrake released */
    void OnHandbrakeReleased();

    /** Switch between cameras */
    void OnToggleCamera();

    /** Handle reset VR device */
    void OnResetVR();

    // Turbo system functions
    void ActivateTurbo();
    void DeactivateTurbo();
    void OnTurboPressed();

    static const FName LookUpBinding;
    static const FName LookRightBinding;
    static const FName EngineAudioRPM;

private:

    /**
     * Activate In-Car camera.
     * Enable camera and set visibility of incar HUD display.
     */
    void EnableIncarView(const bool bState);

    /** Update the gear and speed strings */
    void UpdateHUDStrings();

    /** Are we on a slippery surface */
    bool bIsLowFriction;

    /** Slippery Material instance */
    UPhysicalMaterial* SlipperyMaterial;

    /** Non Slippery Material instance */
    UPhysicalMaterial* NonSlipperyMaterial;

    // Turbo timer
    FTimerHandle TurboTimerHandle;

public:

    /** Returns SpringArm subobject */
    FORCEINLINE USpringArmComponent* GetSpringArm() const { return SpringArm; }

    /** Returns Camera subobject */
    FORCEINLINE UCameraComponent* GetCamera() const { return Camera; }

    /** Returns InternalCamera subobject */
    FORCEINLINE UCameraComponent* GetInternalCamera() const { return InternalCamera; }

    /** Returns InCarSpeed subobject */
    FORCEINLINE UTextRenderComponent* GetInCarSpeed() const { return InCarSpeed; }

    /** Returns InCarGear subobject */
    FORCEINLINE UTextRenderComponent* GetInCarGear() const { return InCarGear; }

    /** Returns EngineSoundComponent subobject */
    FORCEINLINE UAudioComponent* GetEngineSoundComponent() const { return EngineSoundComponent; }
};

PRAGMA_ENABLE_DEPRECATION_WARNINGS

