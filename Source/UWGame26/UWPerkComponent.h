// Fill out your copyright notice in the Description page of Project Settings.

#pragma once

#include "CoreMinimal.h"
#include "Components/SceneComponent.h"
#include "UWPerkComponent.generated.h"


UCLASS( Abstract )
class UWGAME26_API UUWPerkComponent : public USceneComponent
{
	GENERATED_BODY()

public:

	UUWPerkComponent() { PrimaryComponentTick.bCanEverTick = false; }

	virtual void ApplyPerkEffect() const PURE_VIRTUAL(UUWPerkComponent::ApplyPerkEffect);
};

UCLASS()
class UWGAME26_API UUWMoreTimePerkComponent : public UUWPerkComponent
{
	GENERATED_BODY()

public: 

	UUWMoreTimePerkComponent() = default;

    virtual void ApplyPerkEffect() const override;
};
