// Fill out your copyright notice in the Description page of Project Settings.

#pragma once

#include "CoreMinimal.h"
#include "GameFramework/Pawn.h"
#include "BallPawn.generated.h"

class USpringArmComponent;
class UCameraComponent;
class UInputAction;
class UInputMappingContext;
class AMiniGolfPlayerController;
struct FInputActionValue;

UCLASS()
class MINIGOLF_API ABallPawn : public APawn
{
	GENERATED_BODY()

	AMiniGolfPlayerController* PlayerController;

	UPROPERTY(VisibleAnywhere)
	UStaticMeshComponent* BaseMesh;

	/** Camera boom positioning the camera behind the character */
	UPROPERTY(VisibleAnywhere, BlueprintReadOnly, Category = "Components", meta = (AllowPrivateAccess = "true"))
	USpringArmComponent* CameraBoom;

	/** Follow camera */
	UPROPERTY(VisibleAnywhere, BlueprintReadOnly, Category = "Components", meta = (AllowPrivateAccess = "true"))
	UCameraComponent* FollowCamera;

	UPROPERTY(EditAnywhere, Category = "Sounds")
	USoundBase* HitSound;

	float Power = 0;
	bool InputEnabled = true;
	int ShotsTaken = 0;

public:
	// Sets default values for this pawn's properties
	ABallPawn();

protected:
	// Called when the game starts or when spawned
	virtual void BeginPlay() override;

	/** Called for looking input */
	void Look(const FInputActionValue& Value);

	/** Called for powering up shot input */
	void PoweringShot(const FInputActionValue& Value);

	/** Called for hitting input */
	void Hit(const FInputActionValue& Value);

	/** Called for restart input */
	void RestartHole(const FInputActionValue& Value);

	UPROPERTY(EditAnywhere, Category = "Input")
	UInputMappingContext* DefaultMappingContext;

	/** Mouse Look Input Action */
	UPROPERTY(EditAnywhere, Category = "Input")
	UInputAction* MouseLookAction;

	/** Hit Input Action */
	UPROPERTY(EditAnywhere, Category = "Input")
	UInputAction* HitAction;

	/** Restart Input Action */
	UPROPERTY(EditAnywhere, Category = "Input")
	UInputAction* RestartAction;

	/** Multiplier for the shot */
	UPROPERTY(EditAnywhere, Category = "Input")
	float PowerMultiplier = 20.0f;

	/** Maximum power for the shot */
	UPROPERTY(EditAnywhere, Category = "Input")
	float MaxPower = 1000.0f;


public:	
	// Called to bind functionality to input
	virtual void SetupPlayerInputComponent(class UInputComponent* PlayerInputComponent) override;

	int GetShotsTaken() const { return ShotsTaken; }
	void SetPlayerEnabled(bool Enable);

	void StartNewHole();
	void UpdateHUD(FString message = "");
	void SetHoleInformation(int HoleNumber, int Par);
	void SetupScorecard(const TArray<int>& Pars, const TArray<int>& Scores);
	void ShowScorecard(bool Show) const;

};
