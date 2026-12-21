// Overnight | Niklas Mosbach | UberAppTriggerOvernight.cpp
// Earlier version 785cdc5 | Source/ProjectOvernight/Private/UberAppTriggerOvernight.cpp
// Git attributes this revision to niklasliam. Engine templates and team assets are separate.

// Fill out your copyright notice in the Description page of Project Settings.


//#include "UberAppTriggerOvernight.h"
//#include "Blueprint/UserWidget.h"
//#include "Components/SphereComponent.h"
//#include "DrawDebugHelpers.h"
//#include "Kismet/GameplayStatics.h"
//#include "UberAppWidgetOvernight.h"
//
//// Sets default values
//AUberAppTriggerOvernight::AUberAppTriggerOvernight()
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
//		ZoneSphere->OnComponentBeginOverlap.AddDynamic(this, &AUberAppTriggerOvernight::OnSphereBeginOverlap);
//		ZoneSphere->OnComponentEndOverlap.AddDynamic(this, &AUberAppTriggerOvernight::OnSphereEndOverlap);
//	}
//}
//
//// Called when the game starts or when spawned
//void AUberAppTriggerOvernight::BeginPlay()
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
///// <summary>
///// When entering the zone, the map app will display the second map.
///// </summary>
///// <param name="OverlappedComponent">Trigger sphere</param>
///// <param name="OtherActor">Player</param>
///// <param name="OtherComp">Overlapping componnets of actor</param>
///// <param name="OtherBodyIndex">Intern index of overlapping body</param>
///// <param name="bFromSweep">True if overlapping was result of movement</param>
///// <param name="SweepResult">Additional overlapping data</param>
//void AUberAppTriggerOvernight::OnSphereBeginOverlap(UPrimitiveComponent* OverlappedComponent, AActor* OtherActor, UPrimitiveComponent* OtherComp, int32 OtherBodyIndex, bool bFromSweep, const FHitResult& SweepResult)
//{
//	//Will only work with the actor of the player character that owns the player tag
//	if (!OtherActor || !OtherActor->ActorHasTag("Player")) return;
//
//	if (UberWidget)
//	{
//		UberWidget->bIsInRange = true;
//		UE_LOG(LogTemp, Warning, TEXT("Trigger: Widget gefunden, bIsInRange gesetzt!"));
//	}
//
//	UE_LOG(LogTemp, Warning, TEXT("Uber gefunden!"));
//}
//
///// <summary>
///// When leaving the Zone, the map app will display the first map again.
///// </summary>
///// <param name="OverlappedComponent">Trigger sphere</param>
///// <param name="OtherActor">Player</param>
///// <param name="OtherComp">Overlapping componnets of actor</param>
///// <param name="OtherBodyIndex">Intern index of overlapping body</param>
//void AUberAppTriggerOvernight::OnSphereEndOverlap(UPrimitiveComponent* OverlappedComponent, AActor* OtherActor, UPrimitiveComponent* OtherComp, int32 OtherBodyIndex)
//{
//	//Will only work with the actor of the player character that owns the player tag
//	if (!OtherActor || !OtherActor->ActorHasTag("Player")) return;
//
//
//	if (UberWidget)
//	{
//		UberWidget->bIsInRange = false;
//	}
//}
