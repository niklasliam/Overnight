// Overnight | Niklas Mosbach | PauseMenuOvernight.cpp
// Project revision 17f6467 | Source/ProjectOvernight/Private/PauseMenuOvernight.cpp
// Shared file. Other contributors in this revision: AesirSkadi, BigMoneyMichael.
// Changes by teammates are identified below by original line number.
// AesirSkadi | 229, 250, 271
// BigMoneyMichael | 5

#include "PauseMenuOvernight.h"
#include "Components/Button.h"
#include "Kismet/KismetSystemLibrary.h"
#include "Kismet/GameplayStatics.h"
#include "ProjectOvernight/ProjectOvernightCharacter.h"
#include "GameInstanceOvernight.h"
#include "Components/Slider.h"
#include "Sound/SoundMix.h"
#include "Sound/SoundClass.h"

void UPauseMenuOvernight::NativeConstruct()
{
	Super::NativeConstruct();

	//Security check
	if (MenuSwitcher)
	{
		//The default panel is the first one to be displayed
		MenuSwitcher->SetActiveWidgetIndex(FirstWidget);
	}
	else
	{
		UE_LOG(LogTemp, Error, TEXT("%s"), MenuSwitcherError);
		return;
	}

	//Security check
	if (MusicSoundMix)
	{
		//Activate master sound
		UGameplayStatics::PushSoundMixModifier(this, MusicSoundMix);
	}
	else
	{
		UE_LOG(LogTemp, Error, TEXT("%s"), MasterSoundMixError);
		return;
	}

	//Security check
	if (SpeechSoundMix)
	{
		//Activate speech sound
		UGameplayStatics::PushSoundMixModifier(this, SpeechSoundMix);
	}
	else
	{
		UE_LOG(LogTemp, Error, TEXT("%s"), SpeechSoundMixError);
		return;
	}

	//Security check
	if (SFXMix)
	{
		//Activate speech sound
		UGameplayStatics::PushSoundMixModifier(this, SFXMix);
	}
	else
	{
		UE_LOG(LogTemp, Error, TEXT("%s"), SFXSoundMixError);
		return;
	}

	//Get the player controller
	PC = UGameplayStatics::GetPlayerController(this, ValueZero);
	if (!PC) 
	{ 
		return; 
	}

	//Cast to game instance
	GameInstance = Cast<UGameInstanceOvernight>(GetGameInstance());

	if (!GameInstance)
	{
		UE_LOG(LogTemp, Error, TEXT("%s"), GameInstanceError);
	}

	//Set the Input mode to game and UI
	if (PC)
	{
		FInputModeGameAndUI InputMode;
		InputMode.SetLockMouseToViewportBehavior(EMouseLockMode::DoNotLock);

		PC->SetInputMode(InputMode);
		PC->bShowMouseCursor = true;
	}
	else
	{
		UE_LOG(LogTemp, Error, TEXT("%s"), PlayerControllerError);
		return;
	}

	//Set the button that should be focussed first
	if (ResumeButton)
	{
		ResumeButton->SetKeyboardFocus();
	}
	else
	{
		UE_LOG(LogTemp, Error, TEXT("%s"), ResumeButtonError);
		return;
	}

	//Bind the resume button to the fitting action
	if (ResumeButton)
	{
		ResumeButton->OnClicked.AddDynamic(this, &UPauseMenuOvernight::OnResumeClicked);
	}
	else
	{
		UE_LOG(LogTemp, Error, TEXT("%s"), ResumeButtonError);
		return;
	}

	//Bind the quit button to the fitting action
	if (QuitButton)
	{
		QuitButton->OnClicked.AddDynamic(this, &UPauseMenuOvernight::OnQuitClicked);
	}
	else
	{
		UE_LOG(LogTemp, Error, TEXT("%s"), QuitButtonError);
		return;
	}

	//Bind the main menu button to the fitting action
	if (MainMenuButton)
	{
		MainMenuButton->OnClicked.AddDynamic(this, &UPauseMenuOvernight::OnMainMenuClicked);
	}
	else
	{
		UE_LOG(LogTemp, Error, TEXT("%s"), MainMenuButtonError);
		return;
	}

	//Bind the options button to the fitting action
	if (OptionsButton)
	{
		OptionsButton->OnClicked.AddDynamic(this, &UPauseMenuOvernight::OnOptionsClicked);
	}
	else
	{
		UE_LOG(LogTemp, Error, TEXT("%s"), OptionsButtonError);
		return;
	}

	//Bind the instructions button to the fitting action
	if (InstructionsButton)
	{
		InstructionsButton->OnClicked.AddDynamic(this, &UPauseMenuOvernight::OnInstructionsClicked);
	}
	else
	{
		UE_LOG(LogTemp, Error, TEXT("%s"), InstructionsButtonError);
		return;
	}

	//Bind the back button to the fitting action
	if (BackButton)
	{
		BackButton->OnClicked.AddDynamic(this, &UPauseMenuOvernight::OnBackClicked);
	}
	else
	{
		UE_LOG(LogTemp, Error, TEXT("%s"), BackButtonError);
		return;
	}

	//Bind the back button to the fitting action
	if (InstructionsBackButton)
	{
		InstructionsBackButton->OnClicked.AddDynamic(this, &UPauseMenuOvernight::OnBackClicked);
	}
	else
	{
		UE_LOG(LogTemp, Error, TEXT("%s"), BackButtonError);
		return;
	}

	//Bind the yes button to the fitting action
	if (YesButton)
	{
		YesButton->OnClicked.AddDynamic(this, &UPauseMenuOvernight::OnYesClicked);
	}
	else
	{
		UE_LOG(LogTemp, Error, TEXT("%s"), YesButtonError);
		return;
	}

	//Bind the no button to the fitting action
	if (NoButton)
	{
		NoButton->OnClicked.AddDynamic(this, &UPauseMenuOvernight::OnNoClicked);
	}
	else
	{
		UE_LOG(LogTemp, Error, TEXT("%s"), NoButtonError);
		return;
	}

	//Bind the yes quit button to the fitting action
	if (YesQuitButton)
	{
		YesQuitButton->OnClicked.AddDynamic(this, &UPauseMenuOvernight::OnYesQuitClicked);
	}
	else
	{
		UE_LOG(LogTemp, Error, TEXT("%s"), YesQuitButtonError);
		return;
	}

	//Bind the no quit button to the fitting action
	if (NoQuitButton)
	{
		NoQuitButton->OnClicked.AddDynamic(this, &UPauseMenuOvernight::OnNoQuitClicked);
	}
	else
	{
		UE_LOG(LogTemp, Error, TEXT("%s"), NoQuitButtonError);
		return;
	}

	//Configure master volume if possible
	if (MusicSlider)
	{
		//Set the minimum value for the slider
		MusicSlider->SetMinValue(SliderMin);
		//Set the maximum value for the slider
		MusicSlider->SetMaxValue(ValueOne);

		//Initialize slider with the current saved volume value from game instance
		MusicSlider->SetValue(GameInstance->MusicVolume);
		OnMusicVolumeChanged(GameInstance->MusicVolume);

		//Bind the slider volume change
		MusicSlider->OnValueChanged.AddDynamic(this, &UPauseMenuOvernight::OnMusicVolumeChanged);
	}
	else
	{
		UE_LOG(LogTemp, Error, TEXT("%s"), VolumeSliderError);
		return;
	}

	//Configure speech volume if possible
	if (SpeechSlider)
	{
		//Set the minimum value for the slider
		SpeechSlider->SetMinValue(SliderMin);
		//Set the maximum value for the slider
		SpeechSlider->SetMaxValue(ValueOne);

		//Initialize slider with the current saved volume value from game instance
		SpeechSlider->SetValue(GameInstance->SpeechVolume);
		OnSpeechVolumeChanged(GameInstance->SpeechVolume);

		//Bind the slider volume change
		SpeechSlider->OnValueChanged.AddDynamic(this, &UPauseMenuOvernight::OnSpeechVolumeChanged);
	}
	else
	{
		UE_LOG(LogTemp, Error, TEXT("%s"), SpeechSliderError);
		return;
	}

	//Configure speech volume if possible
	if (SFXSlider)
	{
		//Set the minimum value for the slider
		SFXSlider->SetMinValue(SliderMin);
		//Set the maximum value for the slider
		SFXSlider->SetMaxValue(ValueOne);

		//Initialize slider with the current saved volume value from game instance
		SFXSlider->SetValue(GameInstance->SFXVolume);
		OnSFXVolumeChanged(GameInstance->SFXVolume);

		//Bind the slider volume change
		SFXSlider->OnValueChanged.AddDynamic(this, &UPauseMenuOvernight::OnSFXVolumeChanged);
	}
	else
	{
		UE_LOG(LogTemp, Error, TEXT("%s"), SFXSliderError);
		return;
	}
}

