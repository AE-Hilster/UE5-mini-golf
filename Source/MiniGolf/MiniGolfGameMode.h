// Fill out your copyright notice in the Description page of Project Settings.

#pragma once

#include "CoreMinimal.h"
#include "GameFramework/GameModeBase.h"
#include "MiniGolfGameMode.generated.h"

class ABallPawn;

/**
 * 
 */
UCLASS()
class MINIGOLF_API AMiniGolfGameMode : public AGameModeBase
{
	GENERATED_BODY()

	AVolume* ActiveHoleVolume = nullptr;
	TArray<AActor*> HoleStarts;
	int CurrentHole = 1;
	ABallPawn* PlayerPawn;

	FTimerHandle InHoleTimerHandle;

	UPROPERTY(EditAnywhere, Category = "Scoring")
	TMap<int, FString> ScoreNames;

	UPROPERTY(EditAnywhere, Category = "Game Flow Behaviour")
	float TimeInHoleBeforeNextHole = 6.0f;

	UPROPERTY(EditAnywhere, Category = "Scoring")
	TArray<int> HolePars;

	TArray<int> Scores;

protected:
	virtual void BeginPlay() override;

	void InitHoleStarts();

	void ShowScorecard();

	AActor* FindActiveHole();

	void ChangeHole();
	void ReturnToMainMenu();
	
public:
	void RestartHole(APawn* Player);

	void BallInHole(int Hole);

	int GetCurrentHoleNumber() const { return CurrentHole; }

	UFUNCTION(BlueprintCallable, Category = Game, meta = (DisplayName = "GetPlayerStart"))
	AActor* GetPlayerStart(AController* Player);
};
