// Fill out your copyright notice in the Description page of Project Settings.

#pragma once

#include "CoreMinimal.h"
#include "Engine/TriggerBox.h"
#include "HoleTriggerBox.generated.h"

class AMiniGolfGameMode;
class AActor;

/**
 * 
 */
UCLASS()
class MINIGOLF_API AHoleTriggerBox : public ATriggerBox
{
	GENERATED_BODY()

	UPROPERTY(EditAnywhere, Category = "Behaviour")
	int HoleNumber = -1;

	UPROPERTY(EditAnywhere, Category = "Behaviour")
	float SinkDelay = 0.1f;

	float TimeSinceBallEnteredHole = 0;
	bool IsBallInHole = false;

	AActor* PlayerActor;

	AMiniGolfGameMode* GameMode;

	UPROPERTY(EditAnywhere, Category = "Sounds")
	USoundBase* SinkSound;

public:
	AHoleTriggerBox();

protected:
	// Called when the game starts or when spawned
	virtual void BeginPlay() override;

	UFUNCTION()
	void OverlapBegin(class AActor* OverlappedActor, class AActor* OtherActor);

	UFUNCTION()
	void OverlapEnd(class AActor* OverlappedActor, class AActor* OtherActor);

	void SetBallInHole(bool InHole);

public:
	// Called every frame
	virtual void Tick(float DeltaTime) override;
};
