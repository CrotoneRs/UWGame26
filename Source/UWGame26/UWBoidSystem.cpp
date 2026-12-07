// Fill out your copyright notice in the Description page of Project Settings.


#include "UWBoidSystem.h"
#include "UWBoidActor.h"

void UUWBoidSystem::RegisterComponent(const UUWBoidComponent* BoidComponent)
{
    if (BoidComponent != nullptr)
    {
        const FVector& Position = BoidComponent->GetOwner()->GetActorLocation();

        auto* OwnerActor = Cast<AUWBoidActor>(BoidComponent->GetOwner());

        BoidComponents.Add(BoidComponent, FBoidComponentData{ Position, FVector::ZeroVector, OwnerActor->IsAlone() });
    }
}

void UUWBoidSystem::UnRegisterComponent(const UUWBoidComponent* BoidComponent)
{
    if (BoidComponent != nullptr)
    {
        BoidComponents.Remove(BoidComponent);
    }
}

void UUWBoidSystem::Tick(float DeltaTime)
{
    Super::Tick(DeltaTime);

    for (auto& [BoidComponent, ComponentData] : BoidComponents)
    {
        FVector AlignmentForce = AlignmentWeight * ApplyAlignment(BoidComponent, ComponentData);
        FVector CohesionForce = CohesionWeight * ApplyCohesion(BoidComponent, ComponentData);
        FVector SeparationForce = SeparationWeight * ApplySeparation(BoidComponent, ComponentData);

        FVector AccelerationVector = AlignmentForce + CohesionForce + SeparationForce;

        {
            ComponentData.Velocity += AccelerationVector * DeltaTime;
            ComponentData.Position += ComponentData.Velocity * DeltaTime;
        }
    }

    for (auto& [BoidComponent, ComponentData] : BoidComponents)
    {
        if (AActor* Owner = BoidComponent->GetOwner())
        {
            Owner->SetActorLocation(ComponentData.Position);

            Owner->SetActorRotation(ComponentData.Velocity.Rotation());
        }
    }

    // Calculate whether the sheep is alone or not ..
}

FVector UUWBoidSystem::ApplyAlignment(const UUWBoidComponent* BoidComponent, const FBoidComponentData& ComponentData)
{
    FVector AverageVelocity = FVector::ZeroVector; int32 GroupCount = 0;

    for (auto& [OtherBoidComponent, OtherComponentData] : BoidComponents)
    {
        if (OtherBoidComponent != BoidComponent)
        {
            float Distance = FVector::Distance(ComponentData.Position, OtherComponentData.Position);

            if (Distance < GroupRadius)
            {
                AverageVelocity += OtherComponentData.Velocity; GroupCount++;
            }
        }
    }

    if (GroupCount > 0)
    {
        AverageVelocity /= GroupCount;

        return AverageVelocity - ComponentData.Velocity;
    }

    return FVector::ZeroVector;
}

FVector UUWBoidSystem::ApplyCohesion(const UUWBoidComponent* BoidComponent, const FBoidComponentData& ComponentData)
{
    FVector CenterOfMass = FVector::ZeroVector; int32 GroupCount = 0;

    for (auto& [OtherBoidComponent, OtherComponentData] : BoidComponents)
    {
        if (OtherBoidComponent != BoidComponent)
        {
            float Distance = FVector::Distance(ComponentData.Position, OtherComponentData.Position);

            if (Distance < GroupRadius)
            {
                CenterOfMass += OtherComponentData.Position; GroupCount++;
            }
        }
    }

    if (GroupCount > 0)
    {
        CenterOfMass /= GroupCount;

        return (CenterOfMass - ComponentData.Position) - ComponentData.Velocity;
    }

    return FVector::ZeroVector;
}

FVector UUWBoidSystem::ApplySeparation(const UUWBoidComponent* BoidComponent, const FBoidComponentData& ComponentData)
{
    FVector SeparationVelocity = FVector::ZeroVector; int32 GroupCount = 0;

    for (auto& [OtherBoidComponent, OtherComponentData] : BoidComponents)
    {
        if (OtherBoidComponent != BoidComponent)
        {
            float Distance = FVector::Distance(ComponentData.Position, OtherComponentData.Position);

            if (Distance < GroupRadius)
            {
                FVector RepulsionDirection = ComponentData.Position - OtherComponentData.Position;

                RepulsionDirection *= (GroupRadius / FMath::Max(Distance, 1.0f));

                SeparationVelocity += RepulsionDirection;

                GroupCount++;
            }
        }
    }

    if (GroupCount > 0)
    {
        SeparationVelocity /= GroupCount;

        return SeparationVelocity - ComponentData.Velocity;
    }

    return FVector::ZeroVector;
}
