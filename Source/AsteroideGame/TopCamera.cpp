// Fill out your copyright notice in the Description page of Project Settings.


#include "TopCamera.h"

#include "Camera/CameraComponent.h"
#include "AsteroideGamePlayerController.h"

// Sets default values
ATopCamera::ATopCamera()
{
 	// Set this actor to call Tick() every frame.  You can turn this off to improve performance if you don't need it.
	PrimaryActorTick.bCanEverTick = true;
	Camera = CreateDefaultSubobject<UCameraComponent>(TEXT("Camera"));
}

// Called when the game starts or when spawned
void ATopCamera::BeginPlay()
{
	Super::BeginPlay();
	//AAsteroideGamePlayerController* FPC = Cast<AAsteroideGamePlayerController>(Controller);
	//check(FPC);
	//SetViewTargetWithBlend(Camera, 0.5f);
}

// Called every frame
void ATopCamera::Tick(float DeltaTime)
{
	Super::Tick(DeltaTime);

}

