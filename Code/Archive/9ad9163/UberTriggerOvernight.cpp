// Overnight | Niklas Mosbach | UberTriggerOvernight.cpp
// Earlier version 9ad9163 | Source/ProjectOvernight/Private/UberTriggerOvernight.cpp
// Git attributes this revision to niklasliam. Engine templates and team assets are separate.

// Fill out your copyright notice in the Description page of Project Settings.


//#include "UberTriggerOvernight.h"
//#include "Components/SphereComponent.h"
//#include "DrawDebugHelpers.h"
//#include "Kismet/GameplayStatics.h"
//
//// Sets default values
//AUberTriggerOvernight::AUberTriggerOvernight()
//{
// 	// Set this actor to call Tick() every frame.  You can turn this off to improve performance if you don't need it.
//	PrimaryActorTick.bCanEverTick = true;
//
//	//Create the sphere component as trigger zone
//	ZoneSphere = CreateDefaultSubobject<USphereComponent>(TEXT("ZoneSphere"));
//	//The sphere will be the root component for the actor
//	RootComponent = ZoneSphere;
//
//	//Security check
//	if (ZoneSphere)
//	{
//		//Size of trigger zone
//		ZoneSphere->SetSphereRadius(250.f);
//		//The collision set up
//		ZoneSphere->SetCollisionObjectType(ECC_WorldDynamic);
//		ZoneSphere->SetCollisionEnabled(ECollisionEnabled::QueryOnly);
//		//Ignore all collision components
//		ZoneSphere->SetCollisionResponseToAllChannels(ECR_Ignore);
//		//Only react to pawns
//		ZoneSphere->SetCollisionResponseToChannel(ECC_Pawn, ECR_Overlap);
//
//		//Bind the begin and end overlap events
//		ZoneSphere->OnComponentBeginOverlap.AddDynamic(this, &AUberTriggerOvernight::OnSphereBeginOverlap);
//		ZoneSphere->OnComponentEndOverlap.AddDynamic(this, &AUberTriggerOvernight::OnSphereEndOverlap);
//	}
//}
//
//// Called when the game starts or when spawned
//void AUberTriggerOvernight::BeginPlay()
//{
//	Super::BeginPlay();
//
//#if WITH_EDITOR
//	//Draw spehere visible
//	if (ZoneSphere)
//	{
//		DrawDebugSphere(GetWorld(), ZoneSphere->GetComponentLocation(), ZoneSphere->GetScaledSphereRadius(), 12, FColor::Red, true, -1.f, 0, 2.f);
//	}
//#endif
//}
//
