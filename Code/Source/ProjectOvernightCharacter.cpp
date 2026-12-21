// Overnight | Niklas Mosbach | ProjectOvernightCharacter.cpp
// Project revision 17f6467 | Source/ProjectOvernight/ProjectOvernightCharacter.cpp
// Additional contributors in the file history: mifeeey.
// Shared file. Other contributors in this revision: BigMoneyMichael.
// My work includes input, movement, sprint, crouch, pause, phone, focus and zone handling.
// Michael Zill implemented inventory, interaction, overlap and dialogue hooks.
// Movement and input extend Unreal template code. Shared setup and checks are retained.
// Other developers’ standalone methods are omitted. See gaps marked below.

// Copyright Epic Games, Inc. All Rights Reserved.

#include "ProjectOvernightCharacter.h"
#include "Engine/LocalPlayer.h"
#include "Camera/CameraComponent.h"
#include "Components/CapsuleComponent.h"
#include "GameFramework/CharacterMovementComponent.h"
#include "GameFramework/SpringArmComponent.h"
#include "GameFramework/Controller.h"
#include "GameFramework/Character.h"
#include "EnhancedInputComponent.h"
#include "EnhancedInputSubsystems.h"
#include "InputActionValue.h"
#include "PhoneHomeScreenOvernight.h"
#include "PauseMenuOvernight.h"
#include "PickUpWidgetOvernight.h"
#include "Blueprint/UserWidget.h"
#include "Blueprint/WidgetLayoutLibrary.h"
#include "Blueprint/WidgetBlueprintLibrary.h"
#include "DialogueSystem/DialogueHandlerOvernight.h"
#include "Animation/AnimMontage.h"
#include "Animation/AnimInstance.h"
#include "Kismet/GameplayStatics.h"
#include "Components/BoxComponent.h"
#include "ProjectOvernight/Private/InventorySystem/InventoryWidgetOvernight.h"
#include "ProjectOvernightGameMode.h"
#include "LogOvernight.h"

DEFINE_LOG_CATEGORY(LogTemplateCharacter);

//////////////////////////////////////////////////////////////////////////
// AProjectOvernightCharacter

AProjectOvernightCharacter::AProjectOvernightCharacter()
{
	PrimaryActorTick.bCanEverTick = true;

	// Set size for collision capsule
	GetCapsuleComponent()->InitCapsuleSize(CollisionCapsuleX, CollisionCapsuleY);

	// Don't rotate when the controller rotates. Let that just affect the camera.
	bUseControllerRotationPitch = false;
	bUseControllerRotationYaw = false;
	bUseControllerRotationRoll = false;

	// Configure character movement
	GetCharacterMovement()->bOrientRotationToMovement = true; // Character moves in the direction of input...
	GetCharacterMovement()->RotationRate = FRotator(ValueZero, RotationRateY, ValueZero); // ...at this rotation rate

	// Note: For faster iteration times these variables, and many more, can be tweaked in the Character Blueprint
	// instead of recompiling to adjust them
	GetCharacterMovement()->AirControl = DefaultAirControl;
	GetCharacterMovement()->MaxWalkSpeed = DefaultWalkSpeed;
	GetCharacterMovement()->MinAnalogWalkSpeed = DefaultMinAnalogWalkSpeed;
	GetCharacterMovement()->BrakingDecelerationWalking = DefaultBrakingDecelerationWalking;
	GetCharacterMovement()->BrakingDecelerationFalling = DefaultBrakingDecelerationFalling;

	// Create a camera boom (pulls in towards the player if there is a collision)
	CameraBoom = CreateDefaultSubobject<USpringArmComponent>(CameraBoomText);
	CameraBoom->SetupAttachment(RootComponent);
	CameraBoom->bUsePawnControlRotation = true; // Rotate the arm based on the controller

	// Create a follow camera
	FollowCamera = CreateDefaultSubobject<UCameraComponent>(FollowCameraText);
	FollowCamera->SetupAttachment(CameraBoom, USpringArmComponent::SocketName);
	// Attach the camera to the end of the boom and let the boom adjust to match the controller orientation
	FollowCamera->bUsePawnControlRotation = false; // Camera does not rotate relative to arm

	CameraBoom->TargetArmLength = DefaultCameraDistance;
	TargetZoom = DefaultCameraDistance;

	// Note: The skeletal mesh and anim blueprint references on the Mesh component (inherited from Character)
	// are set in the derived blueprint asset named ThirdPersonCharacter (to avoid direct content references in C++)
}

