// Fill out your copyright notice in the Description page of Project Settings.


#include "LycanthropyAIController.h"

#include "Kismet/GameplayStatics.h"

void ALycanthropyAIController::BeginPlay()
{
	Super::BeginPlay();

	APawn* PlayerPawn = UGameplayStatics::GetPlayerPawn(GetWorld(), 0);	//Get positions of the first player
	SetFocus(PlayerPawn);	//Make AI look at the player pawn
}