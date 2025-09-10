// Fill out your copyright notice in the Description page of Project Settings.

#pragma once

#include "CoreMinimal.h"
#include "GameFramework/Actor.h"
#include "ShooterGun.generated.h"

UCLASS()
class SIMPLESHOOTER_API AShooterGun : public AActor
{
	GENERATED_BODY()
	
public:	
	// Sets default values for this actor's properties
	AShooterGun();

	void PullTrigget();

protected:
	// Called when the game starts or when spawned
	virtual void BeginPlay() override;

public:	
	// Called every frame
	virtual void Tick(float DeltaTime) override;

private:
	UPROPERTY(VisibleAnywhere)
	class USkeletalMeshComponent* Mesh;

	UPROPERTY(VisibleAnywhere)
	class USceneComponent* Root;

	UPROPERTY(EditAnywhere)
	UParticleSystem* ShootPraticleSystem;

	UPROPERTY(EditAnywhere)
	USoundBase* ShooterSoundMesh;

	UPROPERTY(EditAnywhere)
	USoundBase* ShootInputSound;

	UPROPERTY(EditAnywhere)
	float MaxRange=1000.f;

	UPROPERTY(EditAnywhere)
	UParticleSystem* HitPraticleSystem;
	
	UPROPERTY(EditAnywhere)
	float Damage=50;

	bool GunTrace(FHitResult& OnHit,FVector& ShootDirection)const;

	AController* GetOwnerController()const;
};