//////////////////////////////////////////////////////////////////////////
// Input

void AProjectOvernightCharacter::NotifyControllerChanged()
{
	Super::NotifyControllerChanged();

	// Add Input Mapping Context
	if (APlayerController* PlayerController = Cast<APlayerController>(Controller))
	{
		if (UEnhancedInputLocalPlayerSubsystem* Subsystem =
			ULocalPlayer::GetSubsystem<UEnhancedInputLocalPlayerSubsystem>(PlayerController->GetLocalPlayer()))
		{
			Subsystem->AddMappingContext(DefaultMappingContext, ValueZero);
		}
	}
}

void AProjectOvernightCharacter::SetupPlayerInputComponent(UInputComponent* PlayerInputComponent)
{
	// Set up action bindings
	if (UEnhancedInputComponent* EnhancedInputComponent = Cast<UEnhancedInputComponent>(PlayerInputComponent))
	{

		// Moving
		EnhancedInputComponent->BindAction(MoveAction, ETriggerEvent::Triggered,
			this, &AProjectOvernightCharacter::Move);

		// Looking
		EnhancedInputComponent->BindAction(LookAction, ETriggerEvent::Triggered,
			this, &AProjectOvernightCharacter::Look);

		//Sprint
		EnhancedInputComponent->BindAction(SprintAction, ETriggerEvent::Started,
			this, &AProjectOvernightCharacter::StartSprint);
		EnhancedInputComponent->BindAction(SprintAction, ETriggerEvent::Completed,
			this, &AProjectOvernightCharacter::StopSprint);

		//Crouch
		EnhancedInputComponent->BindAction(CrouchAction, ETriggerEvent::Started,
			this, &AProjectOvernightCharacter::StartCrouch);
		EnhancedInputComponent->BindAction(CrouchAction, ETriggerEvent::Completed,
			this, &AProjectOvernightCharacter::StopCrouch);

		//Pause
		EnhancedInputComponent->BindAction(PauseAction, ETriggerEvent::Completed,
			this, &AProjectOvernightCharacter::Pause);

		//Phone
		EnhancedInputComponent->BindAction(PhoneAction, ETriggerEvent::Completed,
			this, &AProjectOvernightCharacter::HandlePhone);

		//Return
		EnhancedInputComponent->BindAction(ReturnAction, ETriggerEvent::Completed,
			this, &AProjectOvernightCharacter::InitiateHomeScreen);

		//Inventory
		EnhancedInputComponent->BindAction(InventoryAction, ETriggerEvent::Completed,
			this, &AProjectOvernightCharacter::Inventory);

		EnhancedInputComponent->BindAction(InteractAction, ETriggerEvent::Completed,
			this, &AProjectOvernightCharacter::Interact);
	}

	else
	{
		UE_LOG(LogTemplateCharacter, Error, TEXT("%s"), FailedToFindEnhancedInput, *GetNameSafe(this));
	}
}

