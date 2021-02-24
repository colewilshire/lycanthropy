// Fill out your copyright notice in the Description page of Project Settings.

#pragma once

#include "CoreMinimal.h"
#include "GameFramework/Actor.h"
#include "Components/SkeletalMeshComponent.h"
#include "Weapon.generated.h"

//Weapon states
UENUM(BlueprintType)
enum class EWeaponState : uint8
{
	WS_Swinging,
	WS_Reversal,
	WS_HeavySwing,
	WS_Blocking,
	WS_BlockBreak,
	WS_None
};

// Contains information of a single hitscan weapon linetrace
USTRUCT()
struct FHitTraceInfo
{
	GENERATED_BODY()

public:

	//UPROPERTY()
	//TEnumAsByte<EPhysicalSurface> SurfaceType;

	//UPROPERTY()
	//TEnumAsByte<EFXTypes> FXToPlay;

	UPROPERTY()
	FVector_NetQuantize HitLocation;
};

UCLASS()
class LYCANTHROPY_API AWeapon : public AActor
{
	GENERATED_BODY()
	
public:	
	// Sets default values for this actor's properties
	AWeapon();

	UPROPERTY(EditAnywhere, BlueprintReadOnly, Category = Animations)
	class UAnimMontage* WeaponSwingsMontage;

	UPROPERTY(EditAnywhere, BlueprintReadOnly, Category = Animations)
	class UAnimMontage* WeaponEquipMontage;


	UPROPERTY(EditAnywhere, BlueprintReadOnly, Category = Animations)
	class UAnimMontage* WeaponBlockMontage;

	UPROPERTY(EditAnywhere, BlueprintReadOnly, Category = Animations)
	class UAnimMontage* WeaponHeavySwingMontage;

	UPROPERTY(EditAnywhere, BlueprintReadOnly, Category = Animations)
	class UAnimMontage* RicochetMontage;

	//Deal damage and play attack animation
	void Attack();

	/*Called at the end of the swing animation montage, Stops the tracing process and empties the target list*/
	UFUNCTION(BlueprintCallable, Category = Weapon)
	void AttackEnd();

	/*Holds the current state of the weapon ( Swinging, Reversal, Heavy Swing, Blocking etc)*/
	UPROPERTY(Replicated, BlueprintReadOnly)
	EWeaponState WeaponState;

	//Used to change state of weapon
	void SetWeaponState(EWeaponState NewWeaponState);

	bool CanSwingWeapon();

	//Whether or not tracing should be performed
	UPROPERTY(BlueprintReadWrite, Category = Weapon)
	bool bPerformTracing;

	// toggles tracing on and off
	UFUNCTION(BlueprintCallable, Category = Weapon)
	void ToggleTracing();

	//Whether or not actor is currently attacking
	UPROPERTY(Replicated, BlueprintReadOnly)
	bool bCurrentlySwinging = false;

	//Overlap handling
	UFUNCTION()
	void OnBeginOverlap(UPrimitiveComponent* OverlappedComponent, AActor* OtherActor, UPrimitiveComponent* OtherComp, int32 OtherBodyIndex, bool bFromSweep, const FHitResult& SweepResult);

	UFUNCTION()
	void OnEndOverlap(UPrimitiveComponent* OverlappedComponent, AActor* OtherActor, UPrimitiveComponent* OtherComp, int32 OtherBodyIndex);

	UPROPERTY()
	TArray<ACharacter*> EnemiesHitOnThisSwing;

	UPROPERTY()
	TArray<AActor*> ActorsHitOnThisSwing;

	bool IsSwinging();

	void GetLifetimeReplicatedProps(TArray<FLifetimeProperty>& OutLifetimeProps) const override;

protected:
	// Called when the game starts or when spawned
	virtual void BeginPlay() override;

	UPROPERTY(ReplicatedUsing = OnRep_HitTrace)
	FHitTraceInfo HitTraceInfo;

	UFUNCTION()
	void OnRep_HitTrace();

public:	
	// Called every frame
	virtual void Tick(float DeltaTime) override;

private:
	UPROPERTY(VisibleAnywhere, Category = Weapon)
	USceneComponent* Root;

	UPROPERTY(VisibleAnywhere, Category = Weapon)
	USkeletalMeshComponent* Mesh;

	UPROPERTY(EditAnywhere)
	float MaxRange = 3000.0f;	//About 30 meters

	UPROPERTY(EditAnywhere)
	float Damage = 10.0f;

	UAnimSequence* Anim;
};
