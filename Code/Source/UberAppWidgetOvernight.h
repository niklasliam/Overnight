// Overnight | Niklas Mosbach | UberAppWidgetOvernight.h
// Project revision 17f6467 | Source/ProjectOvernight/Private/UberAppWidgetOvernight.h
// Git attributes this revision to niklasliam. Engine templates and team assets are separate.

/*****************************************************************************
* Project: Overnight
* File   : UberAppWidgetOvernight.h
* Author : Niklas Mosbach
*
* Description:
* This header is responsible for the uber app. It allows the player to call an
* uber, but only once, after that the app will never be able
* to call an uber again.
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
#include "UberAppWidgetOvernight.generated.h"

class UButton;
class UWidgetSwitcher;
class UUniformGridPanel;
class AProjectOvernightCharacter;

UCLASS()
class UUberAppWidgetOvernight : public UUserWidget
{
	GENERATED_BODY()

public:

	virtual void NativeConstruct() override;

	/// <summary>
	/// The main switcher for the uber app.
	/// </summary>
	UPROPERTY(meta = (BindWidget))
	UWidgetSwitcher* WidgetSwitcherMainSwitcher = nullptr;

protected:

	/// <summary>
	/// The button for calling the uber.
	/// </summary>
	UPROPERTY(meta = (BindWidget))
	UButton* CallUberButton = nullptr;

	/// <summary>
	/// The button for returning to the phone home screen.
	/// </summary>
	UPROPERTY(meta = (BindWidget))
	UButton* UberBackButton = nullptr;

	/// <summary>
	/// The second button for returning to the phone home screen.
	/// </summary>
	UPROPERTY(meta = (BindWidget))
	UButton* SecondUberBackButton = nullptr;

	/// <summary>
	/// The button for returning to the default uber app widget after calling an uber failed.
	/// </summary>
	UPROPERTY(meta = (BindWidget))
	UButton* NoConnectionBackButton = nullptr;

	/// <summary>
	/// The player controller of the game.
	/// </summary>
	UPROPERTY()
	APlayerController* PC = nullptr;

	/// <summary>
	/// The character of the game.
	/// </summary>
	UPROPERTY()
	AProjectOvernightCharacter* Character = nullptr;

	/// <summary>
	/// To handle the time for the fade.
	/// </summary>
	UPROPERTY()
	FTimerHandle UberFadeTimerHandle;

	/// <summary>
	/// To handle the time for the fade.
	/// </summary>
	UPROPERTY()
	FTimerHandle TeleportTimerHandle;

	/// <summary>
	/// Check if the uber has already been called.
	/// </summary>
	bool bUberWasCalled = false;
	/// <summary>
	/// The value for 0.
	/// </summary>
	const int32 ValueZero = 0;
	/// <summary>
	/// The value for 1.
	/// </summary>
	const int32 ValueOne = 1;
	/// <summary>
	/// The value for 2.
	/// </summary>
	const int32 ValueTwo = 2;
	/// <summary>
	/// The float value for 0.
	/// </summary>
	const float FloatValueZero = 0.0f;
	/// <summary>
	/// The float value for 1.
	/// </summary>
	const float FloatValueOne = 1.0f;
	/// <summary>
	/// The float value for 4.
	/// </summary>
	const float FloatValueFour = 4.0f;
	/// <summary>
	/// The float value for the x value of the location vivian spawns at.
	/// </summary>
	const float LocationXValue = -23761.0f;
	/// <summary>
	/// The float value for the y value of the location vivian spawns at.
	/// </summary>
	const float LocationYValue = 5000.0f;
	/// <summary>
	/// The float value for the z value of the location vivian spawns at.
	/// </summary>
	const float LocationZValue = 5000.0f;
	/// <summary>
	/// The float value for the y value of the rotation for vivian's spawn.
	/// </summary>
	const float RotationYValue = 270.0f;

	/// <summary>
	/// Constants for literals:
	/// </summary>
	inline static const TCHAR* WidgetMainSwitcherError = TEXT("Widget main switcher couldn't be found");
	inline static const TCHAR* UberButtonError = TEXT("Uber button switcher couldn't be found");
	inline static const TCHAR* UberBackButtonError = TEXT("Uber back button switcher couldn't be found");
	inline static const TCHAR* NoConnectionBackButtonError = TEXT("No connection back button switcher couldn't be found");
	inline static const TCHAR* WasCalledBackButtonError = TEXT("Was called back button switcher couldn't be found");
	inline static const TCHAR* PlayerCharacterCastError = TEXT("Player character cast failed");
	inline static const TCHAR* CharacterError = TEXT("Character couldn't be found");
	inline static const TCHAR* PlayerControllerError = TEXT("Player controller couldn't be found");
	inline static const TCHAR* GameInstanceCastError = TEXT("Cast to game instance failed");
	inline static const TCHAR* SpawnAICastError = TEXT("Cast to spawn AI failed");

	UFUNCTION()
	void OnCallUberButtonClicked();

	UFUNCTION()
	void OnUberBackButtonClicked();

	UFUNCTION()
	void OnNoConnectionBackButtonClicked();

	UFUNCTION()
	void InitiateUber();

	UFUNCTION()
	void ShowNoConnection();

	UFUNCTION()
	void InitiateBack();

	UFUNCTION()
	void StartFading();

	UFUNCTION()
	void StartTeleport();
};
