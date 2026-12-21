// Overnight | Niklas Mosbach | UberAppTriggerOvernight.h
// Earlier version 785cdc5 | Source/ProjectOvernight/Private/UberAppTriggerOvernight.h
// Git attributes this revision to niklasliam. Engine templates and team assets are separate.

// Fill out your copyright notice in the Description page of Project Settings.

//#pragma once
//
//#include "CoreMinimal.h"
//#include "GameFramework/Actor.h"
//#include "Components/PrimitiveComponent.h"
//#include "Engine/EngineTypes.h"
//#include "UberAppTriggerOvernight.generated.h"
//
//class USphereComponent;
//class UUberAppWidgetOvernight;
//UCLASS()
//class AUberAppTriggerOvernight : public AActor
//{
//	GENERATED_BODY()
//
//public:
//
//	//Sets default values for this actor's properties
//	AUberAppTriggerOvernight();
//
//protected:
//
//	//Called when the game starts or when spawned
//	virtual void BeginPlay() override;
//
//	UFUNCTION()
//	void OnSphereBeginOverlap(UPrimitiveComponent* OverlappedComponent, AActor* OtherActor, UPrimitiveComponent* OtherComp, int32 OtherBodyIndex, bool bFromSweep, const FHitResult& SweepResult);
//
//	UFUNCTION()
//	void OnSphereEndOverlap(UPrimitiveComponent* OverlappedComponent, AActor* OtherActor, UPrimitiveComponent* OtherComp, int32 OtherBodyIndex);
//
//	UPROPERTY(VisibleAnywhere, Category = "Zone")
//	USphereComponent* ZoneSphere = nullptr;
//
//	UPROPERTY(EditAnywhere, BlueprintReadWrite, Category = "Uber")
//	UUberAppWidgetOvernight* UberWidget = nullptr;
//};
