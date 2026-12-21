// Overnight | Niklas Mosbach | StartSequenceOvernight.cpp
// Project revision 17f6467 | Source/ProjectOvernight/Private/StartSequenceOvernight.cpp
// Git attributes this revision to niklasliam. Engine templates and team assets are separate.

#include "StartSequenceOvernight.h"
#include "Kismet/GameplayStatics.h"
#include "Components/Image.h"
#include "Components/AudioComponent.h"
#include "Engine/World.h"
#include "TimerManager.h"


void UStartSequenceOvernight::NativeConstruct()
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

	//Set the first image immediatly dark
	if (FirstImage)
	{
		FirstImage->SetRenderOpacity(ValueZero);
	}
	else
	{
		UE_LOG(LogTemp, Error, TEXT("%s"), FirstImageError);
		return;
	}

	//Play the background music
	if (BackgroundMusic)
	{
		BackgroundMusicComponent = UGameplayStatics::SpawnSound2D(this, BackgroundMusic, MusicVolumeValue);
	}

	//Set the time bewteen the fade steps
	FadeInterval = ValueZeroFive;

	//Calculat the value, for how strong the opacity changes per step
	FadeStep = FadeInterval / ValueThree;

	if (GetWorld())
	{
		//Opacity starts with 0
		CurrentOpacity = ValueZero;

		//Start a timer and initiate the first sequence after.
		GetWorld()->GetTimerManager().SetTimer(WaitTimerHandle,
		this, &UStartSequenceOvernight::InitiateFirstSequence, FadeInterval, true);
	}
}

/// <summary>
/// Will start the first sequence with it's fade
/// and initiate the second sequence right after.
/// </summary>
void UStartSequenceOvernight::InitiateFirstSequence()
{
	//Raise the value of the current opacity in small steps
	CurrentOpacity += FadeStep;

	//Set the new opacity
	if (FirstImage)
	{
		FirstImage->SetRenderOpacity(FMath::Clamp(CurrentOpacity, ValueZero, ValueOne));
	}
	else
	{
		UE_LOG(LogTemp, Error, TEXT("%s"), FirstImageError);
		return;
	}

	//When picture is finally completely visible, stop timer and initiate second sequence
	if (CurrentOpacity >= ValueOne && GetWorld())
	{
		GetWorld()->GetTimerManager().ClearTimer(WaitTimerHandle);

		GetWorld()->GetTimerManager().SetTimer(WaitTimerHandle,
		this, &UStartSequenceOvernight::InitiateSecondSequence, ValueThree, false);
	}

}

/// <summary>
/// The second sequence will show the second image and
/// start the third sequence after a short brake.
/// </summary>
void UStartSequenceOvernight::InitiateSecondSequence()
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

	//Start the third sequence
	if (GetWorld())
	{
		GetWorld()->GetTimerManager().SetTimer(WaitTimerHandle,
		this, &UStartSequenceOvernight::InitiateThirdSequence, ValueFive, false);
	}
}

/// <summary>
/// The third sequence will show the third image and
/// start the fourth sequence after playing the dialog sound
/// and waiting for it to end.
/// </summary>
void UStartSequenceOvernight::InitiateThirdSequence()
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

	if (FirstDialog)
	{
		UGameplayStatics::SpawnSound2D(this, FirstDialog, ValueOne);
	}
	else
	{
		UE_LOG(LogTemp, Error, TEXT("%s"), FirstDialogError);
		return;
	}

	//Start the fourth sequence
	if (GetWorld())
	{
		GetWorld()->GetTimerManager().SetTimer(WaitTimerHandle, this, &UStartSequenceOvernight::InitiateFourthSequence, ValueFourtySeven, false);
	}
}

/// <summary>
/// The fourth sequence will show the fourth image and
/// start the end sequence after playing the last dialog sound
/// and waiting for it to end.
/// </summary>
void UStartSequenceOvernight::InitiateFourthSequence()
{
	//Safety check
	if (MainSwitcher)
	{
		MainSwitcher->SetActiveWidgetIndex(FourthWidget);
	}
	else
	{
		UE_LOG(LogTemp, Error, TEXT("%s"), MainSwitcherError);
		return;
	}

	if (SecondDialog)
	{
		UGameplayStatics::SpawnSound2D(this, SecondDialog, ValueOne);
	}
	else
	{
		UE_LOG(LogTemp, Error, TEXT("%s"), SecondDialogError);
		return;
	}

	//Clear the timer and play the end sequence
	if (GetWorld())
	{
	GetWorld()->GetTimerManager().ClearTimer(WaitTimerHandle);

	GetWorld()->GetTimerManager().SetTimer(WaitTimerHandle, this, &UStartSequenceOvernight::InitiateEndSequence, ValueSix, false);
	}
}

/// <summary>
/// The end sequence will make the fourth image dark and
/// start the loading sequence into the actual level.
/// </summary>
void UStartSequenceOvernight::InitiateEndSequence()
{
	//Fade the background music out
	if (BackgroundMusicComponent)
	{
		BackgroundMusicComponent->FadeOut(MusicFadeValue, FloatValueZero);
	}
	else
	{
		UE_LOG(LogTemp, Error, TEXT("%s"), BackgroundMusicError);
		return;
	}

	//Make the image dark
	if (FourthImage)
	{
		FourthImage->SetRenderOpacity(ValueZero);
	}
	else
	{
		UE_LOG(LogTemp, Error, TEXT("%s"), FourthImageError);
		return;
	}

	//Clear the timer and start the level loading
	if (GetWorld())
	{
		GetWorld()->GetTimerManager().SetTimer(WaitTimerHandle, this, &UStartSequenceOvernight::LoadLevel, ValueFive, false);
	}
}

/// <summary>
/// Load into the actual game level.
/// </summary>
void UStartSequenceOvernight::LoadLevel()
{
	UGameplayStatics::OpenLevel(this, LevelName);
}
