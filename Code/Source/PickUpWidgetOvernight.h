// Overnight | Niklas Mosbach | PickUpWidgetOvernight.h
// Project revision 17f6467 | Source/ProjectOvernight/Private/PickUpWidgetOvernight.h
// Git attributes this revision to niklasliam. Engine templates and team assets are separate.

/*****************************************************************************
* Project: Overnight
* File   : PickUpWidgetOvernight.h
* Author : Niklas Mosbach
*
* Description:
* This header is responsible for the pick up text that will be displayed when
* the player interacts and picks and item up. The name and message,
* as well as the duration of the pick up message are managed here.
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
#include "PickUpWidgetOvernight.generated.h"

class UTextBlock;

UCLASS()
class UPickUpWidgetOvernight : public UUserWidget
{
	GENERATED_BODY()

protected:

	/// <summary>
	/// The name of the object for the textblock.
	/// </summary>
	UPROPERTY(meta = (BindWidget))
	UTextBlock* TextBlock_Name = nullptr;

	/// <summary>
	/// The message of for the textblock.
	/// </summary>
	UPROPERTY(meta = (BindWidget))
	UTextBlock* TextBlock_PickUp = nullptr;

	/// <summary>
	/// The time handler for the pick up message.
	/// </summary>
	FTimerHandle HideTimerHandle;

	/// <summary>
	/// The displaying time for the message.
	/// </summary>
	const float TwoSeconds = 2.0f;

	/// <summary>
	/// Constants for literals:
	/// </summary>
	inline static const TCHAR* TextBlockError = TEXT("Text block name couldn't be found");
	inline static const TCHAR* SecondTextBlockError = TEXT("Second text block couldn't be found");
	inline static const TCHAR* GetWorldError = TEXT("Couldn't get the world");

public:

	UFUNCTION(BlueprintCallable)
	void ShowPickUpText(const FText& ItemName);

private:

	void HideText();
};
