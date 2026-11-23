// Fill out your copyright notice in the Description page of Project Settings.


#include "TriggerComponent.h"

UTriggerComponent::UTriggerComponent()
{
	PrimaryComponentTick.bCanEverTick = true;
}

void UTriggerComponent::BeginPlay()
{
	Super::BeginPlay();
	if (moveActor != nullptr)
	{
		moveComponent = moveActor->FindComponentByClass<UMove>();
	}
	else
	{
		UE_LOG(LogTemp, Error, TEXT("Move component is null"));
	}

	if (isPreassurePlate)
	{
		OnComponentBeginOverlap.AddDynamic(this, &UTriggerComponent::OnOverLapBegin);
		OnComponentEndOverlap.AddDynamic(this, &UTriggerComponent::OnOverLapEnd);
	}
}

void UTriggerComponent::TickComponent(float DeltaTime, ELevelTick TickType, FActorComponentTickFunction* ThisTickFunction)
{
	Super::TickComponent(DeltaTime, TickType, ThisTickFunction);
}

void UTriggerComponent::Trigger(bool triggerValue)
{
	isTriggered = triggerValue;
	if (moveComponent)
	{
		moveComponent->SetShouldMove(isTriggered);
	}
}

void UTriggerComponent::OnOverLapBegin(UPrimitiveComponent* OverlappedComponent, AActor* OtherActor, UPrimitiveComponent* OtherComp, int32 OtherBodyIndex, bool bFromSweep, const FHitResult& SweepResult)
{
	if (OtherActor && OtherActor->ActorHasTag("Player"))
	{
		activatorCount++;
		if (!isTriggered && activatorCount == 1)
		{
			Trigger(true);
		}
		UE_LOG(LogTemp, Display, TEXT("On player Overlap"));
	}
}

void UTriggerComponent::OnOverLapEnd(UPrimitiveComponent* OverlappedComponent, AActor* OtherActor, UPrimitiveComponent* OtherComp, int32 OtherBodyIndex)
{
	if(OtherActor && OtherActor->ActorHasTag("Player"))
	{
		activatorCount--;
		if (isTriggered && activatorCount == 0)
		{
			Trigger(false);
		}
		UE_LOG(LogTemp, Display, TEXT("On player End Overlap"));
	}
}
