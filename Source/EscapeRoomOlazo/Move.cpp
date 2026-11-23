// Fill out your copyright notice in the Description page of Project Settings.


#include "Move.h"

// Sets default values for this component's properties
UMove::UMove()
{
	// Set this component to be initialized when the game starts, and to be ticked every frame.  You can turn these features
	// off to improve performance if you don't need them.
	PrimaryComponentTick.bCanEverTick = true;

	// ...
}


// Called when the game starts
void UMove::BeginPlay()
{
	Super::BeginPlay();

	startLocation = GetOwner()->GetActorLocation();
	SetShouldMove(false);
	// ...
	
}


// Called every frame
void UMove::TickComponent(float DeltaTime, ELevelTick TickType, FActorComponentTickFunction* ThisTickFunction)
{
	Super::TickComponent(DeltaTime, TickType, ThisTickFunction);

	if (!reachTarget)
	{
		FVector currentLocation = GetOwner()->GetActorLocation();	
		speed = moveOffSet.Length() / moveTime;

		FVector newLocation = FMath::VInterpConstantTo(currentLocation,
			targetLocation, DeltaTime, speed);
		GetOwner()->SetActorLocation(newLocation);
	}
}

void UMove::SetShouldMove(bool moveValue)
{
	ShouldMove = moveValue;
	if (ShouldMove)
	{
		targetLocation = startLocation + moveOffSet;
	}
	else
	{
		targetLocation = startLocation;
	}
}

bool UMove::GetShouldMOve() const
{
	return ShouldMove;
}

