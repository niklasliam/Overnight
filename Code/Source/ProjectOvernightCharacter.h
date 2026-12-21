// Overnight | Niklas Mosbach | ProjectOvernightCharacter.h
// Project revision 17f6467 | Source/ProjectOvernight/ProjectOvernightCharacter.h
// Shared file. Other contributors in this revision: BigMoneyMichael.
// My work includes input, movement, sprint, crouch, pause, phone, focus and zone handling.
// Michael Zill implemented inventory, interaction, overlap and dialogue hooks.
// Movement and input extend Unreal template code. Shared setup and checks are retained.
// Changes by teammates are identified below by original line number.
// BigMoneyMichael | 16-17, 47-48, 58-81, 379-382, 411-417, 450, 452, 454-455, 487-488, 491-493, 495-501, 503-521, 529

// Copyright Epic Games, Inc. All Rights Reserved.
/*****************************************************************************
* Project: Overnight
* File   : ProjectOvernightCharacter.h
* Author : Niklas Mosbach
*
* Description:
* This header is responsible for the player character and everything about it.
* This was created, using and expanding the existing template from Epic Games
* for the functions:
* AProjectOvernightCharacter, NotifyControllerChanged, SetupPlayerInputComponent,
* Move and Look.
*
* The follwowing functions where created by Michael Zill, because he needed them
* for being able to implement his own code:
* Interact, HandleBoxBeginOverlap, HandleBoxEndOverlap, Inventory, OpenInventory, CloseInventory
* OnDialogueEnded and OnDialogueStarted.
*
* Every other function was created by Niklas and enables the player character to:
* Sprint, Crouch, Pause, Use the Phone, Return to the Homescreen while using the phone,
* regain focus after the cutscene and getting the current zone the player stands in for the fitting apps.
*
* These coded instructions, statements, and computer programs contain
* proprietary information of the author and are protected by Federal
* copyright law. They may not be disclosed to third parties or copied
* or duplicated in any form, in whole or in part, without the prior
* written consent of the author.
******************************************************************************/

#pragma once

#include "CoreMinimal.h"
#include "GameFramework/Character.h"
#include "Logging/LogMacros.h"
#include "Sound/SoundBase.h"
#include "DialogueSystem/DialogueHandlerOvernight.h"
#include "ProjectOvernightCharacter.generated.h"

class USpringArmComponent;
class UCameraComponent;
class UInputMappingContext;
class UInputAction;
class UPickUpWidgetOvernight;
class UPhoneHomeScreenOvernight;
struct FInputActionValue;
class AZonesOvernight;
class UBoxComponent;
class UInventoryWidgetOvernight;
class APawn;

DECLARE_LOG_CATEGORY_EXTERN(LogTemplateCharacter, Log, All);

UCLASS(config=Game)
class AProjectOvernightCharacter : public ACharacter
{
	GENERATED_BODY()

public:
	enum class EPlayerState : int32
	{
		None = 0 UMETA(Hidden),
		Gameplay,
		Phone,
		PauseMenu,
		Inventory,
		Dialogue
	};

private:
	EPlayerState CurrentPlayerState = EPlayerState::Gameplay;

	// Called from DialogueHandler when dialogue starts
	// (Created by Michael Zill)
	UFUNCTION()
	void OnDialogueStarted();

	// Called from DialogueHandler when dialogue ends
	// (Created by Michael Zill)
	UFUNCTION()
	void OnDialogueEnded();

	/** Camera boom positioning the camera behind the character */
	UPROPERTY(VisibleAnywhere, BlueprintReadOnly, Category = Camera, meta = (AllowPrivateAccess = "true"))
	USpringArmComponent* CameraBoom = nullptr;

	/** Follow camera */
	UPROPERTY(VisibleAnywhere, BlueprintReadOnly, Category = Camera, meta = (AllowPrivateAccess = "true"))
	UCameraComponent* FollowCamera = nullptr;

