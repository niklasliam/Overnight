// Overnight | Niklas Mosbach | PauseMenuOvernight.h
// Project revision 17f6467 | Source/ProjectOvernight/Private/PauseMenuOvernight.h
// Shared file. Other contributors in this revision: AesirSkadi.
// Changes by teammates are identified below by original line number.
// AesirSkadi | 204, 206

/*****************************************************************************
* Project: Overnight
* File   : PauseMenuOvernight.h
* Author : Niklas Mosbach
*
* Description:
* This header is responsible for the pause menu of the game. It allows the user
* to initialize the game, view the settings and instructions, change the sound
* settings and quiting the game or retuning to the main menu.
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
#include "GameFramework/GameUserSettings.h"
#include "Components/WidgetSwitcher.h"
#include "PauseMenuOvernight.generated.h"


class UButton;
class USlider;
class USoundClass;
class USoundMix;
class AProjectOvernightCharacter;
class UGameInstanceOvernight;

UCLASS()
class UPauseMenuOvernight : public UUserWidget
{
	GENERATED_BODY()

public:

	virtual void NativeConstruct() override;

	UFUNCTION()
	void ActivateDefaultWidget();

protected:

	/// <summary>
	/// The player controller of the game.
	/// </summary>
	UPROPERTY()
	APlayerController* PC = nullptr;

	/// <summary>
	/// The game instance of the game.
	/// </summary>
	UPROPERTY()
	UGameInstanceOvernight* GameInstance = nullptr;

	/// <summary>
	/// The player character of the game.
	/// </summary>
	UPROPERTY()
	AProjectOvernightCharacter* PlayerCharacter = nullptr;

	/// <summary>
	/// For the settings of the game.
	/// </summary>
	UPROPERTY()
	UGameUserSettings* Settings = nullptr;

	/// <summary>
	/// The button for resuming the game.
	/// </summary>
	UPROPERTY(meta = (BindWidget))
	UButton* ResumeButton = nullptr;

	/// <summary>
	/// The button for quitting the game.
	/// </summary>
	UPROPERTY(meta = (BindWidget))
	UButton* QuitButton = nullptr;

	/// <summary>
	/// The button for loading the main menu the game.
	/// </summary>
	UPROPERTY(meta = (BindWidget))
	UButton* MainMenuButton = nullptr;

	/// <summary>
	/// The button for displaying the options menu.
	/// </summary>
	UPROPERTY(meta = (BindWidget))
	UButton* OptionsButton = nullptr;

	/// <summary>
	/// The button for displaying the instructions menu.
	/// </summary>
	UPROPERTY(meta = (BindWidget))
	UButton* InstructionsButton = nullptr;

	/// <summary>
	/// The switcher for the main menu
	/// </summary>
	UPROPERTY(meta = (BindWidget))
	UWidgetSwitcher* MenuSwitcher = nullptr;

	/// <summary>
	/// The slider that manages the game music.
	/// </summary>
	UPROPERTY(meta = (BindWidget))
	USlider* MusicSlider = nullptr;

	/// <summary>
	/// The slider that manages the game speech.
	/// </summary>
	UPROPERTY(meta = (BindWidget))
	USlider* SpeechSlider = nullptr;

	/// <summary>
	/// The slider that manages the game SFX.
	/// </summary>
	UPROPERTY(meta = (BindWidget))
	USlider* SFXSlider = nullptr;

	/// <summary>
	/// The music sound class of the game.
	/// </summary>
	UPROPERTY(EditDefaultsOnly, Category = "Audio-Class")
	USoundClass* MusicSoundClass = nullptr;

	/// <summary>
	/// The music sound mix of the game.
	/// </summary>
	UPROPERTY(EditDefaultsOnly, Category = "Audio-Mix")
	USoundMix* MusicSoundMix = nullptr;

	/// <summary>
	/// The speech sound class of the game.
	/// </summary>
	UPROPERTY(EditDefaultsOnly, Category = "Audio-Class")
	USoundClass* SpeechSoundClass = nullptr;

	/// <summary>
	/// The speech sound mix of the game.
	/// </summary>
	UPROPERTY(EditDefaultsOnly, Category = "Audio-Mix")
	USoundMix* SpeechSoundMix = nullptr;

	/// <summary>
	/// The SFX sound class of the game.
	/// </summary>
	UPROPERTY(EditDefaultsOnly, Category = "Audio-Class")
	USoundClass* SFXClass = nullptr;

	/// <summary>
	/// The SFX sound mix of the game.
	/// </summary>
	UPROPERTY(EditDefaultsOnly, Category = "Audio-Mix")
	USoundMix* SFXMix = nullptr;

	/// <summary>
	/// The back button for returning to the pause menu
	/// </summary>
	UPROPERTY(meta = (BindWidget))
	UButton* BackButton = nullptr;

	/// <summary>
	/// The instructions back button for returning to the pause menu
	/// </summary>
	UPROPERTY(meta = (BindWidget))
	UButton* InstructionsBackButton = nullptr;

	/// <summary>
	/// The button for comfirming returning to the main menu.
	/// </summary>
	UPROPERTY(meta = (BindWidget))
	UButton* YesButton = nullptr;

	/// <summary>
	/// The button for returning to the pause menu.
	/// </summary>
	UPROPERTY(meta = (BindWidget))
	UButton* NoButton = nullptr;

	/// <summary>
	/// The button for comfirming to quit the game.
	/// </summary>
	UPROPERTY(meta = (BindWidget))
	UButton* YesQuitButton = nullptr;

	/// <summary>
	/// The button for returning to the pause menu.
	/// </summary>
	UPROPERTY(meta = (BindWidget))
	UButton* NoQuitButton = nullptr;

	/// <summary>
	/// For the value 0.
	/// </summary>
	const float ValueZero = 0.0f;
	/// <summary>
	/// For the slider min value (never 0 so sound won't actually stop).
	/// </summary>
	const float SliderMin = 0.00000001f;
	/// <summary>
	/// For the value 1.
	/// </summary>
	const float ValueOne = 1.0f;
	/// <summary>
	/// For the first widget.
	/// </summary>
	const int32 FirstWidget = 0;
	/// <summary>
	/// For the second widget.
	/// </summary>
	const int32 SecondWidget = 1;
	/// <summary>
	/// For the third widget.
	/// </summary>
	const int32 ThirdWidget = 2;
	/// <summary>
	/// For the fourth widget.
	/// </summary>
	const int32 FourthWidget = 3;
	/// <summary>
	/// For the fourth widget.
	/// </summary>
	const int32 FifthWidget = 4;

	/// <summary>
	/// Constants for literals:
	/// </summary>
	inline static const TCHAR* MenuSwitcherError = TEXT("Menu switcher couldn't be found");
	inline static const TCHAR* MasterSoundMixError = TEXT("Master sound mix couldn't be found");
	inline static const TCHAR* SpeechSoundMixError = TEXT("Speech sound mix couldn't be found");
	inline static const TCHAR* SFXSoundMixError = TEXT("SFX sound mix couldn't be found");
	inline static const TCHAR* GameInstanceError = TEXT("Game instance couldn't be found");
	inline static const TCHAR* PlayerControllerError = TEXT("Playercontroller couldn't be found");
	inline static const TCHAR* ResumeButtonError = TEXT("Resume button couldn't be found");
	inline static const TCHAR* QuitButtonError = TEXT("Quit button couldn't be found");
	inline static const TCHAR* MainMenuButtonError = TEXT("Main menu button couldn't be found");
	inline static const TCHAR* OptionsButtonError = TEXT("Options button couldn't be found");
	inline static const TCHAR* InstructionsButtonError = TEXT("Instructions button couldn't be found");
	inline static const TCHAR* BackButtonError = TEXT("Back menu button couldn't be found");
	inline static const TCHAR* YesButtonError = TEXT("Yes button couldn't be found");
	inline static const TCHAR* NoButtonError = TEXT("No menu button couldn't be found");
	inline static const TCHAR* YesQuitButtonError = TEXT("Yes quit button couldn't be found");
	inline static const TCHAR* NoQuitButtonError = TEXT("No quit menu button couldn't be found");
	inline static const TCHAR* VolumeSliderError = TEXT("Volume Slider couldn't be found");
	inline static const TCHAR* SpeechSliderError = TEXT("Speech Slider couldn't be found");
	inline static const TCHAR* SFXSliderError = TEXT("SFX Slider couldn't be found");
	inline static const TCHAR* PlayerCharacterError = TEXT("Player character couldn't be found");
	inline static const TCHAR* SFXComponentError = TEXT("An essential component for the SFX handeling is missing");
	inline static const TCHAR* SpeechComponentError = TEXT("An essential component for the speech handeling is missing");
	inline static const TCHAR* MusicComponentError = TEXT("An essential component for the music handeling is missing");
	const FName MainMenu = "L_MainMenu";


	UFUNCTION()
	void OnResumeClicked();

	UFUNCTION()
	void OnQuitClicked();

	UFUNCTION()
	void OnMainMenuClicked();

	UFUNCTION()
	void OnOptionsClicked();

	UFUNCTION()
	void OnInstructionsClicked();

	UFUNCTION()
	void OnMusicVolumeChanged(float Value);

	UFUNCTION()
	void OnSpeechVolumeChanged(float Value);

	UFUNCTION()
	void OnSFXVolumeChanged(float Value);

	UFUNCTION()
	void OnBackClicked();

	UFUNCTION()
	void OnYesClicked();

	UFUNCTION()
	void OnNoClicked();

	UFUNCTION()
	void OnYesQuitClicked();

	UFUNCTION()
	void OnNoQuitClicked();	
};
