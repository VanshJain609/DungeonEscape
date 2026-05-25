// Fill out your copyright notice in the Description page of Project Settings.


#include "CollectableItem.h"

#include "Kismet/GameplayStatics.h"

ACollectableItem::ACollectableItem()
{
	PrimaryActorTick.bCanEverTick = true;

	Tags.Add("CollectableItems");
}

void ACollectableItem::BeginPlay()
{
	Super::BeginPlay();
	
}

void ACollectableItem::Tick(float DeltaTime)
{
	Super::Tick(DeltaTime);

}

