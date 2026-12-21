// Overnight | Niklas Mosbach | PickUpWidgetOvernight.cpp
// Project revision 17f6467 | Source/ProjectOvernight/Private/PickUpWidgetOvernight.cpp
// Git attributes this revision to niklasliam. Engine templates and team assets are separate.

#include "PickUpWidgetOvernight.h"
#include "TimerManager.h"
#include "Components/TextBlock.h"

/// <summary>
/// Is responsible for setting the Textblock visibility to visible,
/// for a set period of time.
/// </summary>
/// <param name="ItemName">The name of the Item that will be displayed when pick up occours</param>
void UPickUpWidgetOvernight::ShowPickUpText(const FText& ItemName)
{
	//Safety check to make sure both textblocks are valid
	if (!TextBlock_Name || !TextBlock_PickUp)
	{
		return;
	}

	//Safety check
	if (TextBlock_Name)
	{
	//Set the the Textblock name
	TextBlock_Name->SetText(ItemName);

	//Make Textblock visible after pick up happened
	TextBlock_Name->SetVisibility(ESlateVisibility::Visible);
	}
	else
	{
		UE_LOG(LogTemp, Error, TEXT("%s"), TextBlockError);
		return;
	}

	//Safety check
	if (TextBlock_PickUp)
	{
	//Make Textblock visible after pick up happened
	TextBlock_PickUp->SetVisibility(ESlateVisibility::Visible);
	}
	else
	{
		UE_LOG(LogTemp, Error, TEXT("%s"), SecondTextBlockError);
		return;
	}

	//Check if world is valid to adress timer
	if (GetWorld())
	{
		//Reset the timer
		GetWorld()->GetTimerManager().ClearTimer(HideTimerHandle);

		//Show the text for 2 seconds before hiding it
		GetWorld()->GetTimerManager().SetTimer(HideTimerHandle, this, &UPickUpWidgetOvernight::HideText, TwoSeconds, false);
	}
	else
	{
		UE_LOG(LogTemp, Error, TEXT("%s"), GetWorldError);
		return;
	}
}


/// <summary>
/// Is responsible for setting the Textblock visibility to hidden,
/// after the pick up text has been displayed.
/// </summary>
void UPickUpWidgetOvernight::HideText()
{
	//Safety check to make sure both textblocks are valid
	if (!TextBlock_Name || !TextBlock_PickUp)
	{
		return;
	}

	//Hide both Textblocks
	if (TextBlock_Name)
	{
		TextBlock_Name->SetVisibility(ESlateVisibility::Hidden);
	}
	else
	{
		UE_LOG(LogTemp, Error, TEXT("%s"), TextBlockError);
		return;
	}

	if (TextBlock_PickUp)
	{
		TextBlock_PickUp->SetVisibility(ESlateVisibility::Hidden);
	}
	else
	{
		UE_LOG(LogTemp, Error, TEXT("%s"), SecondTextBlockError);
		return;
	}
}
