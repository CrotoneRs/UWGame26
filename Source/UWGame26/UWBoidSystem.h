// Fill out your copyright notice in the Description page of Project Settings.

#pragma once

#include "CoreMinimal.h"
#include "UWBoidComponent.h"
#include "Subsystems/WorldSubsystem.h"
#include "UWBoidSystem.generated.h"

USTRUCT()
struct FBoidComponentData
{
    GENERATED_BODY()

    FVector Position;
    FVector Velocity;

    bool bIsAlone;
};

UCLASS()
class UWGAME26_API UUWBoidSystem : public UTickableWorldSubsystem
{
	GENERATED_BODY()

	UPROPERTY() TMap<const UUWBoidComponent*, FBoidComponentData> BoidComponents;

public:

	void RegisterComponent(const UUWBoidComponent* BoidComponent);
	void UnRegisterComponent(const UUWBoidComponent* BoidComponent);

    virtual void Tick(float DeltaTime) override;

    virtual bool IsTickable() const override { return true; }

    virtual TStatId GetStatId() const override
    {
        RETURN_QUICK_DECLARE_CYCLE_STAT(UBoidSubsystem, STATGROUP_Tickables);
    }

private:

    FVector ApplyAlignment(const UUWBoidComponent* BoidComponent, const FBoidComponentData& ComponentData);
    FVector ApplyCohesion(const UUWBoidComponent* BoidComponent, const FBoidComponentData& ComponentData);
    FVector ApplySeparation(const UUWBoidComponent* BoidComponent, const FBoidComponentData& ComponentData);

private:

    float GroupRadius = 300.f;

    float AlignmentWeight = 1.2f;
    float CohesionWeight = 1.2f;
    float SeparationWeight = 1.0f;
};
