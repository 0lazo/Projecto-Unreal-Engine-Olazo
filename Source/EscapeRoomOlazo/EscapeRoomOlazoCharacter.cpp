// Copyright Epic Games, Inc. All Rights Reserved.

#include "EscapeRoomOlazoCharacter.h"
#include "Animation/AnimInstance.h"
#include "Camera/CameraComponent.h"
#include "Components/CapsuleComponent.h"
#include "Components/SkeletalMeshComponent.h"
#include "EnhancedInputComponent.h"
#include "InputActionValue.h"
#include "GameFramework/CharacterMovementComponent.h"
#include "EscapeRoomOlazo.h"

AEscapeRoomOlazoCharacter::AEscapeRoomOlazoCharacter()
{
	// Set size for collision capsule
	GetCapsuleComponent()->InitCapsuleSize(55.f, 96.0f);
	
	// Create the first person mesh that will be viewed only by this character's owner
	FirstPersonMesh = CreateDefaultSubobject<USkeletalMeshComponent>(TEXT("First Person Mesh"));

	FirstPersonMesh->SetupAttachment(GetMesh());
	FirstPersonMesh->SetOnlyOwnerSee(true);
	FirstPersonMesh->FirstPersonPrimitiveType = EFirstPersonPrimitiveType::FirstPerson;
	FirstPersonMesh->SetCollisionProfileName(FName("NoCollision"));

	// Create the Camera Component	
	FirstPersonCameraComponent = CreateDefaultSubobject<UCameraComponent>(TEXT("First Person Camera"));
	FirstPersonCameraComponent->SetupAttachment(FirstPersonMesh, FName("head"));
	FirstPersonCameraComponent->SetRelativeLocationAndRotation(FVector(-2.8f, 5.89f, 0.0f), FRotator(0.0f, 90.0f, -90.0f));
	FirstPersonCameraComponent->bUsePawnControlRotation = true;
	FirstPersonCameraComponent->bEnableFirstPersonFieldOfView = true;
	FirstPersonCameraComponent->bEnableFirstPersonScale = true;
	FirstPersonCameraComponent->FirstPersonFieldOfView = 70.0f;
	FirstPersonCameraComponent->FirstPersonScale = 0.6f;

	// configure the character comps
	GetMesh()->SetOwnerNoSee(true);
	GetMesh()->FirstPersonPrimitiveType = EFirstPersonPrimitiveType::WorldSpaceRepresentation;

	GetCapsuleComponent()->SetCapsuleSize(34.0f, 96.0f);

	// Configure character movement
	GetCharacterMovement()->BrakingDecelerationFalling = 1500.0f;
	GetCharacterMovement()->AirControl = 0.5f;
}

void AEscapeRoomOlazoCharacter::SetupPlayerInputComponent(UInputComponent* PlayerInputComponent)
{	
	// Set up action bindings
	if (UEnhancedInputComponent* EnhancedInputComponent = Cast<UEnhancedInputComponent>(PlayerInputComponent))
	{
		// Jumping
		EnhancedInputComponent->BindAction(JumpAction, ETriggerEvent::Started, this, &AEscapeRoomOlazoCharacter::DoJumpStart);
		EnhancedInputComponent->BindAction(JumpAction, ETriggerEvent::Completed, this, &AEscapeRoomOlazoCharacter::DoJumpEnd);

		// Moving
		EnhancedInputComponent->BindAction(MoveAction, ETriggerEvent::Triggered, this, &AEscapeRoomOlazoCharacter::MoveInput);

		// Looking/Aiming
		EnhancedInputComponent->BindAction(LookAction, ETriggerEvent::Triggered, this, &AEscapeRoomOlazoCharacter::LookInput);
		EnhancedInputComponent->BindAction(MouseLookAction, ETriggerEvent::Triggered, this, &AEscapeRoomOlazoCharacter::LookInput);

		EnhancedInputComponent->BindAction(Interact, ETriggerEvent::Triggered, this, &AEscapeRoomOlazoCharacter::DoInteract);
	}
	else
	{
		UE_LOG(LogEscapeRoomOlazo, Error, TEXT("'%s' Failed to find an Enhanced Input Component! This template is built to use the Enhanced Input system. If you intend to use the legacy system, then you will need to update this C++ file."), *GetNameSafe(this));
	}
}


void AEscapeRoomOlazoCharacter::MoveInput(const FInputActionValue& Value)
{
	// get the Vector2D move axis
	FVector2D MovementVector = Value.Get<FVector2D>();

	// pass the axis values to the move input
	DoMove(MovementVector.X, MovementVector.Y);

}

void AEscapeRoomOlazoCharacter::LookInput(const FInputActionValue& Value)
{
	// get the Vector2D look axis
	FVector2D LookAxisVector = Value.Get<FVector2D>();

	// pass the axis values to the aim input
	DoAim(LookAxisVector.X, LookAxisVector.Y);

}

void AEscapeRoomOlazoCharacter::DoAim(float Yaw, float Pitch)
{
	if (GetController())
	{
		// pass the rotation inputs
		AddControllerYawInput(Yaw);
		AddControllerPitchInput(Pitch);
	}
}

void AEscapeRoomOlazoCharacter::DoMove(float Right, float Forward)
{
	if (GetController())
	{
		// pass the move inputs
		AddMovementInput(GetActorRightVector(), Right);
		AddMovementInput(GetActorForwardVector(), Forward);
	}
}

void AEscapeRoomOlazoCharacter::DoJumpStart()
{
	// pass Jump to the character
	Jump();
}

void AEscapeRoomOlazoCharacter::DoJumpEnd()
{
	// pass StopJumping to the character
	StopJumping();
}

void AEscapeRoomOlazoCharacter::DoInteract()
{
	FVector start = FirstPersonCameraComponent->GetComponentLocation();
	FVector end = start + (FirstPersonCameraComponent->GetForwardVector() * 300);

	DrawDebugLine(GetWorld(), start, end, FColor::Red, false, 5);

	FCollisionShape interactSphere = FCollisionShape::MakeSphere(25);
	DrawDebugSphere(GetWorld(), end, 25, 10, FColor::Blue, false, 5);

	FHitResult hit;
	bool hashit = GetWorld()->SweepSingleByChannel(hit, start, end, FQuat::Identity, ECC_GameTraceChannel2, interactSphere);

	if (hashit)
	{
		AActor* hitActor = hit.GetActor();
		if (hitActor->ActorHasTag("CollectiableItem"))
		{
			ACollectableObject* currentItem = Cast<ACollectableObject>(hitActor);
			if (currentItem)
			{
				Inventory.Add(currentItem->itemName);
				currentItem->Destroy();
			}
		}
		else if (hitActor->ActorHasTag("Lock"))
		{
			ALock* lockItem = Cast<ALock>(hitActor);
			if (lockItem)
			{
				if (!lockItem->GetIsKeyPlaced())
				{
					int32 itemRemove = Inventory.RemoveSingle(lockItem->keyItemName);
					if (itemRemove)
					{
						lockItem->SetIsKeyPlaced(true);
					}
				}
				else
				{
					Inventory.Add(lockItem->keyItemName);
					lockItem->SetIsKeyPlaced(false);
				}
			}
		}
	}
}