/// <summary>
/// The game will resume after the resume button was clicked.
/// </summary>
void UPauseMenuOvernight::OnResumeClicked()
{
	//Get the player character
	PlayerCharacter = Cast<AProjectOvernightCharacter>(UGameplayStatics::GetPlayerCharacter(this, ValueZero));

	//If possible unpause game
	if (PlayerCharacter)
	{
		PlayerCharacter->UnpauseGame();
	}
	else
	{
		UE_LOG(LogTemp, Error, TEXT("%s"), PlayerCharacterError);
		return;
	}
}

/// <summary>
/// This will open a request to confirm the users choice.
/// </summary>
void UPauseMenuOvernight::OnQuitClicked()
{
	//If possible display the fitting widget
	if (MenuSwitcher)
	{
		MenuSwitcher->SetActiveWidgetIndex(FourthWidget);
	}
	else
	{
		UE_LOG(LogTemp, Error, TEXT("%s"), MenuSwitcherError);
		return;
	}

	//If possible focuss the correct button
	if (YesQuitButton)
	{
		YesQuitButton->SetKeyboardFocus();
	}
	else
	{
		UE_LOG(LogTemp, Error, TEXT("%s"), YesQuitButtonError);
		return;
	}
}

/// <summary>
/// This will open a request to confirm the users choice, to return
/// to the main menu or not.
/// </summary>
void UPauseMenuOvernight::OnMainMenuClicked()
{
	//If possible display the fitting widget
	if (MenuSwitcher)
	{
		MenuSwitcher->SetActiveWidgetIndex(ThirdWidget);
	}
	else
	{
		UE_LOG(LogTemp, Error, TEXT("%s"), MenuSwitcherError);
		return;
	}

	//If possible focuss the correct button
	if (YesButton)
	{
		YesButton->SetKeyboardFocus();
	}
	else
	{
		UE_LOG(LogTemp, Error, TEXT("%s"), YesButtonError);
		return;
	}
}

