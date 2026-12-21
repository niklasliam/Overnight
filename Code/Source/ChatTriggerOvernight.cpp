// Overnight | Niklas Mosbach | ChatTriggerOvernight.cpp
// Project revision 17f6467 | Source/ProjectOvernight/Private/ChatTriggerOvernight.cpp
// Git attributes this revision to niklasliam. Engine templates and team assets are separate.

﻿#include "ChatTriggerOvernight.h"
#include "Components/SphereComponent.h"
#include "DrawDebugHelpers.h"
#include "GameFramework/Character.h"
#include "GameFramework/PlayerController.h"

/// <summary>
/// Set the default values.
/// </summary>
AChatTriggerOvernight::AChatTriggerOvernight()
{
	//Create the sphere component as trigger zone
	ChatSphere = CreateDefaultSubobject<USphereComponent>(ChatZoneSphere);
	//The sphere will be the root component for the actor
	RootComponent = ChatSphere;

	//Safety check
	if (ChatSphere)
	{
	//Size of triggerzone
	ChatSphere->SetSphereRadius(DefaultSphereRadius);
	//The collision set up
	ChatSphere->SetCollisionObjectType(ECC_WorldDynamic);
	ChatSphere->SetCollisionEnabled(ECollisionEnabled::QueryOnly);
	//Ignore all collision components
	ChatSphere->SetCollisionResponseToAllChannels(ECR_Ignore);
	//Only react to pawns
	ChatSphere->SetCollisionResponseToChannel(ECC_Pawn, ECR_Overlap);

	//Bind the overlap event
	ChatSphere->OnComponentBeginOverlap.AddDynamic(this, &AChatTriggerOvernight::OnSphereBeginOverlap);
	}
	else
	{
		UE_LOG(LogTemp, Error, TEXT("%s"), ChatSphereError);
		return;
	}
}


void AChatTriggerOvernight::BeginPlay()
{
	Super::BeginPlay();

#if WITH_EDITOR
	//Safety check
	if (ChatSphere)
	{
		//Make the sphere visible for debugging
		DrawDebugSphere(GetWorld(), ChatSphere->GetComponentLocation(), ChatSphere->GetScaledSphereRadius(),
		SegmentValue, FColor::Red, true, LifeTimeValue, DepthPriorityValue, ThicknessValue);
	}
	else
	{
		UE_LOG(LogTemp, Error, TEXT("%s"), ChatSphereError);
		return;
	}
#endif
}

/// <summary>
/// Will be executed, as soon as the actor enters the hitbox of a zone.
/// This is responsible for assigning the correct chat to the fitting zone
/// and deactivating the last zone after the activation.
/// </summary>
/// <param name="OverlappedComponent">Trigger sphere</param>
/// <param name="OtherActor">Player</param>
/// <param name="OtherComp">Overlapping componnets of actor</param>
/// <param name="OtherBodyIndex">Intern index of overlapping body</param>
/// <param name="bFromSweep">True if overlapping was result of movement</param>
/// <param name="SweepResult">Additional overlapping data</param>
void AChatTriggerOvernight::OnSphereBeginOverlap(UPrimitiveComponent* OverlappedComponent, AActor* OtherActor,
	 UPrimitiveComponent* OtherComp, int32 OtherBodyIndex, bool bFromSweep,const FHitResult& SweepResult)
{
	if (!OtherActor)
	{
		return;
	}

	//Check for character
	ACharacter* Character = Cast<ACharacter>(OtherActor);
	if (!Character)
	{
		return;
	}

	//Only continue for player
	if (!Character->IsPlayerControlled())
	{
		return;
	}

	//Depending on the zone tag, display the fitting chat
	if (ActorHasTag(FirstChatName))
	{
		ChatIndex = ValueZero;
	}
	else if (ActorHasTag(SecondChatName))
	{
		ChatIndex = ValueOne;
	}
	else if (ActorHasTag(ThirdChatName))
	{
		ChatIndex = ValueTwo;
	}
	else if (ActorHasTag(FourthChatName))
	{
		ChatIndex = ValueThree;
	}

	//Safety check
	if (ChatSphere)
	{
	//Deactivate Zones, so they can't be triggered multiple times
	ChatSphere->SetCollisionEnabled(ECollisionEnabled::NoCollision);
	SetActorHiddenInGame(true);
	}
	else
	{
		UE_LOG(LogTemp, Error, TEXT("%s"), ChatSphereError);
		return;
	}
}

/// <summary>
/// Will return the the accurate chat index.
/// </summary>
/// <returns>Chat index</returns>
int32 AChatTriggerOvernight::GetChatIndex() const
{
	return ChatIndex;
}