void AProjectOvernightCharacter::BeginPlay()
{
	Super::BeginPlay();

	CurrentPlayerState = EPlayerState::Gameplay;

	//Get the player controller
	PC = UGameplayStatics::GetPlayerController(this, ValueZero);
	if (PC->PlayerCameraManager)
	{
		//Set the pitch values for the camera
		PC->PlayerCameraManager->ViewPitchMin = DefaultMinYawValue;
		PC->PlayerCameraManager->ViewPitchMax = DefaultMaxYawValue;
	}

	// Get GameMode and cast it to custom GameMode to be able to bind the dialogue delegates
	AProjectOvernightGameMode* GameMode = nullptr;
	AGameModeBase* BaseGameMode = UGameplayStatics::GetGameMode(GetWorld());
	if (BaseGameMode)
	{
		GameMode = Cast<AProjectOvernightGameMode>(UGameplayStatics::GetGameMode(GetWorld()));
	}
	else
	{
		UE_LOG(LogTemp, Error, TEXT("%s"), GameModeError);
		return;
	}

	// Bind Dialogue started and ended callbacks to the GameMode's delegates
	if (GameMode)
	{
		GameMode->OnDialogueStartedDelegate.AddUObject(this, &AProjectOvernightCharacter::OnDialogueStarted);
		GameMode->OnDialogueEndedDelegate.AddUObject(this, &AProjectOvernightCharacter::OnDialogueEnded);
	}
	else
	{
		LOG_ERROR(LogDialogue, GameModeError);
		return;
	}

	//Initial movement speed is default
	GetCharacterMovement()->MaxWalkSpeed = DefaultWalkSpeed;

	//Set crouch and sprint
	bIsSprinting = false;
	bIsCrouching = false;

	UE_LOG(LogTemplateCharacter, Warning, TEXT("%s"), BeginPlayMessage);

	//Create the PickUpWidget that will be used when interacting with items
	if (PickUpWidgetClass)
	{
		PickUpWidget = CreateWidget<UPickUpWidgetOvernight>(GetWorld(), PickUpWidgetClass);

		//If possible add PickUpWidget to viewport
		if (PickUpWidget)
		{
			PickUpWidget->AddToViewport();
		}
		else
		{
			UE_LOG(LogTemp, Error, TEXT("%s"), PickUpWidgetError);
			return;
		}
	}
	else
	{
		UE_LOG(LogTemp, Error, TEXT("%s"), PickUpWidgetClassError);
		return;
	}

	//Create pause menu only once
	if (PauseMenuWidgetClass)
	{
		PauseMenuWidget = CreateWidget<UUserWidget>(PC, PauseMenuWidgetClass);
		if (PauseMenuWidget)
		{
			PauseMenuWidget->AddToViewport();
			PauseMenuWidget->SetVisibility(ESlateVisibility::Hidden);
		}
		else
		{
			UE_LOG(LogTemp, Error, TEXT("%s"), PauseMenuWidgetError);
			return;
		}
	}

	//Set the Input mode to game only
	if (PC)
	{
		FInputModeGameOnly InputMode;

		PC->SetInputMode(InputMode);
		PC->bShowMouseCursor = false;
	}
	else
	{
		UE_LOG(LogTemp, Error, TEXT("%s"), PlayerControllerError);
		return;
	}

	//Add player tag
	Tags.Add(Player);

	dialogHandler = FindComponentByClass<UDialogueHandlerOvernight>();

	InteractionBox = FindComponentByClass<UBoxComponent>();

	// Bind overlap events
	InteractionBox->OnComponentBeginOverlap.AddDynamic(this, &AProjectOvernightCharacter::HandleBoxBeginOverlap);
	InteractionBox->OnComponentEndOverlap.AddDynamic(this, &AProjectOvernightCharacter::HandleBoxEndOverlap);

	if (PC)
	{
		//Start unfade after spawn
		PC->PlayerCameraManager->StartCameraFade(ValueOne, ValueZero, ValueTen, FLinearColor::Black, false, false);
	}

	if (NotificationSound)
	{
		//Play the notification sound
		UGameplayStatics::SpawnSound2D(this, NotificationSound, ValueZeroOneFive);
	}
	else
	{
		UE_LOG(LogTemp, Error, TEXT("%s"), NotificationSoundError);
		return;
	}

	//Initaite brake and play sound after
	GetWorld()->GetTimerManager().SetTimer(WaitTimerHandle,
		this, &AProjectOvernightCharacter::PlayMonolog, ValueThree, false);

	CameraBoom->TargetArmLength = DefaultCameraDistance;
	TargetZoom = DefaultCameraDistance;
}

