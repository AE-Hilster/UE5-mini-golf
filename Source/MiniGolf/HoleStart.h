// Fill out your copyright notice in the Description page of Project Settings.

#pragma once

#include "CoreMinimal.h"
#include "GameFramework/PlayerStart.h"
#include "HoleStart.generated.h"

/**
 * 
 */
UCLASS()
class MINIGOLF_API AHoleStart : public APlayerStart
{
	GENERATED_BODY()
	
	UPROPERTY(EditAnywhere, Category="Behaviour")
	int HoleNumber = 1;

public:
	int GetHoleNumber() const { return HoleNumber; }
};
