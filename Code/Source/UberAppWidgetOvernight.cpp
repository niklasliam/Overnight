// Overnight | Niklas Mosbach | UberAppWidgetOvernight.cpp
// Project revision 17f6467 | Source/ProjectOvernight/Private/UberAppWidgetOvernight.cpp
// Git attributes this revision to niklasliam. Engine templates and team assets are separate.

#include "UberAppWidgetOvernight.h"
#include "Components/UniformGridPanel.h"
#include "Components/WidgetSwitcher.h"
#include "Components/Button.h"
#include "ProjectOvernight/ProjectOvernightCharacter.h"
#include "GameInstanceOvernight.h"
#include "ProjectOvernight/ProjectOvernightGameMode.h"
#include "AISpawn.h"
#include "Kismet/KismetSystemLibrary.h"
#include "Kismet/GameplayStatics.h"

void UUberAppWidgetOvernight::NativeConstruct()
{
	Super::NativeConstruct();

	//Safety check
	if (WidgetSwitcherMainSwitcher)
	{
		//Always start with default screen
		WidgetSwitcherMainSwitcher->SetActiveWidgetIndex(ValueZero);
	}
	else
	{
		UE_LOG(LogTemp, Error, TEXT("%s"), WidgetMainSwitcherError);
	}

	//Safety check
	if (CallUberButton)
	{
		//Bind the button
		CallUberButton->OnClicked.AddDynamic(this, &UUberAppWidgetOvernight::OnCallUberButtonClicked);
	}
	else
	{
		UE_LOG(LogTemp, Error, TEXT("%s"), UberButtonError);
	}

	//Safety check
	if (UberBackButton)
	{
		//Bind the button
		UberBackButton->OnClicked.AddDynamic(this, &UUberAppWidgetOvernight::OnUberBackButtonClicked);
	}
	else
	{
		UE_LOG(LogTemp, Error, TEXT("%s"), UberBackButtonError);
	}

	//Safety check
	if (SecondUberBackButton)
	{
		//Bind the button
		SecondUberBackButton->OnClicked.AddDynamic(this, &UUberAppWidgetOvernight::OnUberBackButtonClicked);
	}
	else
	{
		UE_LOG(LogTemp, Error, TEXT("%s"), UberBackButtonError);
	}

	//Safety check
	if (NoConnectionBackButton)
	{
		//Bind button
		NoConnectionBackButton->OnClicked.AddDynamic(this, &UUberAppWidgetOvernight::OnNoConnectionBackButtonClicked);
	}
	else
	{
		UE_LOG(LogTemp, Error, TEXT("%s"), NoConnectionBackButtonError);
	}
}

/// <summary>
/// When the call uber button is pressed for the first time it will work.
/// After that it will never work again.
/// </summary>
void UUberAppWidgetOvernight::OnCallUberButtonClicked()
{
	//Show when pressed for the first time
	if (!bUberWasCalled)
	{
		bUberWasCalled = true;
		InitiateUber();
	}

	//Show when pressed any time after the first use
	else
	{
		ShowNoConnection();
	}
}

/// <summary>
/// Allows the player to return to the phone home screen,
/// by using the according function of the character controller.
/// </summary>
void UUberAppWidgetOvernight::OnUberBackButtonClicked()
{
	//Get player controller
	PC = UGameplayStatics::GetPlayerController(this, ValueZero);
	if (!PC)
	{
		return;
	}

	//Cast the player caharcter to the class
	Character = Cast<AProjectOvernightCharacter>(PC->GetPawn());

	if (!Character)
	{
		UE_LOG(LogTemp, Error, TEXT("%s"), PlayerCharacterCastError);
		return;
	}

	//The function of the character controller
	Character->InitiateHomeScreen();
}

/// <summary>
/// To return to default uber widget.
/// </summary>
void UUberAppWidgetOvernight::OnNoConnectionBackButtonClicked()
{
	InitiateBack();
}

/// <summary>
/// The logic for return to default uber widget.
/// </summary>
void UUberAppWidgetOvernight::InitiateBack()
{
	//Safety check
	if (WidgetSwitcherMainSwitcher)
	{
		//Always start with default screen
		WidgetSwitcherMainSwitcher->SetActiveWidgetIndex(ValueZero);
	}
	else
	{
		UE_LOG(LogTemp, Error, TEXT("%s"), WidgetMainSwitcherError);
		return;
	}
}

