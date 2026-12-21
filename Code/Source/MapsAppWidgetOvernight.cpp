// Overnight | Niklas Mosbach | MapsAppWidgetOvernight.cpp
// Project revision 17f6467 | Source/ProjectOvernight/Private/MapsAppWidgetOvernight.cpp
// Git attributes this revision to niklasliam. Engine templates and team assets are separate.

#include "MapsAppWidgetOvernight.h"
#include "ZonesOvernight.h"
#include "Kismet/GameplayStatics.h"
#include "Components/Button.h"
#include "Components/WidgetSwitcher.h"
#include "ProjectOvernight/ProjectOvernightCharacter.h"

void UMapsAppWidgetOvernight::NativeConstruct()
{
	Super::NativeConstruct();

    //Safety check
    if (FirstBackButton)
    {
        //Bind the button
        FirstBackButton->OnClicked.AddDynamic(this, &UMapsAppWidgetOvernight::OnFirstBackButtonClicked);
    }
    else
    {
        UE_LOG(LogTemp, Error, TEXT("%s"), FirstBackError);
        return;
    }

    //Safety check
    if (SecondBackButton)
    {
        //Bind the button
        SecondBackButton->OnClicked.AddDynamic(this, &UMapsAppWidgetOvernight::OnSecondBackButtonClicked);
    }
    else
    {
        UE_LOG(LogTemp, Error, TEXT("%s"), SecondBackError);
        return;
    }

    //Safety check
    if (ThirdBackButton)
    {
        //Bind the button
        ThirdBackButton->OnClicked.AddDynamic(this, &UMapsAppWidgetOvernight::OnThirdBackButtonClicked);
    }
    else
    {
        UE_LOG(LogTemp, Error, TEXT("%s"), ThirdBackError);
        return;
    }

    //Safety check
    if (FourthBackButton)
    {
        //Bind the button
        FourthBackButton->OnClicked.AddDynamic(this, &UMapsAppWidgetOvernight::OnFourthBackButtonClicked);
    }
    else
    {
        UE_LOG(LogTemp, Error, TEXT("%s"), FourthBackError);
        return;
    }

    //Safety check
    if (MainBackButton)
    {
        //Bind the button
        MainBackButton->OnClicked.AddDynamic(this, &UMapsAppWidgetOvernight::OnMainBackButtonClicked);
    }
    else
    {
        UE_LOG(LogTemp, Error, TEXT("%s"), MainBackError);
        return;
    }
}

/// <summary>
/// Will initiate the return to the phone home screen, by using
/// the according function of the character controller.
/// </summary>
void UMapsAppWidgetOvernight::InitiateBack()
{
    //Get the player controller
    PC = UGameplayStatics::GetPlayerController(this, ValueZero);
    if (!PC)
    {
        return;
    }

    //Cast the pawn to the class
    PlayerCharacter = Cast<AProjectOvernightCharacter>(PC->GetPawn());

    //Safety check
    if (PlayerCharacter)
    {
        //Call the function of the character controller
        PlayerCharacter->InitiateHomeScreen();
    }
    else
    {
        UE_LOG(LogTemp, Error, TEXT("%s"), PlayerCastError);
        return;
    }
}

/// <summary>
/// Return to the phone home screen.
/// </summary>
void UMapsAppWidgetOvernight::OnFirstBackButtonClicked()
{
    InitiateBack();
}

/// <summary>
/// Return to the phone home screen.
/// </summary>
void UMapsAppWidgetOvernight::OnSecondBackButtonClicked()
{
    InitiateBack();
}

/// <summary>
/// Return to the phone home screen.
/// </summary>
void UMapsAppWidgetOvernight::OnThirdBackButtonClicked()
{
    InitiateBack();
}

/// <summary>
/// Return to the phone home screen.
/// </summary>
void UMapsAppWidgetOvernight::OnFourthBackButtonClicked()
{
    InitiateBack();
}

/// <summary>
/// Return to the phone home screen.
/// </summary>
void UMapsAppWidgetOvernight::OnMainBackButtonClicked()
{
    InitiateBack();
}

/// <summary>
/// This will be called when the player opens the map app.
/// Every zone has its own map and there also is a deafault map.
/// </summary>
void UMapsAppWidgetOvernight::OpenMapApp()
{
    //Safety check
    if (!WidgetSwitcher_MapSwitcher)
    {
        return;
    }

    //Get the player controller
    PC = UGameplayStatics::GetPlayerController(this, ValueZero);
    if (!PC)
    {
        return;
    }

    //Cast the pawn to class
    PlayerCharacter = Cast<AProjectOvernightCharacter>(PC->GetPawn());

    //Safety check
    if (!PlayerCharacter)
    {
        //If no zone could be found display the default no connection widget
        WidgetSwitcher_MapSwitcher->SetActiveWidgetIndex(ValueFour);
        return;
    }

    //Get the current zone of the player
    AZonesOvernight* Zone = PlayerCharacter->GetCurrentZone();

    //Safety check
    if (!Zone)
    {
        //If no zone could be found display the default no connection widget
        WidgetSwitcher_MapSwitcher->SetActiveWidgetIndex(ValueFour);
        return;
    }

    //Switch case to display the correct widget for the active zone
    switch (Zone->ZoneType)
    {
    case E_ZONE::ZO_ONE: WidgetSwitcher_MapSwitcher->SetActiveWidgetIndex(ValueZero); break;
    case E_ZONE::ZO_TWO: WidgetSwitcher_MapSwitcher->SetActiveWidgetIndex(ValueOne); break;
    case E_ZONE::ZO_THREE: WidgetSwitcher_MapSwitcher->SetActiveWidgetIndex(ValueTwo); break;
    case E_ZONE::ZO_FOUR: WidgetSwitcher_MapSwitcher->SetActiveWidgetIndex(ValueThree); break;
    case E_ZONE::ZO_DEFAULT: WidgetSwitcher_MapSwitcher->SetActiveWidgetIndex(ValueFour); break;
    default:
        WidgetSwitcher_MapSwitcher->SetActiveWidgetIndex(ValueFour);
        break;
    }
}
