// Fill out your copyright notice in the Description page of Project Settings.

#pragma once

#include "CoreMinimal.h"
#include "GameFramework/Actor.h"
#include "HoleVolumeActor.generated.h"

class UBoxComponent;
class AMiniGolfGameMode;

UCLASS()
class MINIGOLF_API AHoleVolumeActor : public AActor
{
	GENERATED_BODY()

	UPROPERTY()
	UBoxComponent* Volume;

	UPROPERTY(EditAnywhere)
	int HoleNumber = -1;

	UPROPERTY(EditAnywhere)
	float SinkDelay = 0.1f;

	float TimeSinceBallEnteredHole = 0;
	bool IsBallInHole = false;

	AActor* PlayerActor;

	AMiniGolfGameMode* GameMode;
	
public:	
	// Sets default values for this actor's properties
	AHoleVolumeActor();

protected:
	// Called when the game starts or when spawned
	virtual void BeginPlay() override;

	UFUNCTION()
	void OverlapBegin(UPrimitiveComponent* OverlappedComponent, AActor* OtherActor, UPrimitiveComponent* OtherComp, int32 OtherBodyIndex, bool bFromSweep, const FHitResult& SweepResult);

	UFUNCTION()
	void OverlapEnd(UPrimitiveComponent* OverlappedComponent, AActor* OtherActor, UPrimitiveComponent* OtherComp, int32 OtherBodyIndex);

public:	
	// Called every frame
	virtual void Tick(float DeltaTime) override;

};