	/** MappingContext */
	UPROPERTY(EditAnywhere, BlueprintReadOnly, Category = Input, meta = (AllowPrivateAccess = "true"))
	UInputMappingContext* DefaultMappingContext = nullptr;

	/** Jump Input Action */
	UPROPERTY(EditAnywhere, BlueprintReadOnly, Category = Input, meta = (AllowPrivateAccess = "true"))
	UInputAction* JumpAction = nullptr;

	/** Move Input Action */
	UPROPERTY(EditAnywhere, BlueprintReadOnly, Category = Input, meta = (AllowPrivateAccess = "true"))
	UInputAction* MoveAction = nullptr;

	/** Look Input Action */
	UPROPERTY(EditAnywhere, BlueprintReadOnly, Category = Input, meta = (AllowPrivateAccess = "true"))
	UInputAction* LookAction = nullptr;

	/// <summary>
	/// Sprint input Action.
	/// </summary>
	UPROPERTY(EditAnywhere, BlueprintReadOnly, Category = Input, meta = (AllowPrivateAccess = "true"))
	UInputAction* SprintAction = nullptr;

	/// <summary>
	/// Crouch input Action.
	/// </summary>
	UPROPERTY(EditAnywhere, BlueprintReadOnly, Category = Input, meta = (AllowPrivateAccess = "true"))
	UInputAction* CrouchAction = nullptr;

	/// <summary>
	/// Interact input Action.
	/// </summary>
	UPROPERTY(EditAnywhere, BlueprintReadOnly, Category = Input, meta = (AllowPrivateAccess = "true"))
	UInputAction* InteractAction = nullptr;

	/// <summary>
	/// Pause input Action.
	/// </summary>
	UPROPERTY(EditAnywhere, BlueprintReadOnly, Category = Input, meta = (AllowPrivateAccess = "true"))
	UInputAction* PauseAction = nullptr;

	/// <summary>
	/// Phone input Action.
	/// </summary>
	UPROPERTY(EditAnywhere, BlueprintReadOnly, Category = Input, meta = (AllowPrivateAccess = "true"))
	UInputAction* PhoneAction = nullptr;

	/// <summary>
	/// Return input Action.
	/// </summary>
	UPROPERTY(EditAnywhere, BlueprintReadOnly, Category = Input, meta = (AllowPrivateAccess = "true"))
	UInputAction* ReturnAction = nullptr;

	/// <summary>
	/// Inventory input Action.
	/// </summary>
	UPROPERTY(EditAnywhere, BlueprintReadOnly, Category = Input, meta = (AllowPrivateAccess = "true"))
	UInputAction* InventoryAction = nullptr;

	/// <summary>
	/// The pick up widget class.
	/// </summary>
	UPROPERTY(EditDefaultsOnly, Category = "UI-Class")
	TSubclassOf<UUserWidget> PickUpWidgetClass;

	/// <summary>
	/// The pause menu widget class.
	/// </summary>
	UPROPERTY(EditDefaultsOnly, Category = "UI-Class")
	TSubclassOf<UUserWidget> PauseMenuWidgetClass;

	/// <summary>
	/// The phone home screen widget class.
	/// </summary>
	UPROPERTY(EditDefaultsOnly, Category = "UI-Class")
	TSubclassOf<UUserWidget> PhoneHomeScreenWidgetClass;

	/// <summary>
	/// The uber app widget class.
	/// </summary>
	UPROPERTY(EditDefaultsOnly, Category = "UI-Class")
	TSubclassOf<UUserWidget> UberAppWidgetClass;

	/// <summary>
	/// The map app widget class.
	/// </summary>
	UPROPERTY(EditDefaultsOnly, Category = "UI-Class")
	TSubclassOf<UUserWidget> MapAppWidgetClass;

	/// <summary>
	/// The chat app widget class.
	/// </summary>
	UPROPERTY(EditDefaultsOnly, Category = "UI-Class")
	TSubclassOf<UUserWidget> ChatAppWidgetClass;

