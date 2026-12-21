// Overnight | Niklas Mosbach | ZonesOvernight.cpp
// Project revision 17f6467 | Source/ProjectOvernight/Private/ZonesOvernight.cpp
// Git attributes this revision to niklasliam. Engine templates and team assets are separate.

﻿#include "ZonesOvernight.h"
#include "Components/BoxComponent.h"
#include "DrawDebugHelpers.h"
#include "Kismet/GameplayStatics.h"
#include "GameFramework/Character.h"
#include "GameFramework/PlayerController.h"
#include "ProjectOvernight/ProjectOvernightCharacter.h"

/// <summary>
/// Set the default values.
/// </summary>
AZonesOvernight::AZonesOvernight()
{
	//Create the box component as trigger zone
	ZoneBox = CreateDefaultSubobject<UBoxComponent>(Box);

	//The sphere will be the root component for the actor
	RootComponent = ZoneBox;

	//Security check
	if (ZoneBox)
	{
	//Size of trigger zone
	ZoneBox->SetBoxExtent(FVector(500.f, 500.f, 200.f));
	//The collision set up
	ZoneBox->SetCollisionObjectType(ECC_WorldDynamic);
	ZoneBox->SetCollisionEnabled(ECollisionEnabled::QueryOnly);
	//Ignore all collision components
	ZoneBox->SetCollisionResponseToAllChannels(ECR_Ignore);
	//Only react to pawns
	ZoneBox->SetCollisionResponseToChannel(ECC_Pawn, ECR_Overlap);

	//Bind the begin and end overlap events
	ZoneBox->OnComponentBeginOverlap.AddDynamic(this, &AZonesOvernight::OnBoxBeginOverlap);
	ZoneBox->OnComponentEndOverlap.AddDynamic(this, &AZonesOvernight::OnBoxEndOverlap);
	}
	else
	{
		UE_LOG(LogTemp, Error, TEXT("%s"), ZoneBoxError);
	}
}

/// <summary>
/// When entering the zone, the map app will display the fitting map,
/// throuh an invisible sphere, that has the information for wich zone it belongs to.
/// </summary>
/// <param name="OverlappedComponent">Trigger box</param>
/// <param name="OtherActor">Player</param>
/// <param name="OtherComp">Overlapping componnets of actor</param>
/// <param name="OtherBodyIndex">Intern index of overlapping body</param>
/// <param name="bFromSweep">True if overlapping was result of movement</param>
/// <param name="SweepResult">Additional overlapping data</param>
void AZonesOvernight::OnBoxBeginOverlap(UPrimitiveComponent* OverlappedComponent, AActor* OtherActor,
	UPrimitiveComponent* OtherComp, int32 OtherBodyIndex, bool bFromSweep, const FHitResult& SweepResult)
{
	if (!OtherActor)
	{
		return;
	}

	//Check for character
	Character = Cast<AProjectOvernightCharacter>(OtherActor);
	if (!Character)
	{
		return;
	}

	//Only continue for player
	if (!Character->IsPlayerControlled())
	{
		return;
	}

	//Set this zone as current active zone
	Character->SetCurrentZone(this);

	//Set up for the fitting maps for zones
	if (ActorHasTag(FirstZone))
	{
		ZoneType = E_ZONE::ZO_ONE;
	}
	else if (ActorHasTag(SecondZone))
	{
		ZoneType = E_ZONE::ZO_TWO;
	}
	else if (ActorHasTag(ThirdZone))
	{
		ZoneType = E_ZONE::ZO_THREE;
	}
	else if (ActorHasTag(FourthZone))
	{
		ZoneType = E_ZONE::ZO_FOUR;
	}
	else
	{
		ZoneType = E_ZONE::ZO_DEFAULT;
	}
}

/// <summary>
/// When leaving the Zone, the map app will display the default map, wich shows no connection.
/// </summary>
/// <param name="OverlappedComponent">Trigger box</param>
/// <param name="OtherActor">Player</param>
/// <param name="OtherComp">Overlapping componnets of actor</param>
/// <param name="OtherBodyIndex">Intern index of overlapping body</param>
void AZonesOvernight::OnBoxEndOverlap(UPrimitiveComponent* OverlappedComponent, AActor* OtherActor,
	UPrimitiveComponent* OtherComp, int32 OtherBodyIndex)
{
	if (!OtherActor)
	{
		return;
	}

	//Cast the character
	Character = Cast<AProjectOvernightCharacter>(OtherActor);
	if (!Character)
	{
		return;
	}

	//Check if it is player controlled
	if (!Character->IsPlayerControlled())
	{
		return;
	}

	//Only reset when zone was active
	if (Character->GetCurrentZone() == this)
	{
		Character->SetCurrentZone(nullptr);
	}
}

void AZonesOvernight::BeginPlay()
{
    Super::BeginPlay();

#if WITH_EDITOR
	//Draw box visible
	if (ZoneBox)
	{
		DrawDebugBox(GetWorld(), ZoneBox->GetComponentLocation(), ZoneBox->GetScaledBoxExtent(), FColor::Red, true, LifeTimeValue, DepthPriorityValue, ThicknessValue);
	}
	else
	{
		UE_LOG(LogTemp, Error, TEXT("%s"), ZoneBoxError);
	}
#endif
}
