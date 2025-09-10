// Fill out your copyright notice in the Description page of Project Settings.


#include "ShooterGun.h"
#include "Components/SkeletalMeshComponent.h"
#include "Kismet/GameplayStatics.h"
#include "Engine/DamageEvents.h"

// Sets default values
AShooterGun::AShooterGun()
{
 	// Set this actor to call Tick() every frame.  You can turn this off to improve performance if you don't need it.
	PrimaryActorTick.bCanEverTick = true;
	Root=CreateDefaultSubobject<USceneComponent>(TEXT("Root"));
	Mesh=CreateDefaultSubobject<USkeletalMeshComponent>(TEXT("Mesh"));
	SetRootComponent(Root);
	Mesh->SetupAttachment(RootComponent);

}

// Called when the game starts or when spawned
void AShooterGun::BeginPlay()
{
	Super::BeginPlay();
}

// Called every frame
void AShooterGun::Tick(float DeltaTime)
{
	Super::Tick(DeltaTime);

}

bool AShooterGun::GunTrace(FHitResult& OnHit,FVector& ShootDirection) const
{
	AController* ControllerOwner=GetOwnerController();

	if(ControllerOwner==nullptr)
	{
		return false;
	}

	FVector Location;
	
	FRotator Rotation;

	ControllerOwner->GetPlayerViewPoint(Location,Rotation);

	FVector End=Location+Rotation.Vector()*MaxRange;

	ShootDirection=-Rotation.Vector();

	FCollisionQueryParams Params;

	Params.AddIgnoredActor(this);

	Params.AddIgnoredActor(GetOwner());

	return GetWorld()->LineTraceSingleByChannel(OnHit,Location,End,ECollisionChannel::ECC_GameTraceChannel1,Params);
}

AController* AShooterGun::GetOwnerController() const
{
	APawn* PawnOwner=Cast<APawn>(GetOwner());

	if(PawnOwner==nullptr)
	{
		return nullptr;
	}

	return PawnOwner->GetController();
}

void AShooterGun::PullTrigget()
{
	UGameplayStatics::SpawnEmitterAttached(ShootPraticleSystem,Mesh,TEXT("MuzzleFlashSocket"));
	UGameplayStatics::SpawnSoundAttached(ShooterSoundMesh,Mesh,TEXT("MuzzleFlashSocket"));

	FHitResult OnHit;

	FVector ShootDirection;

	bool bSuccess=GunTrace(OnHit,ShootDirection);

	if(bSuccess)
	{
		UGameplayStatics::SpawnEmitterAtLocation(GetWorld(),HitPraticleSystem,OnHit.Location,ShootDirection.Rotation());
		UGameplayStatics::PlaySoundAtLocation(GetWorld(),ShootInputSound,OnHit.Location);
				
		AActor* HitActor=OnHit.GetActor();

		if(HitActor!=nullptr)
		{
			FPointDamageEvent DamageEvent(Damage,OnHit,ShootDirection,nullptr);

			AController* ControllerOwner=GetOwnerController();

			HitActor->TakeDamage(Damage,DamageEvent,ControllerOwner,this);
		}
	}
}
