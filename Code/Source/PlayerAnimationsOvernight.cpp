// Overnight | Niklas Mosbach | PlayerAnimationsOvernight.cpp
// Project revision 17f6467 | Source/ProjectOvernight/Private/PlayerAnimationsOvernight.cpp
// Git attributes this revision to niklasliam. Engine templates and team assets are separate.

#include "PlayerAnimationsOvernight.h"
#include "GameFramework/Character.h"
#include "GameFramework/CharacterMovementComponent.h"
#include "ProjectOvernight/ProjectOvernightCharacter.h"

/// <summary>
/// Will be called, once the animation instance is created.
/// </summary>
void UPlayerAnimationsOvernight::NativeInitializeAnimation()
{
	//Get the character
	PlayerPawn = TryGetPawnOwner();
}

/// <summary>
/// This will be called every frame, as long as the animation is running.
/// </summary>
/// <param name="DeltaSeconds">The time in seconds</param>
void UPlayerAnimationsOvernight::NativeUpdateAnimation(float DeltaSeconds)
{
	Super::NativeUpdateAnimation(DeltaSeconds);

	//Security check for case of non existing pawn
	if (!PlayerPawn)
	{
		PlayerPawn = TryGetPawnOwner();
	}

	//Only continue if possible
	if (!PlayerPawn)
	{
		return;
	}

	//Get the speed of the character
	Speed = PlayerPawn->GetVelocity().Size();

	//Cast the pawn in player character to get access to crouching of player character
	if (AProjectOvernightCharacter* Character = Cast<AProjectOvernightCharacter>(PlayerPawn))
	{
		//Get the crouching status of the player character
		bCrouchIsTrue = Character->bIsCrouching;

		//When crouching is true set value to 200 for animnation blend space
		if (bCrouchIsTrue)
		{
			TargetCrouchValue = DefaultIsCrouchingValue;
		}

		//When crouching is false set the value to 0 for animation blend space
		else
		{
			TargetCrouchValue = DefaultIsNotCrouchingValue;
		}

		//Set a fitting value for the interpolation speed
		CrouchInterpolationSpeed = DefaultCrouchInterpolationSpeed;

		//Interpolate the crouching value to make the process between crouch and uncrouch more natural
		CrouchValue = FMath::FInterpTo(CrouchValue,TargetCrouchValue,DeltaSeconds,CrouchInterpolationSpeed);
	}
}
