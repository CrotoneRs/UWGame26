// Fill out your copyright notice in the Description page of Project Settings.

#pragma once

#include "CoreMinimal.h"
#include "Engine/GameInstance.h"
#include "UWGameInstance.generated.h"


UCLASS()
class UWGAME26_API UUWGameInstance : public UGameInstance
{
	GENERATED_BODY()
	
public:

	UPROPERTY()
	uint32 CurrentPoints = 0u;

	UPROPERTY()
	uint32 HighestScore = 0u;
};
