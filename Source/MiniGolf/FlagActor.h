// Fill out your copyright notice in the Description page of Project Settings.

#pragma once

#include "CoreMinimal.h"
#include "GameFramework/Actor.h"
#include "FlagActor.generated.h"

class AMiniGolfPlayerController;

UCLASS()
class MINIGOLF_API AFlagActor : public AActor
{
	GENERATED_BODY()

	AMiniGolfPlayerController* Player;

	UPROPERTY(EditAnywhere, Category = "Behaviour")
	float RaiseMinBuffer = 20.f;

	UPROPERTY(EditAnywhere, Category = "Behaviour")
	float RaiseDistance = 100.f;

	UPROPERTY(EditAnywhere, Category = "Behaviour")
	float RaiseHeight = 100.f;

	FVector StartLocation;
	
public:	
	// Sets default values for this actor's properties
	AFlagActor();

protected:
	// Called when the game starts or when spawned
	virtual void BeginPlay() override;

public:	
	// Called every frame
	virtual void Tick(float DeltaTime) override;

};
