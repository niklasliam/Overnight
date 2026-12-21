// Overnight | Niklas Mosbach | ChatAppOvernight.cpp
// Project revision 17f6467 | Source/ProjectOvernight/Private/ChatAppOvernight.cpp
// Git attributes this revision to niklasliam. Engine templates and team assets are separate.

#include "ChatAppOvernight.h"
#include "ChatTriggerOvernight.h"
#include "Components/UniformGridPanel.h"
#include "Components/WidgetSwitcher.h"
#include "Components/Button.h"
#include "Kismet/KismetSystemLibrary.h"
#include "Kismet/GameplayStatics.h"
#include "ProjectOvernight/ProjectOvernightCharacter.h"

void UChatAppOvernight::NativeConstruct()
{
	Super::NativeConstruct();

	//Safety check
	if (FirstChatButton)
	{
		//Bind the button
		FirstChatButton->OnClicked.AddDynamic(this, &UChatAppOvernight::OnFirstChatButtonClicked);
	}
	else
	{
		UE_LOG(LogTemp, Error, TEXT("%s"), FirstChatButtonError);
		return;
	}

	//Safety check
	if (NewMessageButton)
	{
		//Bind the button
		NewMessageButton->OnClicked.AddDynamic(this, &UChatAppOvernight::OnFirstChatButtonClicked);
	}
	else
	{
		UE_LOG(LogTemp, Error, TEXT("%s"), NewMessageButtonError);
		return;
	}

	//Safety check
	if (MainBackButton)
	{
		//Bind the button
		MainBackButton->OnClicked.AddDynamic(this, &UChatAppOvernight::OnMainBackButtonClicked);
	}
	else
	{
		UE_LOG(LogTemp, Error, TEXT("%s"), MainBackButtonError);
		return;
	}

	//Safety check
	if (ChatBackButton)
	{
		//Bind the button
		ChatBackButton->OnClicked.AddDynamic(this, &UChatAppOvernight::OnChatBackButtonClicked);
	}
	else
	{
		UE_LOG(LogTemp, Error, TEXT("%s"), ChatBackButtonError);
		return;
	}

	//Safety check
	if (SecondChatBackButton)
	{
		//Bind the button
		SecondChatBackButton->OnClicked.AddDynamic(this, &UChatAppOvernight::OnChatBackButtonClicked);
	}
	else
	{
		UE_LOG(LogTemp, Error, TEXT("%s"), ChatBackButtonError);
		return;
	}
}

/// <summary>
/// The logic for the button that initiates the first chat.
/// It will remove the new message button, if this function
/// has already been called before. It will search for all the
/// chat trigger actors in the world and will then always display
/// the highets discovered index.
/// </summary>
void UChatAppOvernight::OnFirstChatButtonClicked()
{
	//Safety check
	if (NewMessageButton)
	{
		//Before the first usage of the chat there will be a "new message button", that will be removed after the first usage
		NewMessageButton->RemoveFromParent();
	}
	else
	{
		UE_LOG(LogTemp, Error, TEXT("%s"), NewMessageButtonError);
		return;
	}

	//Safety check
	if (WidgetSwitcher_MainSwitcher)
	{
		WidgetSwitcher_MainSwitcher->SetActiveWidgetIndex(ValueOne);
	}
	else
	{
		UE_LOG(LogTemp, Error, TEXT("%s"), MainSwitcherError);
		return;
	}

	//Array to save all zones
	TArray<AActor*> Zones;

	//Look for every relevant actor in world
	UGameplayStatics::GetAllActorsOfClass(GetWorld(), AChatTriggerOvernight::StaticClass(), Zones);

	//Save the last encontered chat index
	int32 LastChatIndex = ValueZero;

	//Go through all found chat triggers
	for (AActor* Actor : Zones)
	{
		//Cast actor
		AChatTriggerOvernight* Zone = Cast<AChatTriggerOvernight>(Actor);

		//If cast fails, go to next actor
		if (!Zone)
		{
			UE_LOG(LogTemp, Error, TEXT("%s"), ZoneCastError);
			continue;
		}

		//Display the last (highest) index
		LastChatIndex = FMath::Max(LastChatIndex, Zone->GetChatIndex());
	}

	//Safety check
	if (WidgetSwitcher_ChatSwitcher)
	{
	//Always display the latest highest discovered chat
	WidgetSwitcher_ChatSwitcher->SetActiveWidgetIndex(LastChatIndex);
	}
	else
	{
		UE_LOG(LogTemp, Error, TEXT("%s"), ChatSwitcherError);
		return;
	}
}

/// <summary>
/// The logic for the back button of the chat app, that let's the player
/// return to the phone home screen, through the method of the
/// charatcter controller.
/// </summary>
void UChatAppOvernight::OnMainBackButtonClicked()
{
	//Get player controller
	APlayerController* PC = UGameplayStatics::GetPlayerController(this, ValueZero);
	if (!PC)
	{
		UE_LOG(LogTemp, Error, TEXT("%s"), PlayerControllerError);
		return;
	}

	//Cast the pawn to character class
	AProjectOvernightCharacter* PlayerCharacter = Cast<AProjectOvernightCharacter>(PC->GetPawn());

	//Safety check
	if (PlayerCharacter)
	{
		//The method of the character controller to get back to phone home screen
		PlayerCharacter->InitiateHomeScreen();
	}
	else
	{
		UE_LOG(LogTemp, Error, TEXT("%s"), PlayerCharacterError);
		return;
	}


}

/// <summary>
/// The logic for the back button inside of the chat,
/// to return back to the chat selection.
/// </summary>
void UChatAppOvernight::OnChatBackButtonClicked()
{
	//Security check
	if (WidgetSwitcher_MainSwitcher)
	{
		//Activate the default chat widget
		WidgetSwitcher_MainSwitcher->SetActiveWidgetIndex(ValueZero);
	}
	else
	{
		UE_LOG(LogTemp, Error, TEXT("%s"), MainSwitcherError);
		return;
	}
}