/// <summary>
/// This button will display the options widget on click.
/// </summary>
void UPauseMenuOvernight::OnOptionsClicked()
{
	//If possible display the fitting widget
	if (MenuSwitcher)
	{
		MenuSwitcher->SetActiveWidgetIndex(SecondWidget);
	}
	else
	{
		UE_LOG(LogTemp, Error, TEXT("%s"), MenuSwitcherError);
		return;
	}

	//If possible focuss the correct button
	if (BackButton)
	{
		BackButton->SetKeyboardFocus();
	}
	else
	{
		UE_LOG(LogTemp, Error, TEXT("%s"), BackButtonError);
		return;
	}
}

/// <summary>
/// This button will display the instruction widget on click.
/// </summary>
void UPauseMenuOvernight::OnInstructionsClicked()
{
	//If possible display the fitting widget
	if (MenuSwitcher)
	{
		MenuSwitcher->SetActiveWidgetIndex(FifthWidget);
	}
	else
	{
		UE_LOG(LogTemp, Error, TEXT("%s"), MenuSwitcherError);
		return;
	}

	//If possible focuss the correct button
	if (InstructionsBackButton)
	{
		InstructionsBackButton->SetKeyboardFocus();
	}
	else
	{
		UE_LOG(LogTemp, Error, TEXT("%s"), BackButtonError);
	}
}


/// <summary>
/// Will be called when the back button of the options panel is clicked,
/// to return to the main panel.
/// </summary>
void UPauseMenuOvernight::OnBackClicked()
{
	//If possible display the fitting widget
	if (MenuSwitcher)
	{
		MenuSwitcher->SetActiveWidgetIndex(0);
	}
	else
	{
		UE_LOG(LogTemp, Error, TEXT("%s"), MenuSwitcherError);
		return;
	}

	//If possible focuss the correct button
	if (ResumeButton)
	{
		ResumeButton->SetKeyboardFocus();
	}
	else
	{
		UE_LOG(LogTemp, Error, TEXT("%s"), ResumeButtonError);
	}
}

/// <summary>
/// The confirmation button to return to main menu.
/// </summary>
void UPauseMenuOvernight::OnYesClicked()
{
	//Load main menu level
	UGameplayStatics::OpenLevel(this, MainMenu);
}

/// <summary>
/// When denying the confirmation, to return to the main panel.
/// </summary>
void UPauseMenuOvernight::OnNoClicked()
{
	//If possible display the fitting widget
	if (MenuSwitcher)
	{
		MenuSwitcher->SetActiveWidgetIndex(FirstWidget);
	}
	else
	{
		UE_LOG(LogTemp, Error, TEXT("%s"), MenuSwitcherError);
		return;
	}

	//If possible focuss the correct button
	if (ResumeButton)
	{
		ResumeButton->SetKeyboardFocus();
	}
	else
	{
		UE_LOG(LogTemp, Error, TEXT("%s"), ResumeButtonError);
	}
}

/// <summary>
/// Handle the changes to the according volume slider.
/// Update the saved volume value in the game instance and applie
/// <summary>
/// The confirmation button to quit the game.
/// </summary>
void UPauseMenuOvernight::OnYesQuitClicked()
{
	//To quit the application
	UKismetSystemLibrary::QuitGame(this, GetOwningPlayer(), EQuitPreference::Quit, true);
}

