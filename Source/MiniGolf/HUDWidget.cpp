// Fill out your copyright notice in the Description page of Project Settings.


#include "HUDWidget.h"
#include "Blueprint/WidgetTree.h"

void UHUDWidget::SetPowerBarPercent(float Percent)
{
	if (!PowerBar)
	{
		UE_LOG(LogTemp, Warning, TEXT("PowerBar is not valid"));
		return;
	}

	if (Percent >= 0.0f && Percent <= 1.0f)
	{
		if (Percent == 0.0f) {
			PowerBar->SetVisibility(ESlateVisibility::Hidden);
		}
		else if (PowerBar->GetVisibility() == ESlateVisibility::Hidden) {
			PowerBar->SetVisibility(ESlateVisibility::Visible);
		}

		PowerBar->SetPercent(Percent);
		
		if (Percent < 0.5f)
		{
			PowerBar->SetFillColorAndOpacity(FLinearColor::Green);
		}
		else if (Percent < 0.75f)
		{
			PowerBar->SetFillColorAndOpacity(FLinearColor::Yellow);
		}
		else
		{
			PowerBar->SetFillColorAndOpacity(FLinearColor::Red);
		}
	}
}

void UHUDWidget::SetCongratsMessage(const FText& Message)
{
	if (!CongratsMessage)
	{
		UE_LOG(LogTemp, Warning, TEXT("CongratsMessage is not valid"));
		return;
	}

	if (Message.IsEmpty())
	{
		CongratsMessage->SetVisibility(ESlateVisibility::Hidden);
	}
	else
	{
		CongratsMessage->SetVisibility(ESlateVisibility::Visible);
		CongratsMessage->SetText(Message);
	}
}

void UHUDWidget::SetHoleNumber(int Number)
{
	HoleNumber->SetText(FText::FromString(FString::Printf(TEXT("Hole %d"), Number)));
}

void UHUDWidget::SetHolePar(int Number)
{
	HolePar->SetText(FText::FromString(FString::Printf(TEXT("Par %d"), Number)));
}

void UHUDWidget::SetCurrentShot(int Number)
{
	CurrentShot->SetText(FText::FromString(FString::Printf(TEXT("%d"), Number)));
}

void UHUDWidget::SetupScorecard(const TArray<int>& Pars)
{
	int RunningTotal = 0;
	for (int i = 0; i < Pars.Num(); i++)
	{
		int ChildIndex = -1;
		WidgetTree->FindWidgetChild(ScorecardPanel, FName(*FString::Printf(TEXT("Par_%d"), i + 1)), ChildIndex);

		if (ChildIndex != -1)
		{
			UTextBlock* ParText = Cast<UTextBlock>(ScorecardPanel->GetChildAt(ChildIndex));
			if (ParText)
			{
				ParText->SetText(FText::FromString(FString::Printf(TEXT("%d"), Pars[i])));
				RunningTotal += Pars[i];
			}
			else {
				UE_LOG(LogTemp, Warning, TEXT("Child at index %d in ScorecardPanel is not a UTextBlock"), ChildIndex);
			}
		}
		else {
			UE_LOG(LogTemp, Warning, TEXT("Could not find Par_%d in ScorecardPanel"), i + 1);
		}
	}
	TotalParAmount->SetText(FText::FromString(FString::Printf(TEXT("%d"), RunningTotal)));
	ScorecardSetup = true;
}

void UHUDWidget::ShowScorecard(bool Show)
{
	ScorecardPanel->SetVisibility(Show ? ESlateVisibility::Visible : ESlateVisibility::Hidden);
	HoleInfo->SetVisibility(Show ? ESlateVisibility::Hidden : ESlateVisibility::Visible);
	if (Show) SetCongratsMessage(FText::GetEmpty());
}

void UHUDWidget::FillScorecard(const TArray<int>& Scores)
{
	int RunningTotal = 0;
	for (int i = 0; i < Scores.Num(); i++)
	{
		int ChildIndex = -1;
		WidgetTree->FindWidgetChild(ScorecardPanel, FName(*FString::Printf(TEXT("Score_%d"), i + 1)), ChildIndex);

		if (ChildIndex != -1)
		{
			UTextBlock* ScoreText = Cast<UTextBlock>(ScorecardPanel->GetChildAt(ChildIndex));
			if (ScoreText)
			{
				ScoreText->SetText(FText::FromString(FString::Printf(TEXT("%d"), Scores[i])));
				RunningTotal += Scores[i];
			}
			else {
				UE_LOG(LogTemp, Warning, TEXT("Child at index %d in ScorecardPanel is not a UTextBlock"), ChildIndex);
			}
		}
		else {
			UE_LOG(LogTemp, Warning, TEXT("Could not find Score_%d in ScorecardPanel"), i + 1);
		}
	}
	TotalScoreAmount->SetText(FText::FromString(FString::Printf(TEXT("%d"), RunningTotal)));
}
