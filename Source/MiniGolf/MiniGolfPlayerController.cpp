// Fill out your copyright notice in the Description page of Project Settings.


#include "MiniGolfPlayerController.h"
#include "BallPawn.h"

void AMiniGolfPlayerController::BeginPlay()
{
	Super::BeginPlay();

	if (HUDWidgetClass)
	{
		HUDWidget = CreateWidget<UHUDWidget>(this, HUDWidgetClass);
		if (HUDWidget)
		{
			HUDWidget->AddToViewport();

			HUDWidget->SetPowerBarPercent(0);
			HUDWidget->SetCongratsMessage(FText::FromString(TEXT("")));
			HUDWidget->SetCurrentShot(0);
			HUDWidget->ShowScorecard(false);
		}
	}
}
