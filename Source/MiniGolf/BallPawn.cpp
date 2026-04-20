// Fill out your copyright notice in the Description page of Project Settings.


#include "BallPawn.h"
#include "Camera/CameraComponent.h"
#include "GameFramework/SpringArmComponent.h"
#include "EnhancedInputComponent.h"
#include "EnhancedInputSubsystems.h"
#include "InputActionValue.h"
#include "Kismet/GameplayStatics.h"

#include "MiniGolfPlayerController.h"
#include "MiniGolfGameMode.h"

// Sets default values
ABallPawn::ABallPawn()
{
 	// Set this pawn to call Tick() every frame.  You can turn this off to improve performance if you don't need it.
	//PrimaryActorTick.bCanEverTick = true;

	// Don't rotate when the controller rotates. Let that just affect the camera.
	bUseControllerRotationPitch = false;
	bUseControllerRotationYaw = false;
	bUseControllerRotationRoll = false;

	BaseMesh = CreateDefaultSubobject<UStaticMeshComponent>(TEXT("BaseMesh"));
	SetRootComponent(BaseMesh);

	// Create a camera boom (pulls in towards the player if there is a collision)
	CameraBoom = CreateDefaultSubobject<USpringArmComponent>(TEXT("CameraBoom"));
	CameraBoom->SetupAttachment(BaseMesh);
	CameraBoom->TargetArmLength = 200.0f;
	CameraBoom->bUsePawnControlRotation = true;
	CameraBoom->bInheritPitch = false;
	CameraBoom->bInheritYaw = false;
	CameraBoom->bInheritRoll = false;

	// Create a follow camera
	FollowCamera = CreateDefaultSubobject<UCameraComponent>(TEXT("FollowCamera"));
	FollowCamera->SetupAttachment(CameraBoom, USpringArmComponent::SocketName);
	FollowCamera->bUsePawnControlRotation = false;
}

// Called when the game starts or when spawned
void ABallPawn::BeginPlay()
{
	Super::BeginPlay();

	PlayerController = Cast<AMiniGolfPlayerController>(Controller);
	if (PlayerController)
	{
		if (ULocalPlayer* LocalPlayer = PlayerController->GetLocalPlayer())
		{
			if (UEnhancedInputLocalPlayerSubsystem* Subsystem = ULocalPlayer::GetSubsystem<UEnhancedInputLocalPlayerSubsystem>(LocalPlayer))
			{
				Subsystem->AddMappingContext(DefaultMappingContext, 0);
				EnableInput(PlayerController);
			}
		}
	}
}

// Called to bind functionality to input
void ABallPawn::SetupPlayerInputComponent(UInputComponent* PlayerInputComponent)
{
	// Set up action bindings
	if (UEnhancedInputComponent* EnhancedInputComponent = Cast<UEnhancedInputComponent>(PlayerInputComponent)) {
		EnhancedInputComponent->BindAction(MouseLookAction, ETriggerEvent::Triggered, this, &ABallPawn::Look);
		EnhancedInputComponent->BindAction(HitAction, ETriggerEvent::Triggered, this, &ABallPawn::PoweringShot);
		EnhancedInputComponent->BindAction(HitAction, ETriggerEvent::Completed, this, &ABallPawn::Hit);
		EnhancedInputComponent->BindAction(RestartAction, ETriggerEvent::Completed, this, &ABallPawn::RestartHole);
	}
	else
	{
		UE_LOG(LogTemp, Error, TEXT("'%s' Failed to find an Enhanced Input component!"), *GetNameSafe(this));
	}

}

void ABallPawn::SetPlayerEnabled(bool Enable)
{
	InputEnabled = Enable;
}

void ABallPawn::StartNewHole()
{
	ShotsTaken = 0;
	Power = 0;
	UpdateHUD();
}

void ABallPawn::Look(const FInputActionValue& Value)
{
	FVector2D LookAxisVector = Value.Get<FVector2D>();
	AddControllerYawInput(LookAxisVector.X);
	AddControllerPitchInput(LookAxisVector.Y);
}

void ABallPawn::PoweringShot(const FInputActionValue& Value)
{
	bool bIsMoving = BaseMesh->GetPhysicsLinearVelocity().Size() > 0.1f;
	if (!bIsMoving && InputEnabled)
	{
		Power += UGameplayStatics::GetWorldDeltaSeconds(this) * PowerMultiplier;
		if (Power > MaxPower || Power < 0)
		{
			PowerMultiplier *= -1;
			Power = FMath::Clamp(Power, 0.0f, MaxPower);
		}
		UpdateHUD();
	}
}

void ABallPawn::Hit(const FInputActionValue& Value)
{
	if (Power > 0 && InputEnabled)
	{
		FVector ForwardVector = FollowCamera->GetForwardVector();
		BaseMesh->AddImpulse(FVector(ForwardVector.X, ForwardVector.Y, 0) * Power, NAME_None, true);
		UGameplayStatics::PlaySoundAtLocation(this, HitSound, GetActorLocation());

		++ShotsTaken;
		
		Power = 0;
		if (PowerMultiplier < 0) PowerMultiplier *= -1;

		UpdateHUD();
	}
}

void ABallPawn::RestartHole(const FInputActionValue& Value)
{
	if (AMiniGolfGameMode* GameMode = Cast<AMiniGolfGameMode>(UGameplayStatics::GetGameMode(this))) {
		++ShotsTaken;

		BaseMesh->SetAllPhysicsLinearVelocity(FVector::ZeroVector);
		BaseMesh->SetAllPhysicsAngularVelocityInDegrees(FVector::ZeroVector);

		GameMode->RestartHole(this);
		UpdateHUD();
	}

}

void ABallPawn::UpdateHUD(FString message)
{
	if (PlayerController)
	{
		PlayerController->HUDWidget->SetPowerBarPercent(Power / MaxPower);
		PlayerController->HUDWidget->SetCongratsMessage(FText::FromString(message));
		PlayerController->HUDWidget->SetCurrentShot(ShotsTaken);
	}
}

void ABallPawn::SetHoleInformation(int HoleNumber, int Par)
{
	if (PlayerController)
	{
		PlayerController->HUDWidget->SetHoleNumber(HoleNumber);
		PlayerController->HUDWidget->SetHolePar(Par);
	}
}

void ABallPawn::SetupScorecard(const TArray<int>& Pars, const TArray<int>& Scores)
{
	if (PlayerController)
	{
		if (!PlayerController->HUDWidget->IsScorecardSetup()) PlayerController->HUDWidget->SetupScorecard(Pars);
		PlayerController->HUDWidget->FillScorecard(Scores);
	}
}

void ABallPawn::ShowScorecard(bool Show) const
{
	if (PlayerController)
	{
		PlayerController->HUDWidget->ShowScorecard(Show);
	}
}
