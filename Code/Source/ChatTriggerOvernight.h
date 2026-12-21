// Overnight | Niklas Mosbach | ChatTriggerOvernight.h
// Project revision 17f6467 | Source/ProjectOvernight/Private/ChatTriggerOvernight.h
// Git attributes this revision to niklasliam. Engine templates and team assets are separate.

/*****************************************************************************
* Project: Overnight
* File   : ChatTriggerOvernight.h
* Author : Niklas Mosbach
*
* Description:
* This header is responsible for the trigger actor for the chat app. It will
* detect the entry of the player character, manage the specific chat index and
* will deactivate right after.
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
#include <string>
#include "Engine/EngineTypes.h"
#include "ChatTriggerOvernight.generated.h"

class USphereComponent;
UCLASS()
class AChatTriggerOvernight : public AActor
{
	GENERATED_BODY()

public:

	AChatTriggerOvernight();
	int32 GetChatIndex() const;

protected:

	/// <summary>
	/// The Chat sphere will manage it's own chat message per each sphere.
	/// </summary>
	UPROPERTY(VisibleAnywhere, Category = "Zone")
	USphereComponent* ChatSphere = nullptr;

	/// <summary>
	/// Each chat has it's own spot in the index list.
	/// </summary>
	UPROPERTY(VisibleAnywhere, BlueprintReadOnly, Category = "Index")
	int32 ChatIndex = 0;

	/// <summary>
	/// The radius value for the sphere.
	/// </summary>
	const float DefaultSphereRadius = 50.0f;
	/// <summary>
	/// For the value 0.
	/// </summary>
	const int32 ValueZero = 0;
	/// <summary>
	/// For the value 1.
	/// </summary>
	const int32 ValueOne = 1;
	/// <summary>
	/// For the value 2.
	/// </summary>
	const int32 ValueTwo = 2;
	/// <summary>
	/// For the value 3.
	/// </summary>
	const int32 ValueThree = 3;
	/// <summary>
	/// The segment value for the sphere.
	/// </summary>
	const int32 SegmentValue = 12;
	/// <summary>
	/// The lifetime value for the sphere.
	/// </summary>
	const float LifeTimeValue = -1.0f;
	/// <summary>
	/// The depth priority value for the sphere.
	/// </summary>
	const int32 DepthPriorityValue = 0;
	/// <summary>
	/// The thickness value for the sphere.
	/// </summary>
	const float ThicknessValue = 2.0f;

	/// <summary>
	/// Constants for literals:
	/// </summary>
	const FName FirstChatName = "Chat1";
	const FName SecondChatName = "Chat2";
	const FName ThirdChatName = "Chat3";
	const FName FourthChatName = "Chat4";
	inline static const TCHAR* ChatZoneSphere = TEXT("ChatZoneSphere");
	inline static const TCHAR* ChatSphereError = TEXT("Chat sphere couldn't be found");

	UFUNCTION()
	void OnSphereBeginOverlap(UPrimitiveComponent* OverlappedComponent, AActor* OtherActor,
	UPrimitiveComponent* OtherComp, int32 OtherBodyIndex, bool bFromSweep, const FHitResult& SweepResult);

	virtual void BeginPlay() override;
};
