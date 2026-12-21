// Overnight | Niklas Mosbach | PlayerAnimationsOvernight.h
// Project revision 17f6467 | Source/ProjectOvernight/Private/PlayerAnimationsOvernight.h
// Git attributes this revision to niklasliam. Engine templates and team assets are separate.

/*****************************************************************************
* Project: Overnight
* File   : PlayerAnimationsOvernight.h
* Author : Niklas Mosbach
*
* Description:
* This header is responsible for handeling the animations of the player character.
* First it will try to get access to the player pawn and get the speed of the character.
* It will check for crouching and if the player crouches it will interpolate,
* to make the process between the crouching look more natural.
*
* These coded instructions, statements, and computer programs contain
* proprietary information of the author and are protected by Federal
* copyright law. They may not be disclosed to third parties or copied
* or duplicated in any form, in whole or in part, without the prior
* written consent of the author.
******************************************************************************/


#pragma once

#include "CoreMinimal.h"
#include "Animation/AnimInstance.h"
#include "PlayerAnimationsOvernight.generated.h"

UCLASS()
class UPlayerAnimationsOvernight : public UAnimInstance
{
	GENERATED_BODY()


public:

	UFUNCTION()
	virtual void NativeInitializeAnimation() override;

	UFUNCTION()
	virtual void NativeUpdateAnimation(float DeltaSeconds) override;

protected:

	/// <summary>
	/// The speed of the character.
	/// </summary>
	UPROPERTY(EditAnywhere, BlueprintReadOnly, Category = "Animation")
	float Speed = 0.0f;

	/// <summary>
	/// To check if the player character is crouching.
	/// </summary>
	UPROPERTY(EditAnywhere, BlueprintReadOnly, Category = "Animation")
	bool bCrouchIsTrue = false;

	/// <summary>
	/// The crouch value that will need to be interpolated.
	/// </summary>
	UPROPERTY(EditAnywhere, BlueprintReadOnly, Category = "Animation")
	float CrouchValue = 0.0f;

	/// <summary>
	/// The target crouch value for the animation blend space, wich determines the animation crouch.
	/// </summary>
	UPROPERTY(EditDefaultsOnly, Category = "Movement")
	float TargetCrouchValue = 0.0f;

	/// <summary>
	/// The speed for the crouch interpolation.
	/// </summary>
	UPROPERTY(EditDefaultsOnly, Category = "Movement")
	float CrouchInterpolationSpeed = 0.0f;

	/// <summary>
	/// The default value for when the player is crouching.
	/// </summary>
	const float DefaultIsCrouchingValue = 200.0f;
	/// <summary>
	/// The default value for when the player is not crouching.
	/// </summary>
	const float DefaultIsNotCrouchingValue = 0.0f;
	/// <summary>
	/// The default value for the crouch interpolation speed.
	/// </summary>
	const float DefaultCrouchInterpolationSpeed = 8.0f;

private:

	/// <summary>
	/// The player pawn that is needed for the animations.
	/// </summary>
	APawn* PlayerPawn;
};
