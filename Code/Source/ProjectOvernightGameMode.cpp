// Overnight | Niklas Mosbach | ProjectOvernightGameMode.cpp
// Project revision 17f6467 | Source/ProjectOvernight/ProjectOvernightGameMode.cpp
// Git attributes this revision to niklasliam. Engine templates and team assets are separate.

// Copyright Epic Games, Inc. All Rights Reserved.

#include "ProjectOvernightGameMode.h"
#include "ProjectOvernightCharacter.h"
#include "UObject/ConstructorHelpers.h"

AProjectOvernightGameMode::AProjectOvernightGameMode()
{
	// set default pawn class to our Blueprinted character
	static ConstructorHelpers::FClassFinder<APawn> PlayerPawnBPClass(TEXT("/Game/ThirdPerson/Blueprints/BP_ThirdPersonCharacter"));
	if (PlayerPawnBPClass.Class != NULL)
	{
		DefaultPawnClass = PlayerPawnBPClass.Class;
	}
}
