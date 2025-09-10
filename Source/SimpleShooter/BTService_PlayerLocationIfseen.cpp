// Fill out your copyright notice in the Description page of Project Settings.


#include "BTService_PlayerLocationIfseen.h"
#include "AIController.h"
#include "GameFramework/Pawn.h"
#include "BehaviorTree/BlackboardComponent.h"
#include "Kismet/GameplayStatics.h"


UBTService_PlayerLocationIfseen::UBTService_PlayerLocationIfseen()
{
    NodeName="PlayerLocationIfseen";
}

void UBTService_PlayerLocationIfseen::TickNode(UBehaviorTreeComponent&OwnerComp,uint8*NodeMemory,float DeltaSeconds)
{
    Super::TickNode(OwnerComp,NodeMemory,DeltaSeconds);
    APawn* PlayerPawn=UGameplayStatics::GetPlayerPawn(GetWorld(),0);
    if(OwnerComp.GetAIOwner()==nullptr)
    {
        return;
    }
    if(OwnerComp.GetAIOwner()->LineOfSightTo(PlayerPawn))
    {
        OwnerComp.GetBlackboardComponent()->SetValueAsObject(GetSelectedBlackboardKey(),PlayerPawn);
    }
    else
    {
        OwnerComp.GetBlackboardComponent()->ClearValue(GetSelectedBlackboardKey());
    }
}
