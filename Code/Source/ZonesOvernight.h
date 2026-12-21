// Overnight | Niklas Mosbach | ZonesOvernight.h
// Project revision 17f6467 | Source/ProjectOvernight/Private/ZonesOvernight.h
// Git attributes this revision to niklasliam. Engine templates and team assets are separate.

/*****************************************************************************
* Project: Overnight
* File   : ZonesOvernight.h
* Author : Niklas Mosbach
*
* Description:
* This header manages the invisible trigger zone, that is responsible for telling
* the map app wich zone/map should be displayed, when opened, by getting the
* current player zone location from the AProjectOvernightCharacter. Every zone
* has it's own map that will be displayed, if no zone could be reached,
* default no connection image will be displayed.
*
* These coded instructions, statements, and computer programs contain
* proprietary information of the author and are protected by Federal
* copyright law. They may not be disclosed to third parties or copied
* or duplicated in any form, in whole or in part, without the prior
* written consent of the author.
******************************************************************************/

#pragma once

#include "CoreMinimal.h"
#include "GameFramework/Actor.h"
#include "Components/PrimitiveComponent.h"
#include "Engine/EngineTypes.h"
#include "ZonesOvernight.generated.h"

class UBoxComponent;
class AProjectOvernightCharacter;

	UENUM(BlueprintType)
	enum class E_ZONE : uint8
	{
		ZO_ONE      UMETA(DisplayName = "Zone 1"),
		ZO_TWO      UMETA(DisplayName = "Zone 2"),
		ZO_THREE      UMETA(DisplayName = "Zone 3"),
		ZO_FOUR      UMETA(DisplayName = "Zone 4"),
		ZO_DEFAULT    UMETA(DisplayName = "Default")
	};

UCLASS()

class AZonesOvernight : public AActor
{
	GENERATED_BODY()

public:

	AZonesOvernight();

	/// <summary>
	/// The enum of the map zones, that manages wich case for map display is asked for.
	/// </summary>
	UPROPERTY(VisibleAnywhere, BlueprintReadOnly, Category = "Zone")
	E_ZONE ZoneType = E_ZONE::ZO_DEFAULT;

protected:

	/// <summary>
	/// The map zone will manage it's own chat message per each zone.
	/// </summary>
	UPROPERTY(VisibleAnywhere, Category = "Zone")
	UBoxComponent* ZoneBox = nullptr;

	/// <summary>
	/// The character of the game.
	/// </summary>
	AProjectOvernightCharacter* Character = nullptr;

	/// <summary>
	/// The value for the radius of the box.
	/// </summary>
	const float DefaultBoxRadius = 250.0f;
	/// <summary>
	/// The segment value of the zone.
	/// </summary>
	const int32 SegmentValue = 12;
	/// <summary>
	/// The lifetime value of the box.
	/// </summary>
	const float LifeTimeValue = -1.0f;
	/// <summary>
	/// The depth priority value of the box.
	/// </summary>
	const int32 DepthPriorityValue = 0;
	/// <summary>
	/// The thickness value of the box.
	/// </summary>
	const float ThicknessValue = 2.0f;

	/// <summary>
	/// Constants for literals:
	/// </summary>
	const FName FirstZone = "Zone1";
	const FName SecondZone = "Zone2";
	const FName ThirdZone = "Zone3";
	const FName FourthZone = "Zone4";
	inline static const TCHAR* Box = TEXT("ZoneBox");
	inline static const TCHAR* ZoneBoxError = TEXT("Zone box couldn't be found");


	UFUNCTION()
	void OnBoxBeginOverlap(UPrimitiveComponent* OverlappedComponent, AActor* OtherActor,
	UPrimitiveComponent* OtherComp, int32 OtherBodyIndex, bool bFromSweep, const FHitResult& SweepResult);

	UFUNCTION()
	void OnBoxEndOverlap(UPrimitiveComponent* OverlappedComponent, AActor* OtherActor,
	UPrimitiveComponent* OtherComp, int32 OtherBodyIndex);

	virtual void BeginPlay() override;
};