	/// <summary>
	/// The pick up widget.
	/// </summary>
	UPROPERTY()
	UPickUpWidgetOvernight* PickUpWidget = nullptr;

	/// <summary>
	/// The pause menu widget.
	/// </summary>
	UPROPERTY()
	UUserWidget* PauseMenuWidget = nullptr;

	/// <summary>
	/// The phone home screen widget.
	/// </summary>
	UPROPERTY()
	UUserWidget* PhoneHomeScreenWidget = nullptr;

	/// <summary>
	/// The uber app widget.
	/// </summary>
	UPROPERTY()
	UUserWidget* UberAppWidget = nullptr;

	/// <summary>
	/// The chat app widget.
	/// </summary>
	UPROPERTY()
	UUserWidget* ChatAppWidget = nullptr;

	/// <summary>
	/// The map app widget.
	/// </summary>
	UPROPERTY()
	UUserWidget* MapAppWidget = nullptr;

	/// <summary>
	/// The control over the phone home screen.
	/// </summary>
	UPROPERTY()
	UPhoneHomeScreenOvernight* PhoneControl = nullptr;

	/// <summary>
	/// The player controller of the game.
	/// </summary>
	UPROPERTY()
	APlayerController* PC = nullptr;

	/// <summary>
	/// The character of the game.
	/// </summary>
	UPROPERTY()
	ACharacter* Character = nullptr;

	/// <summary>
	/// The pawn that is needed for the animation.
	/// </summary>
	UPROPERTY()
	APawn* PCPawn = nullptr;

	/// <summary>
	/// The character that is needed for the animation.
	/// </summary>
	UPROPERTY()
	AProjectOvernightCharacter* CharacterPawn = nullptr;

	/// <summary>
	/// For identifying the current zone the player stands in.
	/// </summary>
	UPROPERTY()
	AZonesOvernight* CurrentZone = nullptr;

	UPROPERTY(EditAnywhere, Category = "Phone Animation")

	/// <summary>
	/// The Montage for the Phone animation.
	/// </summary>
	UAnimMontage* TakeOutPhoneMontage = nullptr;

	/// <summary>
	/// The sound for notifications.
	/// </summary>
	UPROPERTY(EditAnywhere, BlueprintReadWrite, meta = (AllowPrivateAccess = true))
	USoundBase* NotificationSound;

	/// <summary>
	/// The sound for the monolog.
	/// </summary>
	UPROPERTY(EditAnywhere, BlueprintReadWrite, meta=(AllowPrivateAccess = true))
	USoundBase* MonologSound;

	/// <summary>
	/// A time handler to add breaks.
	/// </summary>
	FTimerHandle WaitTimerHandle;

	/// <summary>
	/// For the value 0.
	/// </summary>
	const float ValueZero = 0.0f;
	/// <summary>
	/// For the value 0.15.
	/// </summary>
	const float ValueZeroOneFive = 0.15f;
	/// <summary>
	/// For the value 1.
	/// </summary>
	const float ValueOne = 1.0f;
	/// <summary>
	/// For the value 3.
	/// </summary>
	const float ValueThree = 3.0f;
	/// <summary>
	/// For the value 10.
	/// </summary>
	const float ValueTen = 10.0f;
	/// <summary>
	/// The default sprint value.
	/// </summary>
	const float DefaultSprintSpeed = 600.0f;
	/// <summary>
	/// The default walk value.
	/// </summary>
	const float DefaultWalkSpeed = 400.0f;
	/// <summary>
	/// The default crouch value.
	/// </summary>
	const float DefaultCrouchSpeed = 100.0f;
	/// <summary>
	/// The capsule collision x value.
	/// </summary>
	const float CollisionCapsuleX = 42.0f;
	/// <summary>
	/// The capsule collision y value.
	/// </summary>
	const float CollisionCapsuleY = 96.0f;
	/// <summary>
	/// The rotation rate x value.
	/// </summary>
	const float RotationRateY = 500.0f;
	/// <summary>
	/// The default air control value.
	/// </summary>
	const float DefaultAirControl = 0.35f;
	/// <summary>
	/// The default min. analog walking value.
	/// </summary>
	const float DefaultMinAnalogWalkSpeed = 20.0f;
	/// <summary>
	/// The default min. yaw value.
	/// </summary>
	const float DefaultMinYawValue = -60.0f;
	/// <summary>
	/// The default max. yaw value.
	/// </summary>
	const float DefaultMaxYawValue = 45.0f;
	/// <summary>
	/// The default breaking deceleration walking value.
	/// </summary>
	const float DefaultBrakingDecelerationWalking = 2000.0f;
	/// <summary>
	/// The default breaking deceleration falling value.
	/// </summary>
	const float DefaultBrakingDecelerationFalling = 1500.0f;
	/// <summary>
	/// The default target arm length value.
	/// </summary>
	const float DefaultTargetArmLength = 400.0f;

