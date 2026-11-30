// Fill out your copyright notice in the Description page of Project Settings.


#include "UWPerkComponent.h"
#include "UWGameState.h"

UE_DISABLE_OPTIMIZATION

void UUWMoreTimePerkComponent::ApplyPerkEffect() const
{
    AUWGameState* UWGameState = GetWorld()->GetGameState<AUWGameState>();

    if(UWGameState)
    {
        UWGameState->RemainingTime += 30.0f;

#if !UE_BUILD_SHIPPING

        if (GEngine != nullptr)
        {
            GEngine->AddOnScreenDebugMessage(-1, 5.f, FColor::Green, TEXT("Perk Applied: +30 seconds"));
        }

#endif
    }
}
