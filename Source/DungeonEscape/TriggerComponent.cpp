// Fill out your copyright notice in the Description page of Project Settings.


#include "TriggerComponent.h"

#include "Kismet/GameplayStatics.h"

UTriggerComponent::UTriggerComponent()
{
	PrimaryComponentTick.bCanEverTick = true;
}

void UTriggerComponent::BeginPlay()
{
	Super::BeginPlay();

	if (MoverActor)
	{
		Mover = MoverActor->FindComponentByClass<UMover>();
		if (Mover)
		{
			UE_LOG(LogTemp, Display, TEXT("MoverComponent found"));
		
		}
		else
		{
			UE_LOG(LogTemp, Display, TEXT("MoverComponent not found"));
		}
	}
	else
	{
		UE_LOG(LogTemp, Display, TEXT("Mover Actor is nullptr"));
	}
	
	if (IsPressurePlate)
	{
		OnComponentBeginOverlap.AddDynamic(this, &UTriggerComponent::OnOverlapBegin);
		OnComponentEndOverlap.AddDynamic(this, &UTriggerComponent::OnOverlapEnd);
	}
}

void UTriggerComponent::TickComponent(float DeltaTime, ELevelTick TickType,
	FActorComponentTickFunction* ThisTickFunction)
{
	Super::TickComponent(DeltaTime, TickType, ThisTickFunction);
}

void UTriggerComponent::Trigger(bool NewTriggerValue)
{
	IsTriggered = NewTriggerValue;
	if (Mover)
	{
		Mover->SetShouldMove(IsTriggered);
	}
	else
	{
		UE_LOG(LogTemp, Display, TEXT("%s doesn't have a mover to trigger"), *GetOwner()->GetActorNameOrLabel());
	}
	if (TriggerSound)
	{
		UGameplayStatics::PlaySoundAtLocation(this, TriggerSound, GetOwner()->GetActorLocation());
	}
}
void UTriggerComponent::OnOverlapBegin(UPrimitiveComponent* OverlappedComp, AActor* OtherActor,
	UPrimitiveComponent* OtherComp, int32 OtherIndex, bool bFromSweep, const FHitResult& SweepResult)
{
	if (OtherActor && OtherActor->ActorHasTag("PressurePlateActivator") )
	{
		ActivatorCount++;
		if (!IsTriggered)
		{
			Trigger(true);	
		}
	}
}

void UTriggerComponent::OnOverlapEnd(UPrimitiveComponent* OverlappedComp, AActor* OtherActor,
	UPrimitiveComponent* OtherComp, int32 OtherIndex)
{
	if (OtherActor && OtherActor->ActorHasTag("PressurePlateActivator") )
	{
		ActivatorCount--;
		if (IsTriggered && ActivatorCount == 0)
		{
			Trigger(false);	
		}
	}
}