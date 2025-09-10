// Fill out your copyright notice in the Description page of Project Settings.


#include "ShooterAIController.h"
#include "Kismet/GameplayStatics.h"
#include "BehaviorTree/BlackboardComponent.h"
#include "ShooterCharacter.h"

void AShooterAIController::BeginPlay()
{
    Super::BeginPlay();
    if(AIhavior)
    {
        RunBehaviorTree(AIhavior);

        APawn* PlayerPawn=UGameplayStatics::GetPlayerPawn(GetWorld(),0);

        GetBlackboardComponent()->SetValueAsObject(TEXT("Player"),PlayerPawn);

        GetBlackboardComponent()->SetValueAsVector(TEXT("StartLocation"),GetPawn()->GetActorLocation());
    }
}

void AShooterAIController::Tick(float DeltaTime)
{
    Super::Tick(DeltaTime);
}

bool AShooterAIController::IsDeath() const
{
    AShooterCharacter* ControlledCharacter=Cast<AShooterCharacter>(GetPawn());
    if(ControlledCharacter!=nullptr)
    {
        return ControlledCharacter->IsDeath();
    }
    return true;
}
