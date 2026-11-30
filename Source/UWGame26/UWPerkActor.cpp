// Fill out your copyright notice in the Description page of Project Settings.


#include "UWPerkActor.h"
#include "Components/SphereComponent.h"

AUWPerkActor::AUWPerkActor()
{
	PrimaryActorTick.bCanEverTick = false;

    PerkRadius = CreateDefaultSubobject<USphereComponent>(TEXT("PerkRadius"));

    PerkRadius->SetSphereRadius(200.0f); // Get It From Blueprint.

    PerkRadius->SetCollisionResponseToAllChannels(ECollisionResponse::ECR_Ignore);
    PerkRadius->SetCollisionResponseToChannel(ECollisionChannel::ECC_Pawn, ECollisionResponse::ECR_Overlap);

    PerkRadius->SetGenerateOverlapEvents(true);

    PerkRadius->AttachToComponent(RootComponent, FAttachmentTransformRules::KeepRelativeTransform);
}

void AUWPerkActor::BeginPlay()
{
	Super::BeginPlay();
	
    PerkComponent = NewObject<UUWPerkComponent>(this, PerkComponentClass);

    FScriptDelegate OnOverlapBeginDelegate;
    OnOverlapBeginDelegate.BindUFunction(this, FName("OnPerkRadiusOverlapBegin"));

    // End Component Overlap implemented in the blueprint.

    PerkRadius->OnComponentBeginOverlap.Add(OnOverlapBeginDelegate);
}

void AUWPerkActor::EndPlay(const EEndPlayReason::Type EndPlayReason)
{
    PerkRadius->OnComponentBeginOverlap.Clear();

    Super::EndPlay(EndPlayReason);
}


void AUWPerkActor::OnPerkRadiusOverlapBegin(UPrimitiveComponent* OverlappedComponent, AActor* OtherActor, UPrimitiveComponent* OtherComp, int32 OtherBodyIndex, bool bFromSweep, const FHitResult& SweepResult)
{
    // OtherActor should be Pawn.

    if (PerkComponent != nullptr)
    {
        PerkComponent->ApplyPerkEffect(/* OtherActor / Pawn */);
    }

#if !UE_BUILD_SHIPPING

    if (GEngine != nullptr)
    {
        GEngine->AddOnScreenDebugMessage(-1, 5.f, FColor::Green, TEXT("Perk Overlap Begin"));
    }

#endif
}