/// <summary>
/// When calling the uber for the first time show the widget.
/// After that, deny any input to prevent errors, then initialize
/// the fading.
/// </summary>
void UUberAppWidgetOvernight::InitiateUber()
{
	//Safety check
	if (WidgetSwitcherMainSwitcher)
	{
		WidgetSwitcherMainSwitcher->SetActiveWidgetIndex(ValueTwo);
	}
	else
	{
		UE_LOG(LogTemp, Error, TEXT("%s"), WidgetMainSwitcherError);
		return;
	}

	//Get the player controller
	PC = UGameplayStatics::GetPlayerController(this, ValueZero);

	//Disable input
	if (PC)
	{
		PC->SetInputMode(FInputModeUIOnly());
		PC->bShowMouseCursor = false;
		PC->DisableInput(PC);
	}
	else
	{
		UE_LOG(LogTemp, Error, TEXT("%s"), PlayerControllerError);
		return;
	}

	//Set game mode to dialog, to stop the stalker from hunting vivian
	auto BaseGameMode = UGameplayStatics::GetGameMode(this);
	auto OvernightGameMode = Cast<AProjectOvernightGameMode>(BaseGameMode);
	if (OvernightGameMode)
	{
		OvernightGameMode->OnDialogueStartedDelegate.Broadcast();
	}

	//Start the fading process
	if (GetWorld())
	{
		GetWorld()->GetTimerManager().SetTimer(UberFadeTimerHandle,
		this, &UUberAppWidgetOvernight::StartFading, FloatValueOne, false);
	}
}

/// <summary>
/// When calling the uber for any time after the first time, show this.
/// </summary>
void UUberAppWidgetOvernight::ShowNoConnection()
{
	//Safety check
	if (WidgetSwitcherMainSwitcher)
	{
		WidgetSwitcherMainSwitcher->SetActiveWidgetIndex(ValueOne);
	}
	else
	{
		UE_LOG(LogTemp, Error, TEXT("%s"), WidgetMainSwitcherError);
		return;
	}
}

/// <summary>
/// Start a fade, wich will initialize the following teleport.
/// </summary>
void UUberAppWidgetOvernight::StartFading()
{
	//Get the player character
	PC = UGameplayStatics::GetPlayerController(this, ValueZero);

	if (PC)
	{
		//Start the fade
		PC->PlayerCameraManager->StartCameraFade(FloatValueZero, FloatValueOne,
		FloatValueFour, FLinearColor::Black, false, true);
	}
	else
	{
		UE_LOG(LogTemp, Error, TEXT("%s"), PlayerControllerError);
		return;
	}

	//Initialize the teleport
	GetWorld()->GetTimerManager().SetTimer(TeleportTimerHandle,
	this, &UUberAppWidgetOvernight::StartTeleport, FloatValueFour, false);
}

/// <summary>
/// Initialize the teleport and deactivate the input
/// to block any incoming input, to prevent errors.
/// </summary>
void UUberAppWidgetOvernight::StartTeleport()
{
	PC = UGameplayStatics::GetPlayerController(this, ValueZero);
	Character = Cast<AProjectOvernightCharacter>(PC->GetPawn());

	//Safety check
	if (Character)
	{
		//Close the phone by istelf
		Character->HandlePhone();
	}
	else
	{
		UE_LOG(LogTemp, Error, TEXT("%s"), CharacterError);
		return;
	}

	//Safety check
	if (PC)
	{
		//Block any kind of input
		PC->SetInputMode(FInputModeUIOnly());
		PC->bShowMouseCursor = false;
		PC->DisableInput(PC);
	}
	else
	{
		UE_LOG(LogTemp, Error, TEXT("%s"), PlayerControllerError);
		return;
	}

	//Set a new target position and rotation
	FVector NewLocation(LocationXValue, LocationYValue, LocationZValue);
	FRotator NewRotation(FloatValueZero, RotationYValue, FloatValueZero);

	//Safety check
	if (Character)
	{
		//Teleport the player to the new location
		Character->SetActorLocationAndRotation(NewLocation, NewRotation);
	}
	else
	{
		UE_LOG(LogTemp, Error, TEXT("%s"), CharacterError);
		return;
	}

	//Cast to the Spawn AI, to also spawn the killer with vivian together
	AAISpawn* SpawnKiller = Cast<AAISpawn>(UGameplayStatics::GetActorOfClass(GetWorld(), AAISpawn::StaticClass()));

	if (SpawnKiller)
	{
		SpawnKiller->SpawnAI();
	}
	else
	{
		UE_LOG(LogTemp, Error, TEXT("%s"), SpawnAICastError);
		return;
	}

	//Initiates uber sequence logic
	if (auto* GameInstance = Cast<UGameInstanceOvernight>(GetGameInstance()))
	{
		GameInstance->OnUberCalledDelegate.Broadcast();
	}
	else
	{
		UE_LOG(LogTemp, Error, TEXT("%s"), GameInstanceCastError);
		return;
	}
}
