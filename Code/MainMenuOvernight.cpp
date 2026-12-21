// Overnight | Niklas Mosbach | MainMenuOvernight.cpp
// Project revision 17f6467 | Source/ProjectOvernight/Private/MainMenuOvernight.cpp
// Additional contributors in the file history: mifeeey.
// Git attributes this revision to niklasliam. Engine templates and team assets are separate.

#include "MainMenuOvernight.h"
#include "Components/Button.h"
#include "Kismet/KismetSystemLibrary.h"
#include "Kismet/GameplayStatics.h"
#include "GameInstanceOvernight.h"
#include "Components/Slider.h"
#include "Sound/SoundMix.h"
#include "Sound/SoundClass.h"

void UMainMenuOvernight::NativeConstruct()
{
	Super::NativeConstruct();

	//Safety check
	if (MainSwitcher)
	{
		//The default panel is the first one to be displayed
		MainSwitcher->SetActiveWidgetIndex(DefaultWidget);
	}
	else
	{
		UE_LOG(LogTemp, Error, TEXT("%s"), MainSwitcherError);
		return;
	}

	//Get the player controller
	PC = UGameplayStatics::GetPlayerController(this, ValueZero);
	if (!PC)
	{
		return;
	}

	//Set the input mode
	FInputModeGameAndUI InputMode;
	InputMode.SetLockMouseToViewportBehavior(EMouseLockMode::DoNotLock);

	PC->SetInputMode(InputMode);
	PC->bShowMouseCursor = true;

	//Bind the quit button to the fitting action
	if (QuitButton)
	{
		QuitButton->OnClicked.AddDynamic(this, &UMainMenuOvernight::OnQuitClicked);
	}
	else
	{
		UE_LOG(LogTemp, Error, TEXT("%s"), QuitButtonError);
		return;
	}

	//Bind the start button to the fitting action
	if (StartButton)
	{
		StartButton->OnClicked.AddDynamic(this, &UMainMenuOvernight::OnStartClicked);
	}
	else
	{
		UE_LOG(LogTemp, Error, TEXT("%s"), StartButtonError);
		return;
	}

	//Bind the options button to the fitting action
	if (OptionsButton)
	{
		OptionsButton->OnClicked.AddDynamic(this, &UMainMenuOvernight::OnOptionsClicked);
	}
	else
	{
		UE_LOG(LogTemp, Error, TEXT("%s"), OptionsButtonError);
		return;
	}

	//Bind the instructions button to the fitting action
	if (InstructionsButton)
	{
		InstructionsButton->OnClicked.AddDynamic(this, &UMainMenuOvernight::OnInstructionsClicked);
	}
	else
	{
		UE_LOG(LogTemp, Error, TEXT("%s"), InstructionsButtonError);
		return;
	}

	//Bind the back button to the fitting action
	if (BackButton)
	{
		BackButton->OnClicked.AddDynamic(this, &UMainMenuOvernight::OnBackClicked);
	}
	else
	{
		UE_LOG(LogTemp, Error, TEXT("%s"), BackButtonError);
		return;
	}

	//Bind the instructions back button to the fitting action
	if (InstructionsBackButton)
	{
		InstructionsBackButton->OnClicked.AddDynamic(this, &UMainMenuOvernight::OnBackClicked);
	}
	else
	{
		UE_LOG(LogTemp, Error, TEXT("%s"), BackButtonError);
		return;
	}

	//Safety check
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

	//Safety check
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

	//Safety check
	if (SFXMix)
	{
		//Activate SFX sound
		UGameplayStatics::PushSoundMixModifier(this, SFXMix);
	}
	else
	{
		UE_LOG(LogTemp, Error, TEXT("%s"), SFXSoundMixError);
		return;
	}

	//Cast to the game instance
	GameInstance = Cast<UGameInstanceOvernight>(GetGameInstance());

	//Notify when game instance couldn't be caught
	if (!GameInstance)
	{
		UE_LOG(LogTemp, Error, TEXT("%s"), GameInstanceError);
		return;
	}

	//Configure master volume if possible
	if (MusicSlider)
	{
		//Set the minimum value for the slider
		MusicSlider->SetMinValue(ValueZero);
		//Set the maximum value for the slider
		MusicSlider->SetMaxValue(ValueOne);

		//Initialize slider with the current saved volume value from game instance
		MusicSlider->SetValue(GameInstance->MusicVolume);
		OnMusicVolumeChanged(GameInstance->MusicVolume);

		//Bind the slider volume change
		MusicSlider->OnValueChanged.AddDynamic(this, &UMainMenuOvernight::OnMusicVolumeChanged);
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
		SpeechSlider->SetMinValue(ValueZero);
		//Set the maximum value for the slider
		SpeechSlider->SetMaxValue(ValueOne);

		//Initialize slider with the current saved volume value from game instance
		SpeechSlider->SetValue(GameInstance->SpeechVolume);
		OnSpeechVolumeChanged(GameInstance->SpeechVolume);

		//Bind the slider volume change
		SpeechSlider->OnValueChanged.AddDynamic(this, &UMainMenuOvernight::OnSpeechVolumeChanged);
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
		SFXSlider->SetMinValue(ValueZero);
		//Set the maximum value for the slider
		SFXSlider->SetMaxValue(ValueOne);

		//Initialize slider with the current saved volume value from game instance
		SFXSlider->SetValue(GameInstance->SFXVolume);
		OnSFXVolumeChanged(GameInstance->SFXVolume);

		//Bind the slider volume change
		SFXSlider->OnValueChanged.AddDynamic(this, &UMainMenuOvernight::OnSFXVolumeChanged);
	}
	else
	{
		UE_LOG(LogTemp, Error, TEXT("%s"), SFXSliderError);
		return;
	}

	//Play the background music
	if (BackgroundMusic)
	{
		UGameplayStatics::SpawnSound2D(this, BackgroundMusic, MusicVolumeValue);
	}
	else
	{
		UE_LOG(LogTemp, Error, TEXT("%s"), BackgroundMusicError);
		return;
	}
}