void AProjectOvernightCharacter::Tick(float DeltaTime)
{
	Super::Tick(DeltaTime);

	bool bIsMoving = GetVelocity().SizeSquared() > 10.0f;

	bool bShouldSprintZoom = bIsSprinting && bIsMoving;

	float Target = bShouldSprintZoom ? SprintCameraDistance : DefaultCameraDistance;

	CameraBoom->TargetArmLength = FMath::FInterpTo(CameraBoom->TargetArmLength, Target, DeltaTime, 5.0f);
}

void AProjectOvernightCharacter::Move(const FInputActionValue& Value)
{
	// input is a Vector2D
	FVector2D MovementVector = Value.Get<FVector2D>();

	if (Controller != nullptr)
	{
		// find out which way is forward
		const FRotator Rotation = Controller->GetControlRotation();
		const FRotator YawRotation(ValueZero, Rotation.Yaw, ValueZero);

		// get forward vector
		const FVector ForwardDirection = FRotationMatrix(YawRotation).GetUnitAxis(EAxis::X);

		// get right vector
		const FVector RightDirection = FRotationMatrix(YawRotation).GetUnitAxis(EAxis::Y);

		// add movement
		AddMovementInput(ForwardDirection, MovementVector.Y);
		AddMovementInput(RightDirection, MovementVector.X);
	}
}

void AProjectOvernightCharacter::Look(const FInputActionValue& Value)
{
	// input is a Vector2D
	FVector2D LookAxisVector = Value.Get<FVector2D>();

	if (Controller != nullptr)
	{
		// add yaw and pitch input to controller
		AddControllerYawInput(LookAxisVector.X);
		AddControllerPitchInput(LookAxisVector.Y);
	}
}

/// <summary>
/// The logic for being able to sprint when holding down shift while walking,
/// by raising the max walk speed.
/// </summary>
void AProjectOvernightCharacter::StartSprint()
{
	//Only works when not crouched
	if (!bIsCrouching && !bIsOpen)
	{
		bIsSprinting = true;
		//Set speed to default sprint speed
		GetCharacterMovement()->MaxWalkSpeed = DefaultSprintSpeed;

		TargetZoom = SprintCameraDistance;

		/*CameraBoom->TargetArmLength = SprintCameraDistance;*/
	}
}

/// <summary>
/// The logic for being able to stop the sprint when releasing shift while sprinting,
/// by lowering the max walk speed, to default walk speed.
/// </summary>
void AProjectOvernightCharacter::StopSprint()
{
	//Only works when not crouched
	if (!bIsCrouching && !bIsOpen)
	{
		bIsSprinting = false;
		//Reset speed to default speed
		GetCharacterMovement()->MaxWalkSpeed = DefaultWalkSpeed;

		TargetZoom = DefaultCameraDistance;

		/*CameraBoom->TargetArmLength = DefaultCameraDistance;*/
	}
}

/// <summary>
/// The logic for being able to crouch when holding down strg/ctrl while walking,
/// by lowering the max walk speed.
/// </summary>
void AProjectOvernightCharacter::StartCrouch()
{
	//Only works when not sprinting
	if (!bIsSprinting)
	{
		bIsCrouching = true;
		GetCharacterMovement()->MaxWalkSpeed = DefaultCrouchSpeed;
	}
}

/// <summary>
/// The logic for being able to stop the croch when releasing strg/ctrl while crouching.
/// </summary>
void AProjectOvernightCharacter::StopCrouch()
{
	//Only works when not sprinting
	if (!bIsSprinting)
	{
		bIsCrouching = false;
		GetCharacterMovement()->MaxWalkSpeed = DefaultWalkSpeed;
	}
}

/// <summary>
/// Triggers when the pause button has been pressed
/// and will either pause or unpause the game.
/// </summary>
void AProjectOvernightCharacter::Pause()
{
	if (!bIsPaused)
	{
		PauseGame();
	}

	else if (bIsPaused)
	{
		UnpauseGame();
	}
}

