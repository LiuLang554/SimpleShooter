// Fill out your copyright notice in the Description page of Project Settings.


#include "BBTTask_ClearBlackboardBase.h"
#include "BehaviorTree/BlackboardComponent.h"


UBBTTask_ClearBlackboardBase::UBBTTask_ClearBlackboardBase()
{
    NodeName="Clear Value";
}

EBTNodeResult::Type UBBTTask_ClearBlackboardBase::ExecuteTask(UBehaviorTreeComponent& OwnerComp,uint8* NodeMemory)
{
    Super::ExecuteTask(OwnerComp,NodeMemory);
    OwnerComp.GetBlackboardComponent()->ClearValue(TEXT("LastLocation"));
    return EBTNodeResult::Succeeded;
}
