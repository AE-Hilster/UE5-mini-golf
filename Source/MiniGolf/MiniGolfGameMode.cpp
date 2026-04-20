// Fill out your copyright notice in the Description page of Project Settings.


#include "MiniGolfGameMode.h"
#include "Kismet/GameplayStatics.h"

#include "GameFramework/PlayerStart.h"
#include "BallPawn.h"
#include "HoleStart.h"

void AMiniGolfGameMode::BeginPlay()
{
	Super::BeginPlay();
	PlayerPawn = Cast<ABallPawn>(UGameplayStatics::GetPlayerPawn(GetWorld(), 0));
	InitHoleStarts();
}

void AMiniGolfGameMode::InitHoleStarts()
{
	if (HoleStarts.Num() == 0)
	{
		UGameplayStatics::GetAllActorsOfClass(GetWorld(), AHoleStart::StaticClass(), HoleStarts);
	}
}

void AMiniGolfGameMode::BallInHole(int Hole)
{
	if (Hole != CurrentHole)
	{
		UE_LOG(LogTemp, Warning, TEXT("Ball in hole for hole %d, but current hole is %d"), Hole, CurrentHole);
		return;
	}

	if (HolePars.Num() < Hole)
	{
		UE_LOG(LogTemp, Warning, TEXT("Hole %d does not have a par set"), Hole);
		return;
	}

	UE_LOG(LogTemp, Log, TEXT("Ball in hole for hole %d"), Hole);

	int Shots = PlayerPawn->GetShotsTaken();
	Scores.Add(Shots);
	int Score = Shots - HolePars[Hole - 1];
	FString ScoreName = Shots == 1 ? FString::Printf(TEXT("Hole In One!")) :
		Score == 0 ? FString::Printf(TEXT("Par")) :
		ScoreNames.Contains(Score) ? ScoreNames[Score] :
		FString::Printf(TEXT("%d Over Par"), Score);

	PlayerPawn->SetPlayerEnabled(false);
	PlayerPawn->UpdateHUD(ScoreName);
	PlayerPawn->SetupScorecard(HolePars, Scores);
	GetWorldTimerManager().SetTimer(InHoleTimerHandle, this, &AMiniGolfGameMode::ShowScorecard, TimeInHoleBeforeNextHole / 2, false);
}

void AMiniGolfGameMode::ShowScorecard()
{
	GetWorldTimerManager().ClearTimer(InHoleTimerHandle);
	PlayerPawn->ShowScorecard(true);
	void(AMiniGolfGameMode::* TimerCompleteMethod)() = CurrentHole == HolePars.Num() ? &AMiniGolfGameMode::ReturnToMainMenu : &AMiniGolfGameMode::ChangeHole;
	GetWorldTimerManager().SetTimer(InHoleTimerHandle, this, TimerCompleteMethod, TimeInHoleBeforeNextHole / 2, false);
}

AActor* AMiniGolfGameMode::GetPlayerStart(AController* Player)
{
	InitHoleStarts();

	return FindActiveHole();
}

AActor* AMiniGolfGameMode::FindActiveHole()
{
	if (HoleStarts.Num() == 0)
	{
		UE_LOG(LogTemp, Warning, TEXT("No hole starts found"));
		return nullptr;
	}

	for (AActor* Start : HoleStarts)
	{
		AHoleStart* HoleStart = Cast<AHoleStart>(Start);
		if (HoleStart && HoleStart->GetHoleNumber() == CurrentHole)
		{
			return Start;
			break;
		}
	}

	UE_LOG(LogTemp, Warning, TEXT("No player starts found for hole %d"), CurrentHole);
	return HoleStarts[0];
}

void AMiniGolfGameMode::ChangeHole()
{
	++CurrentHole;
	RestartHole(PlayerPawn);
	GetWorldTimerManager().ClearTimer(InHoleTimerHandle);
	PlayerPawn->SetPlayerEnabled(true);
	PlayerPawn->StartNewHole();
	PlayerPawn->SetHoleInformation(CurrentHole, HolePars[CurrentHole - 1]);
	PlayerPawn->ShowScorecard(false);
}

void AMiniGolfGameMode::ReturnToMainMenu()
{
	UGameplayStatics::OpenLevel(GetWorld(), FName("MainMenu"));
}

void AMiniGolfGameMode::RestartHole(APawn* Player)
{
	AActor* PlayerStart = FindActiveHole();

	if (!PlayerStart)
	{
		UE_LOG(LogTemp, Warning, TEXT("No player start found for hole %d"), CurrentHole);
		return;
	}

	Player->SetActorLocation(PlayerStart->GetActorLocation());
	Player->SetActorRotation(PlayerStart->GetActorRotation());
}