/// <summary>
/// Will pause the game. Firstly close the phone if it's open currently.
/// Then create the pause menu if it doesn't exits and make it visible
/// and set the fitting input mode.
/// </summary>
void AProjectOvernightCharacter::PauseGame()
{
	if (bIsSprinting)
	{
		StopSprint();
	}

	if (CurrentPlayerState != EPlayerState::Gameplay && CurrentPlayerState != EPlayerState::Phone)
	{
		return;
	}

	CurrentPlayerState = EPlayerState::PauseMenu;

	//If phone is open right now, close it
	if (bIsOpen)
	{
		ClosePhone();
	}

	//Get the player controller
	PC = UGameplayStatics::GetPlayerController(this, ValueZero);
	if (!PC)
	{
		return;
	}

	//Show pause menu
	if (PauseMenuWidget)
	{
		PauseMenuWidget->SetVisibility(ESlateVisibility::Visible);

		//Cast to pause menu and activate the default widget, so it always opens with this widget
		if (UPauseMenuOvernight* PauseMenu = Cast<UPauseMenuOvernight>(PauseMenuWidget))
		{
			PauseMenu->ActivateDefaultWidget();
		}
		else
		{
			UE_LOG(LogTemp, Error, TEXT("%s"), PauseCastError);
			return;
		}
	}
	else
	{
		UE_LOG(LogTemp, Error, TEXT("%s"), PauseMenuWidgetError);
		return;
	}

	//Set the fitting input Mode
	FInputModeGameAndUI InputMode;
	if (PauseMenuWidget)
	{
		InputMode.SetWidgetToFocus(PauseMenuWidget->TakeWidget());
	}
	else
	{
		UE_LOG(LogTemp, Error, TEXT("%s"), PauseMenuWidgetError);
		return;
	}

	InputMode.SetLockMouseToViewportBehavior(EMouseLockMode::DoNotLock);
	InputMode.SetHideCursorDuringCapture(true);

	PC->SetInputMode(InputMode);
	PC->bShowMouseCursor = true;

	//Set game to paused
	UGameplayStatics::SetGamePaused(this, true);
	bIsPaused = true;
}

/// <summary>
/// Unpause the game when it is already paused.
/// </summary>
void AProjectOvernightCharacter::UnpauseGame()
{
	CurrentPlayerState = EPlayerState::Gameplay;

	//Get player controller
	PC = UGameplayStatics::GetPlayerController(this, ValueZero);
	if (!PC)
	{
		return;
	}

	//If phone is open right now, close it
	if (bIsOpen)
	{
		ClosePhone();
	}

	//Get the player pawn and make the phone animation stop, if the phone isn't still open
	PCPawn = PC->GetPawn();
	CharacterPawn = Cast<AProjectOvernightCharacter>(PCPawn);

	if (CharacterPawn && TakeOutPhoneMontage)
	{
		CharacterPawn->StopAnimMontage(TakeOutPhoneMontage);
	}

	//Safety check
	if (PauseMenuWidget)
	{
		//Hide Widget
		PauseMenuWidget->SetVisibility(ESlateVisibility::Hidden);
	}
	else
	{
		UE_LOG(LogTemp, Error, TEXT("%s"), PauseMenuWidgetError);
	}

	//Set input mode to game only
	FInputModeGameOnly InputMode;

	//Safety check
	if (PC)
	{
		PC->SetInputMode(InputMode);

		PC->bShowMouseCursor = false;
	}
	else
	{
		UE_LOG(LogTemp, Error, TEXT("%s"), PlayerControllerError);
	}

	//Unpause game
	UGameplayStatics::SetGamePaused(this, false);

	bIsPaused = false;
}

