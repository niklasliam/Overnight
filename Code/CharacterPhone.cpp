// Excerpt from ProjectOvernightCharacter.cpp, lines 556-728.
// Phone controls by Niklas Mosbach, with additional checks by BigMoneyMichael.
// Requires the original Unreal project and its Blueprint assets.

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
