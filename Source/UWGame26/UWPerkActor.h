// Fill out your copyright notice in the Description page of Project Settings.

#pragma once

#include "CoreMinimal.h"
#include "UWPerkComponent.h"
#include "GameFramework/Actor.h"
#include "UWPerkActor.generated.h"

UCLASS()
class UWGAME26_API AUWPerkActor : public AActor
{
	GENERATED_BODY()
	
	UPROPERTY(EditDefaultsOnly)
    TSubclassOf<UUWPerkComponent> PerkComponentClass;

	UPROPERTY()
    UUWPerkComponent* PerkComponent;

	UPROPERTY()
    class USphereComponent* PerkRadius;

public:

	AUWPerkActor();

protected:

	virtual void BeginPlay() override;
    virtual void EndPlay(const EEndPlayReason::Type EndPlayReason) override;

private:

	UFUNCTION()
    void OnPerkRadiusOverlapBegin(UPrimitiveComponent* OverlappedComponent, AActor* OtherActor, UPrimitiveComponent* OtherComp, int32 OtherBodyIndex, bool bFromSweep, const FHitResult& SweepResult);

};