/// <summary>
/// Triggers when the phone button has been pressed
/// and will either open or close the phone.
/// </summary>
void AProjectOvernightCharacter::HandlePhone()
{
	if (!bIsOpen && !bIsPaused)
	{
		bAnimationStatusIsChanging = false;
		OpenPhone();
		bAnimationStatusIsChanging = true;
	}

	else if (bIsOpen)
	{
		bAnimationStatusIsChanging = false;
		ClosePhone();
		bAnimationStatusIsChanging = true;
	}
}

/// <summary>
/// The logic for when the phone should open.
/// Create the phone homes screen widget if doesn't exist already and add it
/// to viewport. Then make the widget visible, set the fitting input mode and
/// disable the character movement while phone is opened.
/// </summary>
void AProjectOvernightCharacter::OpenPhone()
{
	if (bIsSprinting)
	{
		StopSprint();
	}

	if (CurrentPlayerState != EPlayerState::Gameplay)
	{
		return;
	}

	CurrentPlayerState = EPlayerState::Phone;

	//Get the player controller
	PC = UGameplayStatics::GetPlayerController(this, ValueZero);
	if (!PC)
	{
		return;
	}

	//Create phone homescreen only once
	if (!PhoneHomeScreenWidget && PhoneHomeScreenWidgetClass)
	{
		PhoneHomeScreenWidget = CreateWidget<UUserWidget>(PC, PhoneHomeScreenWidgetClass);
		if (PhoneHomeScreenWidget)
		{
			PhoneHomeScreenWidget->AddToViewport();
		}
		else
		{
			UE_LOG(LogTemp, Error, TEXT("%s"), PhoneHomeScreenWidgetError);
			return;
		}
	}

	//Set phone homescreen visible
	if (PhoneHomeScreenWidget)
	{
		PhoneHomeScreenWidget->SetVisibility(ESlateVisibility::Visible);
	}
	else
	{
		UE_LOG(LogTemp, Error, TEXT("%s"), PhoneHomeScreenWidgetError);
		return;
	}

	//Set the input mode
	FInputModeGameAndUI InputMode;

	if (PhoneHomeScreenWidget)
	{
		InputMode.SetWidgetToFocus(PhoneHomeScreenWidget->TakeWidget());
	}

	InputMode.SetLockMouseToViewportBehavior(EMouseLockMode::DoNotLock);
	InputMode.SetHideCursorDuringCapture(true);

	PC->SetInputMode(InputMode);
	PC->bShowMouseCursor = true;

	//Disable movement
	Character = UGameplayStatics::GetPlayerCharacter(this, ValueZero);
	if (Character)
	{
		Character->GetCharacterMovement()->DisableMovement();
	}
	else
	{
		UE_LOG(LogTemp, Error, TEXT("%s"), CharacterError);
		return;
	}

	//The phone is open
	bIsOpen = true;

	//Get the player pawn and make the phone animation play, if the phone isn't already opened
	PCPawn = PC->GetPawn();
	CharacterPawn = Cast<AProjectOvernightCharacter>(PCPawn);
	if (CharacterPawn && TakeOutPhoneMontage && !bAnimationStatusIsChanging)
	{
		CharacterPawn->PlayAnimMontage(TakeOutPhoneMontage);
	}
}