	UPROPERTY(EditAnywhere, Category = Camera)
	float DefaultCameraDistance = 270.0f;

	UPROPERTY(EditAnywhere, Category = Camera)
	float SprintCameraDistance = 330.0f;

	float TargetZoom;

	/// <summary>
	/// Constants for literals:
	/// </summary>
	const FName Player = "Player";
	inline static const TCHAR* CameraBoomText = TEXT("CameraBoom");
	inline static const TCHAR* FollowCameraText = TEXT("FollowCamera");
	inline static const TCHAR* FailedToFindEnhancedInput = TEXT("'%s' Failed to find an Enhanced Input component! This template is built to use the Enhanced Input system. If you intend to use the legacy system, then you will need to update this C++ file.");
	inline static const TCHAR* BeginPlayMessage = TEXT("BeginPlay: Character initialized");
	inline static const TCHAR* PickUpWidgetError = TEXT("Pick up widget couldn't be found");
	inline static const TCHAR* PickUpWidgetClassError = TEXT("Pick up widget class couldn't be found");
	inline static const TCHAR* PauseMenuWidgetError = TEXT("Pause menu widget couldn't be found");
	inline static const TCHAR* PlayerControllerError = TEXT("Player controller couldn't be found");
	inline static const TCHAR* PhoneHomeScreenWidgetError = TEXT("Phone home screen widget couldn't be found");
	inline static const TCHAR* CharacterError = TEXT("Character couldn't be found");
	inline static const TCHAR* PhoneHomeScreenCastError = TEXT("Cast to phone homescreen class wasn't possible");
	inline static const TCHAR* PauseCastError = TEXT("Cast pause class wasn't possible");
	inline static const TCHAR* MonologSoundError = TEXT("Monolog sound couldn't be found");
	inline static const TCHAR* NotificationSoundError = TEXT("Notification sound couldn't be found");
	inline static const TCHAR* DialogueHandlerError = TEXT("Dialogue handler couldn't be found");
	inline static const TCHAR* InventoryWidgetError = TEXT("Inventory widget couldn't be found");
	inline static const TCHAR* GameModeError = TEXT("Game mode couldn't be found");

public:

	/** Returns CameraBoom subobject **/
	FORCEINLINE class USpringArmComponent* GetCameraBoom() const { return CameraBoom; }

	/** Returns FollowCamera subobject **/
	FORCEINLINE class UCameraComponent* GetFollowCamera() const { return FollowCamera; }
	AZonesOvernight* GetCurrentZone() const;

	AProjectOvernightCharacter();

	void SetCurrentZone(AZonesOvernight* NewZone);

	//Called for returning to homescreen if phone is opened
	void InitiateHomeScreen();

	//Called for unpausing the game
	void UnpauseGame();

	//Called for closing phone
	void ClosePhone();

	//Called for using the phone
	void HandlePhone();

