// Fill out your copyright notice in the Description page of Project Settings.


#include "HoleVolumeActor.h"
#include "Kismet/GameplayStatics.h"
#include "Components/BoxComponent.h"
#include "MiniGolfPlayerController.h"
#include "MiniGolfGameMode.h"

// Sets default values
AHoleVolumeActor::AHoleVolumeActor()
{
 	// Set this actor to call Tick() every frame.  You can turn this off to improve performance if you don't need it.
	PrimaryActorTick.bCanEverTick = true;

	Volume = CreateDefaultSubobject<UBoxComponent>(FName("Volume"));
	Volume->SetBoxExtent(FVector(5.0f, 5.0f, 5.0f));
	Volume->SetupAttachment(RootComponent);
}

// Called when the game starts or when spawned
void AHoleVolumeActor::BeginPlay()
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

	Volume->OnComponentBeginOverlap.AddDynamic(this, &AHoleVolumeActor::OverlapBegin);
	Volume->OnComponentEndOverlap.AddDynamic(this, &AHoleVolumeActor::OverlapEnd);
}

void AHoleVolumeActor::OverlapBegin(UPrimitiveComponent* OverlappedComponent, AActor* OtherActor, UPrimitiveComponent* OtherComp, int32 OtherBodyIndex, bool bFromSweep, const FHitResult& SweepResult)
{
	if (!PlayerActor)
	{
		UE_LOG(LogTemp, Warning, TEXT("PlayerActor is null in %s's AHoleVolumeActor::OverlapBegin"), *GetName());
		return;
	}

	UE_LOG(LogTemp, Warning, TEXT("OverlapBegin called in %s's AHoleVolumeActor"), *GetName());

	if (!OtherActor || OtherActor != PlayerActor)
	{
		UE_LOG(LogTemp, Warning, TEXT("OtherActor is null or not the PlayerActor in %s's AHoleVolumeActor::OverlapBegin"), *GetName());
		return;
	}

	if (GameMode->GetCurrentHoleNumber() == HoleNumber)
	{
		IsBallInHole = true;
	}
}

void AHoleVolumeActor::OverlapEnd(UPrimitiveComponent* OverlappedComponent, AActor* OtherActor, UPrimitiveComponent* OtherComp, int32 OtherBodyIndex)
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
		IsBallInHole = false;
	}
}

// Called every frame
void AHoleVolumeActor::Tick(float DeltaTime)
{
	Super::Tick(DeltaTime);

	if (IsBallInHole)
	{
		TimeSinceBallEnteredHole += DeltaTime;
		if (TimeSinceBallEnteredHole >= SinkDelay)
		{
			//GameMode->BallInHole();
			IsBallInHole = false;
			TimeSinceBallEnteredHole = 0;
			UE_LOG(LogTemp, Display, TEXT("Ball in hole for hole %d!"), HoleNumber);
		}
	}
}