/// <summary>
/// The game will end after the quit button was clicked.
/// </summary>
void UMainMenuOvernight::OnQuitClicked()
{
	UKismetSystemLibrary::QuitGame(this, GetOwningPlayer(), EQuitPreference::Quit, true);
}

/// <summary>
/// The game will load the first level when the start button was clicked.
/// </summary>
void UMainMenuOvernight::OnStartClicked()
{
	//Set input mode to game only and disable curser
	if (!PC) 
	{ 
		return; 
	}

	FInputModeGameOnly InputMode;
	PC->SetInputMode(InputMode);
	PC->bShowMouseCursor = false;

	//Load the level
	UGameplayStatics::OpenLevel(this, StarterMap);
}

/// <summary>
/// When clicking the options button, the options menu will be displayed.
/// </summary>
void UMainMenuOvernight::OnOptionsClicked() 
{
	//Safety check
	if (MainSwitcher)
	{
		MainSwitcher->SetActiveWidgetIndex(SecondWidget);
	}
	else
	{
		UE_LOG(LogTemp, Error, TEXT("%s"), MainSwitcherError);
		return;
	}
}

/// <summary>
/// When clicking the options button, the options menu will be displayed.
/// </summary>
void UMainMenuOvernight::OnInstructionsClicked()
{
	//Safety check
	if (MainSwitcher)
	{
		MainSwitcher->SetActiveWidgetIndex(ThirdWidget);
	}
	else
	{
		UE_LOG(LogTemp, Error, TEXT("%s"), MainSwitcherError);
		return;
	}
}

/// <summary>
/// When aborting, get back to the default main menu widget.
/// </summary>
void UMainMenuOvernight::OnBackClicked()
{
	//Safety check
	if (MainSwitcher)
	{
		MainSwitcher->SetActiveWidgetIndex(DefaultWidget);
	}
	else
	{
		UE_LOG(LogTemp, Error, TEXT("%s"), MainSwitcherError);
		return;
	}
}

/// <summary>
/// Handle the changes to the according volume slider.
/// Update the saved volume value in the game instance and applie
/// new volume, using sound mix override.
/// </summary>
/// <param name="Value">The value for the master volume sound</param>
void UMainMenuOvernight::OnMusicVolumeChanged(float Value)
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
void UMainMenuOvernight::OnSpeechVolumeChanged(float Value)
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
void UMainMenuOvernight::OnSFXVolumeChanged(float Value)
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
