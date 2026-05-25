// Fill out your copyright notice in the Description page of Project Settings.


#include "Mover.h"

#include "Kismet/GameplayStatics.h"
#include "Math/UnrealMathUtility.h"
#include "Components/AudioComponent.h"

// Sets default values for this component's properties
UMover::UMover()
{
	// Set this component to be initialized when the game starts, and to be ticked every frame.  You can turn these features
	// off to improve performance if you don't need them.
	PrimaryComponentTick.bCanEverTick = true;

	MovementAudioSound = CreateDefaultSubobject<UAudioComponent>(TEXT("Movement Audio Sound"));
	MovementAudioSound->bAutoActivate = false;

	// ...
}

// Called when the game starts
void UMover::BeginPlay()
{
	Super::BeginPlay();

	UE_LOG(LogTemp, Display, TEXT("Name is %s"), *GetOwner()->GetActorNameOrLabel());

	StartLocation = GetOwner()->GetActorLocation();
	SetShouldMove(false);

	if (MovementAudioSound)
	{
		MovementAudioSound->SetSound(MoveActivateSound);
	}
	
}

// Called every frame
void UMover::TickComponent(float DeltaTime, ELevelTick TickType, FActorComponentTickFunction* ThisTickFunction)
{
	Super::TickComponent(DeltaTime, TickType, ThisTickFunction);
	
	// To get the location of the owner actor
	FVector CurrentLocation = GetOwner()->GetActorLocation();

	ReachedTarget = CurrentLocation.Equals(TargetLocation);

	if (!ReachedTarget)
	{
		//To calculate the speed what we did is we divided moveoffset length by move time
		float Speed = MoveOffset.Length() / MoveTime;
	
		//To get the new location and reason behind using FMath is to set a target location and to move the door 
		FVector NewLocation = FMath::VInterpConstantTo(CurrentLocation, TargetLocation, DeltaTime, Speed);
	
		GetOwner()->SetActorLocation(NewLocation);

		if (NewLocation.Equals(TargetLocation, 1.0f))
		{
			if (ShouldMove && MovementAudioSound)
			{
				MovementAudioSound->Stop();
			}
		}
	}
}

bool UMover::GetShouldMove()
{
	return ShouldMove;
}

void UMover::SetShouldMove(bool NewShouldMove)
{
	ShouldMove = NewShouldMove;

	if (ShouldMove)
	{
		// TargetLocation is start location + move off set
		TargetLocation = StartLocation + MoveOffset; 
	}
	else
	{
		// TargetLocation is start location
		TargetLocation = StartLocation;
	}
	if (ShouldMove && MovementAudioSound)
	{
		MovementAudioSound->Play();
	}
} 