	//Called for returning to Vivian after the uber scene
	void RegainFocus();

	/// <summary>
	/// For remotely changing the player state. Used to prevent dialogue menu opening during jeffreys teleport section.
	/// (Created by Michael Zill)
	/// </summary>
	/// <param name="NewState">New state to transition to</param>
	void SetPlayerState(EPlayerState NewState);

	/// <summary>
	/// For checking if the character is crouching.
	/// </summary>
	UPROPERTY(VisibleAnywhere, BlueprintReadOnly, Category = "State")
	bool bIsCrouching = false;

protected:

	/// <summary>
	/// For checking if the character is sprinting.
	/// </summary>
	UPROPERTY(VisibleAnywhere, BlueprintReadOnly, Category = "State")
	bool bIsSprinting = false;

	/// <summary>
	/// For checking if the game is paused.
	/// </summary>
	UPROPERTY(VisibleAnywhere, BlueprintReadOnly, Category = "State")
	bool bIsPaused = false;

	/// <summary>
	/// So the phone animation doesn't trigger, when the user returns to the phone home screen.
	/// </summary>
	UPROPERTY(VisibleAnywhere, BlueprintReadOnly, Category = "State")
	bool bAnimationStatusIsChanging = false;

	/// <summary>
	/// For checking if the phone is opened.
	/// </summary>
	UPROPERTY(VisibleAnywhere, BlueprintReadOnly, Category = "State")
	bool bIsOpen = false;

	// DialogueHandler for starting, playing and ending dialogues
	UPROPERTY(VisibleAnywhere)
	UDialogueHandlerOvernight* dialogHandler = nullptr;

	// Box collider for interaction
	UBoxComponent* InteractionBox = nullptr;

	/** Called for movement input */
	void Move(const FInputActionValue& Value);

	/** Called for looking input */
	void Look(const FInputActionValue& Value);

	/** Called for sprinting input */
	void StartSprint();

	//Called for ending sprint
	void StopSprint();

	//Called for crouching input
	void StartCrouch ();

	//Called for ending crouch
	void StopCrouch();;

	//Called for pausing input
	void Pause();

	//Called for pausing the game
	void PauseGame();

	//Called to open the phone
	void OpenPhone();

	//Play the monolog after a brake
	void PlayMonolog();

	//Called for toggling the inventory
	// (Created by Michael Zill)
	void Inventory();

	// Called for opening the inventory
	// (Created by Michael Zill)
	void OpenInventory();

	// Called for closing the inventory
	// (Created by Michael Zill)
	void CloseInventory();

	// Called for interacting with NPCs/Objects
	// (Created by Michael Zill)
	void Interact();

	// Callback for when something enters the interaction box
	// (Created by Michael Zill)
	UFUNCTION()
	void HandleBoxBeginOverlap(UPrimitiveComponent* OverlappedComponent, AActor* OtherActor, UPrimitiveComponent* OtherComp, int32 OtherBodyIndex, bool bFromSweep, const FHitResult& SweepResult);

	// Callback for when something leaves the interaction box
	// (Created by Michael Zill)
	UFUNCTION()
	void HandleBoxEndOverlap(UPrimitiveComponent* OverlappedComp, AActor* OtherActor, UPrimitiveComponent* OtherComp, int32 OtherBodyIndex);

	// The inventory widget class.
	// (Created by Michael Zill)
	UPROPERTY(EditAnywhere, Category = "UI-Class", meta = (AllowPrivateAccess = true))
	TSubclassOf<UUserWidget> InventoryWidgetClass = nullptr;

	// The inventory widget.
	UPROPERTY()
	UInventoryWidgetOvernight* InventoryWidget = nullptr;

	virtual void NotifyControllerChanged() override;

	virtual void SetupPlayerInputComponent(class UInputComponent* PlayerInputComponent) override;

	virtual void BeginPlay() override;

	virtual void Tick(float DealtaTime) override;
};
