// Overnight | Niklas Mosbach | PhoneHomeScreenOvernight.cpp
// Project revision 17f6467 | Source/ProjectOvernight/Private/PhoneHomeScreenOvernight.cpp
// Git attributes this revision to niklasliam. Engine templates and team assets are separate.

#include "PhoneHomeScreenOvernight.h"
#include "MapsAppWidgetOvernight.h"
#include "UberAppWidgetOvernight.h"
#include "ChatAppOvernight.h"
#include "Components/Button.h"
#include "Components/WidgetSwitcher.h"
#include "Kismet/KismetSystemLibrary.h"
#include "Kismet/GameplayStatics.h"

/// <summary>
/// The player controller will be caught in the beginning 
/// and every app will be initializedand added to viewport (but also hidden at first).
/// Every needed button will be bound as well.
/// </summary>
void UPhoneHomeScreenOvernight::NativeConstruct()
{
	Super::NativeConstruct();

	//Get the player controller
	PC = UGameplayStatics::GetPlayerController(this, ValueZero);
	if (!PC) 
	{ 
		return; 
	}

	//Set up for the uber app
	if (UberAppWidgetClass && !UberAppWidget)
	{
		//Create the uber widget
		UberAppWidget = CreateWidget<UUserWidget>(PC, UberAppWidgetClass);

		//Safety check
		if (UberAppWidget)
		{
			//Add the widget to the viewport
			UberAppWidget->AddToViewport();
			//Hide the visibility immediatly after
			UberAppWidget->SetVisibility(ESlateVisibility::Hidden);
		}
		else
		{
			UE_LOG(LogTemp, Error, TEXT("%s"), UberAppWidgetError);
			return;
		}
	}
	else
	{
		UE_LOG(LogTemp, Error, TEXT("%s"), UberAppWidgetClassError);
		return;
	}

	//Set up for the map app
	if (MapAppWidgetClass && !MapAppWidget)
	{
		//Create the map widget
		MapAppWidget = CreateWidget<UUserWidget>(PC, MapAppWidgetClass);
		if (MapAppWidget)
		{
			//Add the widget to the viewport
			MapAppWidget->AddToViewport();
			//Hide the visibility immediatly after
			MapAppWidget->SetVisibility(ESlateVisibility::Hidden);
		}
		else
		{
			UE_LOG(LogTemp, Error, TEXT("%s"), MapAppWidgetError);
			return;
		}
	}
	else
	{
		UE_LOG(LogTemp, Error, TEXT("%s"), MapAppWidgetClassError);
		return;
	}

	//Set up for the chat app
	if (ChatAppWidgetClass && !ChatAppWidget)
	{
		//Create the uber widget
		ChatAppWidget = CreateWidget<UUserWidget>(PC, ChatAppWidgetClass);
		if (ChatAppWidget)
		{
			//Add the widget to the viewport
			ChatAppWidget->AddToViewport();
			//Hide the visibility immediatly after
			ChatAppWidget->SetVisibility(ESlateVisibility::Hidden);
		}
		else
		{
			UE_LOG(LogTemp, Error, TEXT("%s"), ChatAppWidgetError);
			return;
		}
	}
	else
	{
		UE_LOG(LogTemp, Error, TEXT("%s"), ChatAppWidgetClassError);
		return;
	}

	//Safety check
	if (UberAppButton)
	{
		//Bind button
		UberAppButton->OnClicked.AddDynamic(this, &UPhoneHomeScreenOvernight::OnUberAppButtonClicked);
	}
	else
	{
		UE_LOG(LogTemp, Error, TEXT("%s"), UberAppButtonError);
		return;
	}

	//Safety check
	if (MapAppButton)
	{
		//Bind button
		MapAppButton->OnClicked.AddDynamic(this, &UPhoneHomeScreenOvernight::OnMapAppButtonClicked);
	}
	else
	{
		UE_LOG(LogTemp, Error, TEXT("%s"), MapAppButtonError);
		return;
	}

	//Safety check
	if (ChatAppButton)
	{
		//Bind button
		ChatAppButton->OnClicked.AddDynamic(this, &UPhoneHomeScreenOvernight::OnChatAppButtonClicked);
	}
	else
	{
		UE_LOG(LogTemp, Error, TEXT("%s"), ChatAppButtonError);
		return;
	}
}

