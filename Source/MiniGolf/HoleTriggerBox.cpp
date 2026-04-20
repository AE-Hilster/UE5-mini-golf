// Fill out your copyright notice in the Description page of Project Settings.


#include "HoleTriggerBox.h"
#include "Kismet/GameplayStatics.h"
#include "MiniGolfGameMode.h"

AHoleTriggerBox::AHoleTriggerBox()
{
	PrimaryActorTick.bCanEverTick = true;
}

void AHoleTriggerBox::BeginPlay()
{
	Super::BeginPlay();

	PlayerActor = Cast<AActor>(UGameplayStatics::GetPlayerPawn(GetWorld(), 0));
	GameMode = Cast<AMiniGolfGameMode>(UGameplayStatics::GetGameMode(GetWorld()));

	if (!PlayerActor)
	{
		UE_LOG(LogTemp, Warning, TEXT("PlayerActor is null in %s's AHoleVolumeActor BeginPlay"), *GetName());
	}
	if (!GameMode)
	{
		UE_LOG(LogTemp, Warning, TEXT("GameMode is null in %s's AHoleVolumeActor BeginPlay"), *GetName());
	}
	if (HoleNumber < 0)
	{
		UE_LOG(LogTemp, Warning, TEXT("HoleNumber is not set in %s's Object"), *GetName());
	}

	OnActorBeginOverlap.AddDynamic(this, &AHoleTriggerBox::OverlapBegin);
	OnActorEndOverlap.AddDynamic(this, &AHoleTriggerBox::OverlapEnd);
}

void AHoleTriggerBox::OverlapBegin(AActor* OverlappedActor, AActor* OtherActor)
{
	if (!PlayerActor)
	{
		UE_LOG(LogTemp, Warning, TEXT("PlayerActor is null in %s's AHoleVolumeActor::OverlapBegin"), *GetName());
		return;
	}

	if (!OtherActor || OtherActor != PlayerActor)
	{
		UE_LOG(LogTemp, Warning, TEXT("OtherActor is null or not the PlayerActor in %s's AHoleVolumeActor::OverlapBegin"), *GetName());
		return;
	}

	if (GameMode->GetCurrentHoleNumber() == HoleNumber)
	{
		SetBallInHole(true);
	}
}

void AHoleTriggerBox::OverlapEnd(AActor* OverlappedActor, AActor* OtherActor)
{
	if (!PlayerActor)
	{
		UE_LOG(LogTemp, Warning, TEXT("PlayerActor is null in %s's AHoleVolumeActor::OverlapBegin"), *GetName());
		return;
	}

	if (!OtherActor || OtherActor != PlayerActor)
	{
		UE_LOG(LogTemp, Warning, TEXT("OtherActor is null or not the PlayerActor in %s's AHoleVolumeActor::OverlapBegin"), *GetName());
		return;
	}

	if (GameMode->GetCurrentHoleNumber() == HoleNumber)
	{
		SetBallInHole(false);
	}
}

void AHoleTriggerBox::SetBallInHole(bool InHole)
{
	IsBallInHole = InHole;
	TimeSinceBallEnteredHole = 0;
}

void AHoleTriggerBox::Tick(float DeltaTime)
{
	Super::Tick(DeltaTime);

	if (IsBallInHole)
	{
		TimeSinceBallEnteredHole += DeltaTime;
		if (TimeSinceBallEnteredHole >= SinkDelay)
		{
			GameMode->BallInHole(HoleNumber);
			SetBallInHole(false);
			UGameplayStatics::PlaySoundAtLocation(this, SinkSound, GetActorLocation());
			UE_LOG(LogTemp, Display, TEXT("Ball in hole for hole %d!"), HoleNumber);
		}
	}
}
