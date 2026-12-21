// Overnight | Niklas Mosbach | ChatAppOvernight.h
// Project revision 17f6467 | Source/ProjectOvernight/Private/ChatAppOvernight.h
// Git attributes this revision to niklasliam. Engine templates and team assets are separate.

/*****************************************************************************
* Project: Overnight
* File   : ChatAppOvernight.h
* Author : Niklas Mosbach
*
* Description:
* This header is responsible for the chat app of the phone. It will manage
* the chat selection, the active chats as well as the navigation of the app.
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
#include "ChatAppOvernight.generated.h"

class UButton;
class UWidgetSwitcher;
class UUniformGridPanel;
class AChatTriggerOvernight;

UCLASS()
class UChatAppOvernight : public UUserWidget
{
	GENERATED_BODY()

public:

	virtual void NativeConstruct() override;

	/// <summary>
	/// The main switcher of the chat app.
	/// </summary>
	UPROPERTY(meta = (BindWidget))
	UWidgetSwitcher* WidgetSwitcher_MainSwitcher = nullptr;

	/// <summary>
	/// The switcher for the chats themselves.
	/// </summary>
	UPROPERTY(meta = (BindWidget))
	UWidgetSwitcher* WidgetSwitcher_ChatSwitcher = nullptr;

protected:

	/// <summary>
	/// The button for the chat with bestie blair, when the button has been clicked before.
	/// </summary>
	UPROPERTY(meta = (BindWidget))
	UButton* FirstChatButton = nullptr;

	/// <summary>
	/// The appearance of the chat button, when it has never been clicked before.
	/// </summary>
	UPROPERTY(meta = (BindWidget))
	UButton* NewMessageButton = nullptr;

	/// <summary>
	/// The back button that leads back to the home screen.
	/// </summary>
	UPROPERTY(meta = (BindWidget))
	UButton* MainBackButton = nullptr;

	/// <summary>
	/// The button that leads back to the default chat app widget.
	/// </summary>
	UPROPERTY(meta = (BindWidget))
	UButton* ChatBackButton = nullptr;

	/// <summary>
	/// The button that leads back to the default chat app widget.
	/// </summary>
	UPROPERTY(meta = (BindWidget))
	UButton* SecondChatBackButton = nullptr;

	/// <summary>
	/// For the value 0.
	/// </summary>
	const float ValueZero = 0.0f;
	/// <summary>
	/// For the value 0.
	/// </summary>
	const float ValueOne = 1.0f;

	/// <summary>
	/// Constants for literals:
	/// </summary>
	inline static const TCHAR* FirstChatButtonError = TEXT("First chat button couldn't be found");
	inline static const TCHAR* NewMessageButtonError = TEXT("New message button couldn't be found");
	inline static const TCHAR* MainBackButtonError = TEXT("Main back button couldn't be found");
	inline static const TCHAR* ChatBackButtonError = TEXT("Chat back button couldn't be found");
	inline static const TCHAR* ChatSwitcherError = TEXT("Chat switcher couldn't be found");
	inline static const TCHAR* MainSwitcherError = TEXT("Main switcher couldn't be found");
	inline static const TCHAR* PlayerCharacterError = TEXT("Player character cast failed");
	inline static const TCHAR* PlayerControllerError = TEXT("Player controller couldn't be found");
	inline static const TCHAR* ZoneCastError = TEXT("Zone cast failed");

	UFUNCTION()
	void OnFirstChatButtonClicked();

	UFUNCTION()
	void OnMainBackButtonClicked();

	UFUNCTION()
	void OnChatBackButtonClicked();
};
