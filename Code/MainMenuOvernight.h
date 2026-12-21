// Overnight | Niklas Mosbach | MainMenuOvernight.h
// Project revision 17f6467 | Source/ProjectOvernight/Private/MainMenuOvernight.h
// Git attributes this revision to niklasliam. Engine templates and team assets are separate.

/*****************************************************************************
* Project: Overnight
* File   : MainMenuOvernight.h
* Author : Niklas Mosbach
*
* Description:
* This header is responsible for the main menu of the game. It allows the user
* to initialize the game, view the settings and instructions, change the sound
* settings and quiting the game.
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
#include "Components/AudioComponent.h"
#include "Sound/SoundBase.h"
#include "MainMenuOvernight.generated.h"

class UButton;
class USlider;
class USoundClass;
class USoundMix;
class UGameInstanceOvernight;

UCLASS()
class UMainMenuOvernight : public UUserWidget
{
	GENERATED_BODY()
	

public:

	virtual void NativeConstruct() override;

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
	/// For the game settings.
	/// </summary>
	UPROPERTY()
	UGameUserSettings* Settings = nullptr;

	/// <summary>
	/// The button for quitting the game.
	/// </summary>
	UPROPERTY(meta = (BindWidget))
	UButton* QuitButton = nullptr;

	/// <summary>
	/// The button for starting the game.
	/// </summary>
	UPROPERTY(meta = (BindWidget))
	UButton* StartButton = nullptr;

	/// <summary>
	/// The button for opening the options menu.
	/// </summary>
	UPROPERTY(meta = (BindWidget))
	UButton* OptionsButton = nullptr;

	/// <summary>
	/// The button for opening the instructions menu.
	/// </summary>
	UPROPERTY(meta = (BindWidget))
	UButton* InstructionsButton = nullptr;

	/// <summary>
	/// The button for returning to the main menu.
	/// </summary>
	UPROPERTY(meta = (BindWidget))
	UButton* BackButton = nullptr;

	/// <summary>
	/// The button for returning to the main menu.
	/// </summary>
	UPROPERTY(meta = (BindWidget))
	UButton* InstructionsBackButton = nullptr;

	/// <summary>
	/// The main switcher of the main menu.
	/// </summary>
	UPROPERTY(meta = (BindWidget))
	UWidgetSwitcher* MainSwitcher = nullptr;

	/// <summary>
	/// The slider that manages the game music value.
	/// </summary>
	UPROPERTY(meta = (BindWidget))
	USlider* MusicSlider = nullptr;

	/// <summary>
	/// The slider that manages the game speech value.
	/// </summary>
	UPROPERTY(meta = (BindWidget))
	USlider* SpeechSlider = nullptr;

	/// <summary>
	/// The slider that manages the game SFX value.
	/// </summary>
	UPROPERTY(meta = (BindWidget))
	USlider* SFXSlider = nullptr;

	/// <summary>
	/// The sound class that manages music.
	/// </summary>
	UPROPERTY(EditDefaultsOnly, Category = "Audio-Class")
	USoundClass* MusicSoundClass = nullptr;

	/// <summary>
	/// The sound mix that manages music.
	/// </summary>
	UPROPERTY(EditDefaultsOnly, Category = "Audio-Mix")
	USoundMix* MusicSoundMix = nullptr;

	/// <summary>
	/// The sound class that manages speech.
	/// </summary>
	UPROPERTY(EditDefaultsOnly, Category = "Audio-Class")
	USoundClass* SpeechSoundClass = nullptr;

	/// <summary>
	/// The sound mix that manages speech.
	/// </summary>
	UPROPERTY(EditDefaultsOnly, Category = "Audio-Mix")
	USoundMix* SpeechSoundMix = nullptr;

	/// <summary>
	/// The sound class that manages SFX.
	/// </summary>
	UPROPERTY(EditDefaultsOnly, Category = "Audio-Class")
	USoundClass* SFXClass = nullptr;

	/// <summary>
	/// The sound mix that manages SFX.
	/// </summary>
	UPROPERTY(EditDefaultsOnly, Category = "Audio-Mix")
	USoundMix* SFXMix = nullptr;

	/// <summary>
	/// The background music.
	/// </summary>
	UPROPERTY(EditAnywhere, BlueprintReadWrite)
	USoundBase* BackgroundMusic;

	UPROPERTY()
	UAudioComponent* MusicAudioComponent;

	/// <summary>
	/// The value for the music volume.
	/// </summary>
	const float MusicVolumeValue = 0.07f;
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
	/// For the value 0.
	/// </summary>
	const float ValueZero = 0.0f;
	/// <summary>
	/// For the value 1.
	/// </summary>
	const float ValueOne = 1.0f;

	/// <summary>
	/// Constants for literals:
	/// </summary>
	const FName StarterMap = "L_StartSequence";
	inline static const TCHAR* MainSwitcherError = TEXT("Main switcher couldn't be found");
	inline static const TCHAR* StartButtonError = TEXT("Start button couldn't be found");
	inline static const TCHAR* QuitButtonError = TEXT("Quit button couldn't be found");
	inline static const TCHAR* OptionsButtonError = TEXT("Options button couldn't be found");
	inline static const TCHAR* InstructionsButtonError = TEXT("Instructions button couldn't be found");
	inline static const TCHAR* BackButtonError = TEXT("Back button couldn't be found");
	inline static const TCHAR* BackgroundMusicError = TEXT("Background music couldn't be found");
	inline static const TCHAR* MasterSoundMixError = TEXT("Music sound mix couldn't be found");
	inline static const TCHAR* SpeechSoundMixError = TEXT("Speech sound mix couldn't be found");
	inline static const TCHAR* SFXSoundMixError = TEXT("SFX sound mix couldn't be found");
	inline static const TCHAR* GameInstanceError = TEXT("GameInstance not found");
	inline static const TCHAR* VolumeSliderError = TEXT("Music slider couldn't be found");
	inline static const TCHAR* SpeechSliderError = TEXT("Speech slider couldn't be found");
	inline static const TCHAR* SFXSliderError = TEXT("SFX slider couldn't be found");
	inline static const TCHAR* SFXComponentError = TEXT("An essential component for the SFX handeling is missing");
	inline static const TCHAR* SpeechComponentError = TEXT("An essential component for the speech handeling is missing");
	inline static const TCHAR* MusicComponentError = TEXT("An essential component for the music handeling is missing");

	UFUNCTION()
	void OnQuitClicked();

	UFUNCTION()
	void OnStartClicked();

	UFUNCTION()
	void OnOptionsClicked();

	UFUNCTION()
	void OnInstructionsClicked();

	UFUNCTION()
	void OnBackClicked();

	UFUNCTION()
	void OnMusicVolumeChanged(float Value);

	UFUNCTION()
	void OnSpeechVolumeChanged(float Value);

	UFUNCTION()
	void OnSFXVolumeChanged(float Value);
};
