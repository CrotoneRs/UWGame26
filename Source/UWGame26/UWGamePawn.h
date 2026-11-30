#pragma once

#include "CoreMinimal.h"
#include "GameFramework/Pawn.h"
#include "UWGamePawn.generated.h"

UCLASS(MinimalAPI)
class AUWGamePawn : public APawn
{
    GENERATED_BODY()

    UPROPERTY(EditDefaultsOnly, Category = "Input")
    class UInputAction* MoveAction;

    UPROPERTY(EditDefaultsOnly, Category = "Input")
    class UInputAction* CameraAction;

protected:

    virtual void SetupPlayerInputComponent(class UInputComponent* PlayerInputComponent) override;

private:

    void MoveForward(float Value);
    void MoveSideways(float Value);

    void Move(const struct FInputActionValue& Value);
    void Camera(const struct FInputActionValue& Value);
};