/// <summary>
/// When denying the confirmation, to return to the main panel.
/// </summary>
void UPauseMenuOvernight::OnNoQuitClicked()
{
	//If possible display the fitting widget
	if (MenuSwitcher)
	{
		MenuSwitcher->SetActiveWidgetIndex(FirstWidget);
	}
	else
	{
		UE_LOG(LogTemp, Error, TEXT("%s"), MenuSwitcherError);
		return;
	}

	//If possible focuss the correct button
	if (ResumeButton)
	{
		ResumeButton->SetKeyboardFocus();
	}
	else
	{
		UE_LOG(LogTemp, Error, TEXT("%s"), ResumeButtonError);
	}
}

/// <summary>
/// Handle the changes to the according volume slider.
/// Update the saved volume value in the game instance and applie
/// new volume, using sound mix override.
/// </summary>
/// <param name="Value">The value for the master volume sound</param>
void UPauseMenuOvernight::OnMusicVolumeChanged(float Value)
{
	//Get reference to game instance
	GameInstance = Cast<UGameInstanceOvernight>(GetGameInstance());

	//Safety check for all essential components
	if (!GameInstance || !MusicSoundMix || !MusicSoundClass)
	{
		UE_LOG(LogTemp, Error, TEXT("%s"), MusicComponentError);
		return;
	}

	//Store new volume value
	if (GameInstance)
	{
		GameInstance->MusicVolume = Value;
	}
	else
	{
		UE_LOG(LogTemp, Error, TEXT("%s"), GameInstanceError);
		return;
	}

	//Override volume of master sound class using sound mix
	UGameplayStatics::SetSoundMixClassOverride(this, MusicSoundMix, MusicSoundClass, Value, ValueOne, ValueZero, true);

	//Activate sound mix so override works
	UGameplayStatics::PushSoundMixModifier(this, MusicSoundMix);
}

/// <summary>
/// Handle the changes to the according volume slider.
/// Update the saved volume value in the game instance and applie
/// new volume, using sound mix override.
/// </summary>
/// <param name="Value">The value for the master volume sound</param>
void UPauseMenuOvernight::OnSpeechVolumeChanged(float Value)
{
	//Get reference to game instance
	GameInstance = Cast<UGameInstanceOvernight>(GetGameInstance());

	//Safety check for all essential components
	if (!GameInstance || !SpeechSoundMix || !SpeechSoundClass)
	{
		UE_LOG(LogTemp, Error, TEXT("%s"), SpeechComponentError);
		return;
	}

	//Store new volume value
	if (GameInstance)
	{
		GameInstance->SpeechVolume = Value;
	}
	else
	{
		UE_LOG(LogTemp, Error, TEXT("%s"), GameInstanceError);
		return;
	}

	//Override volume of master sound class using sound mix
	UGameplayStatics::SetSoundMixClassOverride(this, SpeechSoundMix, SpeechSoundClass, Value, ValueOne, ValueZero, true);

	//Activate sound mix so override works
	UGameplayStatics::PushSoundMixModifier(this, SpeechSoundMix);
}

/// <summary>
/// Handle the changes to the according volume slider.
/// Update the saved volume value in the game instance and applie
/// new volume, using sound mix override.
/// </summary>
/// <param name="Value">The value for the master volume sound</param>
void UPauseMenuOvernight::OnSFXVolumeChanged(float Value)
{
	//Get reference to game instance
	GameInstance = Cast<UGameInstanceOvernight>(GetGameInstance());

	//Safety check for all essential components
	if (!GameInstance || !SFXMix || !SFXClass)
	{
		UE_LOG(LogTemp, Error, TEXT("%s"), SFXComponentError);
		return;
	}

	//Store new volume value
	if (GameInstance)
	{
		GameInstance->SFXVolume = Value;
	}
	else
	{
		UE_LOG(LogTemp, Error, TEXT("%s"), GameInstanceError);
		return;
	}

	//Override volume of master sound class using sound mix
	UGameplayStatics::SetSoundMixClassOverride(this, SFXMix, SFXClass, Value, ValueOne, ValueZero, true);

	//Activate sound mix so override works
	UGameplayStatics::PushSoundMixModifier(this, SFXMix);
}

/// <summary>
/// So the starting widget is always the default widget.
/// </summary>
void UPauseMenuOvernight::ActivateDefaultWidget()
{
	//Security check
	if (MenuSwitcher)
	{
		//The default panel is the first one to be displayed
		MenuSwitcher->SetActiveWidgetIndex(FirstWidget);
	}
	else
	{
		UE_LOG(LogTemp, Error, TEXT("%s"), MenuSwitcherError);
		return;
	}
}
