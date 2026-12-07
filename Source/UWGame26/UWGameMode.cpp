// Fill out your copyright notice in the Description page of Project Settings.

#include "UWGameMode.h"
#include "UWGamePawn.h"
#include "UWGameState.h"

#include "UObject/ConstructorHelpers.h"

AUWGameMode::AUWGameMode()
{
    PrimaryActorTick.bCanEverTick = true;
    PrimaryActorTick.bStartWithTickEnabled = true;

    DefaultPawnClass = AUWGamePawn::StaticClass();
    GameStateClass = AUWGameState::StaticClass();

    //static ConstructorHelpers::FClassFinder<AHUD> HUDClassBlueprint(TEXT("/Game/UI/BP_UWGameHUD"));
    //if(HUDClassBlueprint.Class != nullptr) { HUDClass = HUDClassBlueprint.Class; }
}

void AUWGameMode::BeginPlay()
{
    Super::BeginPlay();

    if (AUWGameState* UWGameState = GetGameState<AUWGameState>())
    {
        UWGameState->RemainingTime = 60.0f;
    }

    // LOGs
}

void AUWGameMode::Tick(float DeltaTime)
{
    Super::Tick(DeltaTime);

    if (AUWGameState* UWGameState = GetGameState<AUWGameState>())
    {
        if (UWGameState->RemainingTime > 0.0f)
        {
            UWGameState->RemainingTime -= DeltaTime;

            // LOGs
        }

        if (UWGameState->RemainingTime <= 0.0f)
        {
            this->OnEndGame(); // Bleurpint Implementable ..
        }
    }
}
