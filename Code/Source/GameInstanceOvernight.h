// Overnight | Niklas Mosbach | GameInstanceOvernight.h
// Project revision 17f6467 | Source/ProjectOvernight/Private/GameInstanceOvernight.h
// Shared file. Other contributors in this revision: BigMoneyMichael.
// Changes by teammates are identified below by original line number.
// BigMoneyMichael | 29-31

/*****************************************************************************
* Project: Overnight
* File   : GameInstanceOvernight.h
* Author : Niklas Mosbach
*
* Description:
* This header is responsible for managing the sound values for the sliders,
* throughout all levels, so they are identical even if the levels differ.
*
* These coded instructions, statements, and computer programs contain
* proprietary information of the author and are protected by Federal
* copyright law. They may not be disclosed to third parties or copied
* or duplicated in any form, in whole or in part, without the prior
* written consent of the author.
******************************************************************************/

#pragma once

#include "CoreMinimal.h"
#include "Engine/GameInstance.h"
#include "GameInstanceOvernight.generated.h"

UCLASS()
class UGameInstanceOvernight : public UGameInstance
{
	GENERATED_BODY()

public:
	DECLARE_MULTICAST_DELEGATE(FOnUberCalled);
	FOnUberCalled OnUberCalledDelegate;


	/// <summary>
	/// The value for the music of the game.
	/// </summary>
	UPROPERTY(EditAnywhere, BlueprintReadWrite, Category = "Audio")
	float MusicVolume = 0.4f;

	/// <summary>
	/// The value for the speech of the game.
	/// </summary>
	UPROPERTY(EditAnywhere, BlueprintReadWrite, Category = "Audio")
	float SpeechVolume = 1.0f;

	/// <summary>
	/// The value for the SFX of the game.
	/// </summary>
	UPROPERTY(EditAnywhere, BlueprintReadWrite, Category = "Audio")
	float SFXVolume = 1.0f;
};
