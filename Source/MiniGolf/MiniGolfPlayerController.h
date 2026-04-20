// Fill out your copyright notice in the Description page of Project Settings.

#pragma once

#include "CoreMinimal.h"
#include "GameFramework/PlayerController.h"

#include "HUDWidget.h"

#include "MiniGolfPlayerController.generated.h"

/**
 * 
 */
UCLASS()
class MINIGOLF_API AMiniGolfPlayerController : public APlayerController
{
	GENERATED_BODY()

	/** Gameplay initialization */
	virtual void BeginPlay() override;

	UPROPERTY(EditAnywhere, Category = "HUD")
	TSubclassOf<UHUDWidget> HUDWidgetClass;

public:
	UPROPERTY(VisibleAnywhere, Category = "HUD")
	UHUDWidget* HUDWidget;
	
};
