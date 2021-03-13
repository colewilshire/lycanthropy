// Fill out your copyright notice in the Description page of Project Settings.


#include "LycanthropyAIController.h"

#include "Kismet/GameplayStatics.h"

#include "LycanthropyCharacter.h"

void ALycanthropyAIController::BeginPlay()
{
	Super::BeginPlay();

	GEngine->AddOnScreenDebugMessage(-1, 5.0f, FColor::Red, "AI Controller responding.");
}

void ALycanthropyAIController::Tick(float DeltaSeconds)
{
	Super::Tick(DeltaSeconds);

	APawn* PlayerPawn = UGameplayStatics::GetPlayerPawn(GetWorld(), 0);	//Get positions of the first player
	SetFocus(PlayerPawn);	//Make AI look at the player pawn

	MoveToActor(PlayerPawn, 200);	//Move to within 2 meters of actor
}