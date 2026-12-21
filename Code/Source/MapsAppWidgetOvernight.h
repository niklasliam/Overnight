// Overnight | Niklas Mosbach | MapsAppWidgetOvernight.h
// Project revision 17f6467 | Source/ProjectOvernight/Private/MapsAppWidgetOvernight.h
// Git attributes this revision to niklasliam. Engine templates and team assets are separate.

/*****************************************************************************
* Project: Overnight
* File   : MapAppWidgetOvernight.h
* Author : Niklas Mosbach
*
* Description:
* This header is responsible for the map app of the phone. When opening
* the app, the current zone the player stands in will be called upon
* and display the correct map or no connection will be displayed if no zone
* could be reached.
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
#include "MapsAppWidgetOvernight.generated.h"

class UWidgetSwitcher;
class UUniformGridPanel;
class AZonesOvernight;
class UButton;
class AProjectOvernightCharacter;

UCLASS()
class UMapsAppWidgetOvernight : public UUserWidget
{
	GENERATED_BODY()

public:

	virtual void NativeConstruct() override;

	UFUNCTION(BlueprintCallable)
	void OpenMapApp();

protected:

	/// <summary>
	/// The widget switcher, that manages every map that can be displayed.
	/// </summary>
	UPROPERTY(meta = (BindWidget))
	UWidgetSwitcher* WidgetSwitcher_MapSwitcher = nullptr;

	/// <summary>
	/// The back button for the first map.
	/// </summary>
	UPROPERTY(meta = (BindWidget))
	UButton* FirstBackButton = nullptr;

	/// <summary>
	/// The back button for the second map.
	/// </summary>
	UPROPERTY(meta = (BindWidget))
	UButton* SecondBackButton = nullptr;

	/// <summary>
	/// The back button for the third map.
	/// </summary>
	UPROPERTY(meta = (BindWidget))
	UButton* ThirdBackButton = nullptr;

	/// <summary>
	/// The back button for the fourth map.
	/// </summary>
	UPROPERTY(meta = (BindWidget))
	UButton* FourthBackButton = nullptr;

	/// <summary>
	/// The back button for the no connection widget.
	/// </summary>
	UPROPERTY(meta = (BindWidget))
	UButton* MainBackButton = nullptr;

	/// <summary>
	/// The player character of the game.
	/// </summary>
	AProjectOvernightCharacter* PlayerCharacter = nullptr;

	/// <summary>
	/// The player controller of the game.
	/// </summary>
	APlayerController* PC = nullptr;

	/// <summary>
	/// For the value 0.
	/// </summary>
	const int32 ValueZero = 0;
	/// <summary>
	/// For the value 1.
	/// </summary>
	const int32 ValueOne = 1;
	/// <summary>
	/// For the value 2.
	/// </summary>
	const int32 ValueTwo = 2;
	/// <summary>
	/// For the value 3.
	/// </summary>
	const int32 ValueThree = 3;
	/// <summary>
	/// For the value 4.
	/// </summary>
	const int32 ValueFour = 4;

	/// <summary>
	/// Constants for literals:
	/// </summary>
	inline static const TCHAR* FirstBackError = TEXT("First back button couldn't be found");
	inline static const TCHAR* SecondBackError = TEXT("Second back button couldn't be found");
	inline static const TCHAR* ThirdBackError = TEXT("Third back button couldn't be found");
	inline static const TCHAR* FourthBackError = TEXT("Fourth back button couldn't be found");
	inline static const TCHAR* MainBackError = TEXT("Main back button couldn't be found");
	inline static const TCHAR* PlayerCastError = TEXT("PlayerCharacter Cast failed");

	UFUNCTION()
	void OnFirstBackButtonClicked();

	UFUNCTION()
	void OnSecondBackButtonClicked();

	UFUNCTION()
	void OnThirdBackButtonClicked();

	UFUNCTION()
	void OnFourthBackButtonClicked();

	UFUNCTION()
	void OnMainBackButtonClicked();

	UFUNCTION()
	void InitiateBack();
};
