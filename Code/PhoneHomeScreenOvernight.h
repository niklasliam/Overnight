// Overnight | Niklas Mosbach | PhoneHomeScreenOvernight.h
// Project revision 17f6467 | Source/ProjectOvernight/Private/PhoneHomeScreenOvernight.h
// Git attributes this revision to niklasliam. Engine templates and team assets are separate.

/*****************************************************************************
* Project: Overnight
* File   : PhoneHomeScreenOvernight.h
* Author : Niklas Mosbach
*
* Description:
* This header is responsible for the phone home screen. It's the "heart" of the
* phone, from where the player gets access to all apps. 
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
#include "Sound/SoundBase.h"
#include "PhoneHomeScreenOvernight.generated.h"

class UButton;

UCLASS()
class UPhoneHomeScreenOvernight : public UUserWidget
{
	GENERATED_BODY()
	
public:

	virtual void NativeConstruct() override;

	UFUNCTION()
	void HideAllPhoneWidgets();

protected:

	/// <summary>
	/// The player controller of the game.
	/// </summary>
	UPROPERTY()
	APlayerController* PC = nullptr;

	/// <summary>
	/// The button for opening the uber app.
	/// </summary>
	UPROPERTY(meta = (BindWidget))
	UButton* UberAppButton = nullptr;

	/// <summary>
	/// The button for opening the map app.
	/// </summary>
	UPROPERTY(meta = (BindWidget))
	UButton* MapAppButton = nullptr;

	/// <summary>
	/// The button for opening the chat app.
	/// </summary>
	UPROPERTY(meta = (BindWidget))
	UButton* ChatAppButton = nullptr;

	/// <summary>
	/// The widget of the uber app.
	/// </summary>
	UPROPERTY()
	UUserWidget* UberAppWidget = nullptr;

	/// <summary>
	/// The widget of the map app.
	/// </summary>
	UPROPERTY()
	UUserWidget* MapAppWidget = nullptr;

	/// <summary>
	/// The widget of the chat app.
	/// </summary>
	UPROPERTY()
	UUserWidget* ChatAppWidget = nullptr;

	/// <summary>
	/// The uber app widget class.
	/// </summary>
	UPROPERTY(EditDefaultsOnly, Category = "App-Class")
	TSubclassOf<UUserWidget> UberAppWidgetClass;

	/// <summary>
	/// The map app widget class.
	/// </summary>
	UPROPERTY(EditDefaultsOnly, Category = "App-Class")
	TSubclassOf<UUserWidget> MapAppWidgetClass;

	/// <summary>
	/// The chat app widget class.
	/// </summary>
	UPROPERTY(EditDefaultsOnly, Category = "App-Class")
	TSubclassOf<UUserWidget> ChatAppWidgetClass;

	/// <summary>
	/// The voice line that plays, when uber app was opened for the first time.
	/// </summary>
	UPROPERTY(EditAnywhere, BlueprintReadWrite, meta = (AllowPrivateAccess = true))
	USoundBase* UberSound;

	/// <summary>
	/// The voice line that plays, when map app was opened for the first time.
	/// </summary>
	UPROPERTY(EditAnywhere, BlueprintReadWrite, meta = (AllowPrivateAccess = true))
	USoundBase* MapSound;

	/// <summary>
	/// To check if the uber sound has already played (it should only play once)
	/// </summary>
	bool bUberSoundPlayed = false;
	/// <summary>
	/// To check if the map sound has already played (it should only play once)
	/// </summary>
	bool bMapSoundPlayed = false;

	/// <summary>
	/// For the 0 value.
	/// </summary>
	const int32 ValueZero = 0;
	/// <summary>
	/// For the float 1 value.
	/// </summary>
	const float FloatValueOne = 1.0f;

	/// <summary>
	/// Constants for literals:
	/// </summary>
	inline static const TCHAR* UberAppWidgetError = TEXT("Uber app widget couldn't be found");
	inline static const TCHAR* UberAppWidgetClassError = TEXT("Uber app widget class couldn't be found");
	inline static const TCHAR* MapAppWidgetError = TEXT("Map app widget couldn't be found");
	inline static const TCHAR* MapAppWidgetClassError = TEXT("Map app widget class couldn't be found");
	inline static const TCHAR* ChatAppWidgetError = TEXT("Chat app widget couldn't be found");
	inline static const TCHAR* ChatAppWidgetClassError = TEXT("Chat app widget class couldn't be found");
	inline static const TCHAR* UberAppButtonError = TEXT("Uber app button couldn't be found");
	inline static const TCHAR* MapAppButtonError = TEXT("Map app button couldn't be found");
	inline static const TCHAR* ChatAppButtonError = TEXT("Chat app button couldn't be found");
	inline static const TCHAR* UberMainSwitcherError = TEXT("Uber main switcher couldn't be found");
	inline static const TCHAR* CastingError = TEXT("Couldn't cast to uber app widget class");
	inline static const TCHAR* MapCastingError = TEXT("Couldn't cast to map app widget class");
	inline static const TCHAR* ChatMainSwitcherError = TEXT("Chat main switcher couldn't be found");
	inline static const TCHAR* ChatCastingError = TEXT("Couldn't cast to chat app widget class");

	UFUNCTION()
	void OnUberAppButtonClicked();

	UFUNCTION()
	void OnMapAppButtonClicked();

	UFUNCTION()
	void OnChatAppButtonClicked();

};
