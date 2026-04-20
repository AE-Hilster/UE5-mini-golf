// Fill out your copyright notice in the Description page of Project Settings.

#pragma once

#include "CoreMinimal.h"
#include "Blueprint/UserWidget.h"

#include "Components/ProgressBar.h"
#include "Components/TextBlock.h"

#include "HUDWidget.generated.h"

/**
 * 
 */
UCLASS()
class MINIGOLF_API UHUDWidget : public UUserWidget
{
	GENERATED_BODY()

	bool ScorecardSetup = false;

public:
	UPROPERTY(EditAnywhere, meta = (BindWidget))
	UProgressBar* PowerBar;

	void SetPowerBarPercent(float Percent);

	UPROPERTY(EditAnywhere, meta = (BindWidget))
	UTextBlock* CongratsMessage;

	void SetCongratsMessage(const FText& Message);

	UPROPERTY(EditAnywhere, meta = (BindWidget))
	UPanelWidget* HoleInfo;

	UPROPERTY(EditAnywhere, meta = (BindWidget))
	UTextBlock* HoleNumber;

	void SetHoleNumber(int Number);

	UPROPERTY(EditAnywhere, meta = (BindWidget))
	UTextBlock* HolePar;

	void SetHolePar(int Number);

	UPROPERTY(EditAnywhere, meta = (BindWidget))
	UTextBlock* CurrentShot;

	void SetCurrentShot(int Number);

	UPROPERTY(EditAnywhere, meta = (BindWidget))
	UPanelWidget* ScorecardPanel;

	UPROPERTY(EditAnywhere, meta = (BindWidget))
	UTextBlock* TotalParAmount;

	UPROPERTY(EditAnywhere, meta = (BindWidget))
	UTextBlock* TotalScoreAmount;

	void SetupScorecard(const TArray<int>& Pars);
	bool IsScorecardSetup() const { return ScorecardSetup; }
	void ShowScorecard(bool Show);

	void FillScorecard(const TArray<int>& Scores);
	
};
