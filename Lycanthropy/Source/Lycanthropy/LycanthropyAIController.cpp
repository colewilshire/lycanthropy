// Fill out your copyright notice in the Description page of Project Settings.


#include "LycanthropyAIController.h"

#include "Kismet/GameplayStatics.h"
#include "BehaviorTree/BlackboardComponent.h"

void ALycanthropyAIController::BeginPlay()
{
	Super::BeginPlay();

	if (GetLocalRole() == ROLE_Authority)
	{
		if (AIBehavior != nullptr)
		{
			RunBehaviorTree(AIBehavior);

			APawn* TargetPawn = UGameplayStatics::GetPlayerPawn(GetWorld(), 0);	//Get position of the first player
			GetBlackboardComponent()->SetValueAsVector(TEXT("PlayerLocation"), TargetPawn->GetActorLocation());

			GetBlackboardComponent()->SetValueAsVector(TEXT("StartLocation"), GetPawn()->GetActorLocation());
		}
	}
}

void ALycanthropyAIController::Tick(float DeltaSeconds)
{
	Super::Tick(DeltaSeconds);

	APawn* TargetPawn = UGameplayStatics::GetPlayerPawn(GetWorld(), 0);	//Get position of the first player

	if (LineOfSightTo(TargetPawn))
	{
		GetBlackboardComponent()->SetValueAsVector(TEXT("PlayerLocation"), TargetPawn->GetActorLocation());
		GetBlackboardComponent()->SetValueAsVector(TEXT("LastKnownPlayerLocation"), TargetPawn->GetActorLocation());
	}
	else
	{
		GetBlackboardComponent()->ClearValue(TEXT("PlayerLocation"));
	}
}