// Overnight | Niklas Mosbach | StartSequenceOvernight.h
// Project revision 17f6467 | Source/ProjectOvernight/Private/StartSequenceOvernight.h
// Git attributes this revision to niklasliam. Engine templates and team assets are separate.

/*****************************************************************************
* Project: Overnight
* File   : StartSequenceOvernight.h
* Author : Niklas Mosbach
*
* Description:
* This header is responsible for the starting sequence of the game. The sequence
* starts with a fade and will show a total of 4 images with audible dialog.
* After the last Image the screen will turn dark and the actual game will load and
* initialize.
*
* These coded instructions, statements, and computer programs contain
* proprietary information of the author and are protected by Federal
* copyright law. They may not be disclosed to third parties or copied
* or duplicated in any form, in whole or in part, without the prior
* written consent of the author.
******************************************************************************/

#pragma once

#include "CoreMinimal.h"
#include "Blueprint/UserWidget.h"
#include "Components/WidgetSwitcher.h"
#include "Sound/SoundBase.h"
#include "Components/Image.h"
#include "StartSequenceOvernight.generated.h"

UCLASS()
class UStartSequenceOvernight : public UUserWidget
{
	GENERATED_BODY()

public:

	virtual void NativeConstruct() override;

protected:

	/// <summary>
	/// The main switcher of the main menu.
	/// </summary>
	UPROPERTY(meta = (BindWidget))
	UWidgetSwitcher* MainSwitcher = nullptr;

	/// <summary>
	/// The background music.
	/// </summary>
	UPROPERTY(EditAnywhere, BlueprintReadWrite)
	USoundBase* BackgroundMusic;

	/// <summary>
	/// The audio component for the background music.
	/// </summary>
	UPROPERTY()
	UAudioComponent* BackgroundMusicComponent;

	/// <summary>
	/// The first dialog audio.
	/// </summary>
	UPROPERTY(EditAnywhere, BlueprintReadWrite)
	USoundBase* FirstDialog;

	/// <summary>
	/// The second dialog audio.
	/// </summary>
	UPROPERTY(EditAnywhere, BlueprintReadWrite)
	USoundBase* SecondDialog;

	/// <summary>
	/// The first image.
	/// </summary>
	UPROPERTY(meta = (BindWidget))
	UImage* FirstImage;

	/// <summary>
	/// The fourth image.
    /// </summary>
	UPROPERTY(meta = (BindWidget))
	UImage* FourthImage;

	/// <summary>
	/// The waiting timer.
	/// </summary>
	FTimerHandle WaitTimerHandle;

	//The current value for the opacity
	float CurrentOpacity = 0.0f;
	//The value for steps between fades
	float FadeStep = 0.00f;
	//The interval for the fade
	float FadeInterval = 0.0f;

	/// <summary>
	/// The value for the default widget.
	/// </summary>
	const int32 DefaultWidget = 0;
	/// <summary>
	/// The value for the second widget.
	/// </summary>
	const int32 SecondWidget = 1;
	/// <summary>
	/// The value for the third widget.
	/// </summary>
	const int32 ThirdWidget = 2;
	/// <summary>
	/// The value for the fourth widget.
	/// </summary>
	const int32 FourthWidget = 3;
	/// <summary>
	/// The value for 0.
	/// </summary>
	const float ValueZero = 0.0f;
	/// <summary>
	/// The value for the music volume.
	/// </summary>
	const float MusicVolumeValue = 0.07f;
	/// <summary>
	/// The value for the music fade.
	/// </summary>
	const float MusicFadeValue = 4.0f;
	/// <summary>
	/// The value for 0.
	/// </summary>
	const float FloatValueZero = 0.0f;
	/// <summary>
	/// The value for 0.5.
	/// </summary>
	const float ValueZeroFive = 0.5f;
	/// <summary>
	/// The value for 1.
	/// </summary>
	const float ValueOne = 1.0f;
	/// <summary>
	/// The value for 3.
	/// </summary>
	const float ValueThree = 3.0f;
	/// <summary>
	/// The value for 5.
	/// </summary>
	const float ValueFive = 5.0f;
	/// <summary>
	/// The value for 6.
	/// </summary>
	const float ValueSix = 6.0f;
	/// <summary>
	/// The value for 47.
	/// </summary>
	const float ValueFourtySeven = 47.0f;

	/// <summary>
	/// Constants for literals:
	/// </summary>
	inline static const TCHAR* MainSwitcherError = TEXT("Main switcher couldn't be found");
	inline static const TCHAR* FirstImageError = TEXT("First image couldn't be found");
	inline static const TCHAR* FourthImageError = TEXT("Fourth image couldn't be found");
	inline static const TCHAR* BackgroundMusicError = TEXT("Background music component couldn't be found");
	inline static const TCHAR* FirstDialogError = TEXT("First dialog couldn't be found");
	inline static const TCHAR* SecondDialogError = TEXT("Second dialog couldn't be found");
	const FName LevelName = "L_Openworld";

	UFUNCTION()
	void InitiateFirstSequence();

	UFUNCTION()
	void InitiateSecondSequence();

	UFUNCTION()
	void InitiateThirdSequence();

	UFUNCTION()
	void InitiateFourthSequence();

	UFUNCTION()
	void InitiateEndSequence();

	UFUNCTION()
	void LoadLevel();
};
