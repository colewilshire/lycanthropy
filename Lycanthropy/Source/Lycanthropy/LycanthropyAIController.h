// Fill out your copyright notice in the Description page of Project Settings.

#pragma once

#include "CoreMinimal.h"
#include "AIController.h"
#include "LycanthropyAIController.generated.h"

/**
 * 
 */
UCLASS()
class LYCANTHROPY_API ALycanthropyAIController : public AAIController
{
	GENERATED_BODY()
	
protected:
	virtual void BeginPlay() override;
};
