// Fill out your copyright notice in the Description page of Project Settings.

#pragma once

#include "CoreMinimal.h"
#include "GameFramework/Character.h"
#include "ShooterCharacter.generated.h"

class AShooterGun;
UCLASS()
class SIMPLESHOOTER_API AShooterCharacter : public ACharacter
{
	GENERATED_BODY()

public:
	// Sets default values for this character's properties
	AShooterCharacter();

protected:
	// Called when the game starts or when spawned
	virtual void BeginPlay() override;

public:	
	// Called every frame
	virtual void Tick(float DeltaTime) override;

	// Called to bind functionality to input
	virtual void SetupPlayerInputComponent(class UInputComponent* PlayerInputComponent) override;

	virtual float TakeDamage(float DamageAmount,struct FDamageEvent const &DamageEventm,class AController*EventInstigator,AActor* DamageCauser)override;

	void Shoot();

	UFUNCTION(BlueprintPure)
	bool IsDeath()const;

	UFUNCTION(BlueprintPure)
	float GetHealth()const;

private:

	void MoveForward(float Axisvalue);

	void MoveRight(float AxisValue);

	UPROPERTY(EditAnywhere)
	float LookRate=10;

	UPROPERTY(EditDefaultsOnly)
	float MaxHealth=100.f;

	UPROPERTY(VisibleAnywhere)
	float Health;

	void LookUp(float AxisValue);

	void LookRight(float AxisValue);

	UPROPERTY(EditDefaultsOnly)
	TSubclassOf<AShooterGun> GunClass;

	UPROPERTY()
	AShooterGun* Gun;

};
