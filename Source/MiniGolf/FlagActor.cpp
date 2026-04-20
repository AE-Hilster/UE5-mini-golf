// Fill out your copyright notice in the Description page of Project Settings.


#include "FlagActor.h"
#include "Kismet/GameplayStatics.h"

#include "MiniGolfPlayerController.h"

// Sets default values
AFlagActor::AFlagActor()
{
 	// Set this actor to call Tick() every frame.  You can turn this off to improve performance if you don't need it.
	PrimaryActorTick.bCanEverTick = true;
}

// Called when the game starts or when spawned
void AFlagActor::BeginPlay()
{
	Super::BeginPlay();
	
	StartLocation = GetActorLocation();
	Player = Cast<AMiniGolfPlayerController>(UGameplayStatics::GetPlayerController(this, 0));
}

// Called every frame
void AFlagActor::Tick(float DeltaTime)
{
	Super::Tick(DeltaTime);

	if (Player)
	{
		if (APawn* PlayerPawn = Player->GetPawn())
		{
			FVector PlayerLocation = PlayerPawn->GetActorLocation();
			float DistanceToPlayer = FVector::Dist(PlayerLocation, StartLocation);
			if (DistanceToPlayer < RaiseDistance)
			{
				FVector NewLocation = StartLocation;
				float ClampedDistance = FMath::Clamp(DistanceToPlayer, RaiseMinBuffer, RaiseDistance);
				NewLocation.Z += RaiseHeight * ((RaiseDistance - ClampedDistance) / (RaiseDistance - RaiseMinBuffer));
				SetActorLocation(NewLocation);
			}
			else if (GetActorLocation() != StartLocation)
			{
				SetActorLocation(StartLocation);
			}
		}
	}
}