/// <summary>
/// The logic for when the phone should close.
/// Hide all phone related widgets first, then make
/// the player able to walk again.
/// </summary>
void AProjectOvernightCharacter::ClosePhone()
{
	CurrentPlayerState = EPlayerState::Gameplay;

	//Get the player controller
	PC = UGameplayStatics::GetPlayerController(this, ValueZero);
	if (!PC)
	{
		UE_LOG(LogTemp, Error, TEXT("%s"), PlayerControllerError);
		return;
	}

	//Tell phone to hide itself completely
	if (PhoneControl)
	{
		PhoneControl->HideAllPhoneWidgets();
	}
	//Call the phone homescreen class to close all apps if needed
	else if (PhoneHomeScreenWidget)
	{
		PhoneControl = Cast<UPhoneHomeScreenOvernight>(PhoneHomeScreenWidget);
		if (PhoneControl)
		{
			PhoneControl->HideAllPhoneWidgets();
		}
		else
		{
			UE_LOG(LogTemp, Error, TEXT("%s"), PhoneHomeScreenCastError);
		}
	}

	//Input mode back to game
	FInputModeGameOnly InputMode;
	PC->SetInputMode(InputMode);
	PC->bShowMouseCursor = false;

	//Character can walk again after phone is closed
	Character = UGameplayStatics::GetPlayerCharacter(this, ValueZero);
	if (Character)
	{
		Character->GetCharacterMovement()->SetMovementMode(MOVE_Walking);
	}
	else
	{
		UE_LOG(LogTemp, Error, TEXT("%s"), CharacterError);
		return;
	}

	//The phone is closed now
	bIsOpen = false;

	//Get the player pawn and make the phone animation stop, if the phone isn't still open
	PCPawn = PC->GetPawn();
	CharacterPawn = Cast<AProjectOvernightCharacter>(PCPawn);

	if (CharacterPawn && TakeOutPhoneMontage && !bAnimationStatusIsChanging)
	{
		CharacterPawn->StopAnimMontage(TakeOutPhoneMontage);
	}
}


/// <summary>
/// To return to the home screen of the phone,
/// when the button is pressed, while the phone is open.
/// Phone will just be properly closed and opened again.
/// </summary>
void AProjectOvernightCharacter::InitiateHomeScreen()
{
	if (bIsOpen)
	{
		//Initialize phone openening sequence
		ClosePhone();
		OpenPhone();
	}
}

/// <summary>
/// This makes Vivian regain focus again, after she succeeded in the uber scene.
/// Firstly it activates the main camera again with a blend and then it enables
/// movement again.
/// </summary>
void AProjectOvernightCharacter::RegainFocus()
{
	CurrentPlayerState = EPlayerState::Gameplay;

	//Get the player controller
	PC = UGameplayStatics::GetPlayerController(this, ValueZero);
	if (PC)
	{
		//Switch back to main camera
		PC->SetViewTarget(this);
	}
	else
	{
		UE_LOG(LogTemp, Error, TEXT("%s"), PlayerControllerError);
		return;
	}

	if (PC)
	{
		//Start the fading effect
		PC->PlayerCameraManager->StartCameraFade(ValueOne, ValueZero, ValueTen, FLinearColor::Black, false, false);
	}
	else
	{
		UE_LOG(LogTemp, Error, TEXT("%s"), PlayerControllerError);
		return;
	}

	//Get the player character
	Character = UGameplayStatics::GetPlayerCharacter(this, ValueZero);
	if (Character)
	{
		//Enable movement again
		Character->GetCharacterMovement()->SetMovementMode(MOVE_Walking);
	}
	else
	{
		UE_LOG(LogTemp, Error, TEXT("%s"), CharacterError);
		return;
	}
}


// Team methods omitted from the portfolio.


/// <summary>
/// Will be called, once the player spawned, after a short break.
/// After the break the audio will start to
/// play and vivian will say her monolog.
/// </summary>
void AProjectOvernightCharacter::PlayMonolog()
{
	if (MonologSound)
	{
		UGameplayStatics::SpawnSound2D(this, MonologSound, ValueOne);
	}
	else
	{
		UE_LOG(LogTemp, Error, TEXT("%s"), MonologSoundError);
		return;
	}
}

// Team methods omitted from the portfolio.


/// <summary>
/// Return the current zone the player stands in,
/// to be able to display the correct zone in the map app.
/// </summary>
/// <returns>The current zone the player stands in</returns>
AZonesOvernight* AProjectOvernightCharacter::GetCurrentZone() const
{
	return CurrentZone;
}

/// <summary>
/// Set the current fitting zone of the player.
/// </summary>
/// <param name="NewZone">The new zone, the player stands in</param>
void AProjectOvernightCharacter::SetCurrentZone(AZonesOvernight* NewZone)
{
	CurrentZone = NewZone;
}
