// Fill out your copyright notice in the Description page of Project Settings.


#include "Weapon.h"
#include "Components/SkeletalMeshComponent.h"
#include "DrawDebugHelpers.h"

// Sets default values
AWeapon::AWeapon()
{
 	// Set this actor to call Tick() every frame.  You can turn this off to improve performance if you don't need it.
	PrimaryActorTick.bCanEverTick = true;

	Root = CreateDefaultSubobject<USceneComponent>(TEXT("Root"));
	SetRootComponent(Root);

	Mesh = CreateDefaultSubobject<USkeletalMeshComponent>(TEXT("Mesh"));
	Mesh->SetupAttachment(Root);
}

//Deal damage and play attack animation
void AWeapon::Attack()
{
	UE_LOG(LogTemp, Warning, TEXT("You've attacked."));

	//Get controller of Weapon's owning actor
	APawn* OwnerPawn = Cast<APawn>(GetOwner());	//Cast owner to Pawn, as the Weapon doesn't know it's owner type
	if (OwnerPawn == nullptr) return;
	AController* OwnerController = OwnerPawn->GetController();
	if (OwnerController == nullptr) return;

	//Get viewpoint of Weapon's owning actor
	FVector Location;
	FRotator Rotation;
	//OwnerController->GetActorEyesViewPoint(Location, Rotation);
	OwnerController->GetPlayerViewPoint(Location, Rotation);
	Location.X += 350;	//Makes camera's logical position just barely sticking out of the front of the model

	FVector End = Location + Rotation.Vector() * MaxRange;
	//FVector End = Location * MaxRange;
	//FVector End = Rotation.Vector() * MaxRange;

	FHitResult Hit;
	bool bSuccess = GetWorld()->LineTraceSingleByChannel(Hit, Location, End, ECollisionChannel::ECC_GameTraceChannel1);
	if (bSuccess)
	{
		FVector AttackDirection = -Rotation.Vector();
		DrawDebugPoint(GetWorld(), Hit.Location, 20, FColor::Red, true);
		
		AActor* HitActor = Hit.GetActor();
		if (HitActor != nullptr)
		{
			FPointDamageEvent DamageEvent(Damage, Hit, AttackDirection, nullptr);
			HitActor->TakeDamage(Damage, DamageEvent, OwnerController, this);
		}
	}
}

// Called when the game starts or when spawned
void AWeapon::BeginPlay()
{
	Super::BeginPlay();
	
}

// Called every frame
void AWeapon::Tick(float DeltaTime)
{
	Super::Tick(DeltaTime);

}