/// <summary>
/// The logic for when the player starts the uber app.
/// Hide all other widgets first, before making the uber app visbile.
/// </summary>
void UPhoneHomeScreenOvernight::OnUberAppButtonClicked()
{
	//Hide all apps
	HideAllPhoneWidgets();

	//Safety check, to see if cast succeeded
	if (auto Uber = Cast<UUberAppWidgetOvernight>(UberAppWidget))
	{
		//Activate the correct widget
		if (Uber->WidgetSwitcherMainSwitcher)
		{
			Uber->WidgetSwitcherMainSwitcher->SetActiveWidgetIndex(ValueZero);

			//Play the sound only for the first time
			if (!bUberSoundPlayed)
			{
				if (UberSound)
				{
					UGameplayStatics::SpawnSound2D(this, UberSound, FloatValueOne);
				}
				bUberSoundPlayed = true;
			}
		}
		else
		{
			UE_LOG(LogTemp, Error, TEXT("%s"), UberMainSwitcherError);
			return;
		}
	}
	else
	{
		UE_LOG(LogTemp, Error, TEXT("%s"), CastingError);
		return;
	}

	//Make the uber app visible
	if (UberAppWidget)
	{
	UberAppWidget->SetVisibility(ESlateVisibility::Visible);
	}
	else
	{
		UE_LOG(LogTemp, Error, TEXT("%s"), UberAppWidgetError);
		return;
	}
}

/// <summary>
/// The logic for when the player starts the uber app.
/// Hide all other widgets first, before making the map app visible
/// and displaying the current map.
/// </summary>
void UPhoneHomeScreenOvernight::OnMapAppButtonClicked()
{
	//Hide all apps
	HideAllPhoneWidgets();

	//Safety check
	if (MapAppWidget)
	{
		//Make the map app visible
		MapAppWidget->SetVisibility(ESlateVisibility::Visible);

		//If possible cast to the map widget class and call the open function to display the correct map
		if (UMapsAppWidgetOvernight* MapWidget = Cast<UMapsAppWidgetOvernight>(MapAppWidget))
		{
			MapWidget->OpenMapApp();

			//Play the sound only for the first time
			if (!bMapSoundPlayed)
			{
				if (MapSound)
				{
					UGameplayStatics::SpawnSound2D(this, MapSound, FloatValueOne);
				}
				bMapSoundPlayed = true;
			}
		}
		else
		{
			UE_LOG(LogTemp, Error, TEXT("%s"), UberAppWidgetError);
			return;
		}
	}
	else
	{
		UE_LOG(LogTemp, Error, TEXT("%s"), MapAppWidgetError);
		return;
	}
}

/// <summary>
/// The logic for when the player starts the uber app.
/// Hide all other widgets first, before making the chat app visbile.
/// </summary>
void UPhoneHomeScreenOvernight::OnChatAppButtonClicked()
{
	//Hide all apps
	HideAllPhoneWidgets();

	//Safety check, to see if cast succeeded
	if (auto Chat = Cast<UChatAppOvernight>(ChatAppWidget))
	{
		//Activate the correct widget
		if (Chat->WidgetSwitcher_MainSwitcher)
		{
			Chat->WidgetSwitcher_MainSwitcher->SetActiveWidgetIndex(ValueZero);
		}
		else
		{
			UE_LOG(LogTemp, Error, TEXT("%s"), ChatMainSwitcherError);
			return;
		}
	}
	else
	{
		UE_LOG(LogTemp, Error, TEXT("%s"), ChatCastingError);
		return;
	}

	//Make the chat app visible
	if (ChatAppWidget)
	{
		ChatAppWidget->SetVisibility(ESlateVisibility::Visible);
	}
	else
	{
		UE_LOG(LogTemp, Error, TEXT("%s"), ChatAppWidgetError);
		return;
	}
}

/// <summary>
/// A function that will always be called upon when an app is opened and should be displayed,
/// so all other app widgets will be hidden first.
/// </summary>
void UPhoneHomeScreenOvernight::HideAllPhoneWidgets()
{
	//Hide apps
	if (UberAppWidget) 
	{
		UberAppWidget->SetVisibility(ESlateVisibility::Hidden);
	}
	else
	{
		UE_LOG(LogTemp, Error, TEXT("%s"), UberAppWidgetError);
		return;
	}

	if (MapAppWidget) 
	{
		MapAppWidget->SetVisibility(ESlateVisibility::Hidden);
	}
	else
	{
		UE_LOG(LogTemp, Error, TEXT("%s"), MapAppWidgetError);
		return;
	}

	if (ChatAppWidget)
	{
		ChatAppWidget->SetVisibility(ESlateVisibility::Hidden);
	}
	else
	{
		UE_LOG(LogTemp, Error, TEXT("%s"), ChatAppWidgetError);
		return;
	}

	//Hide home screen itself
	this->SetVisibility(ESlateVisibility::Hidden);
}
