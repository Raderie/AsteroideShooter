// Fill out your copyright notice in the Description page of Project Settings.


#include "AstLimit.h"

#include "Components/BoxComponent.h"

// Sets default values
AAstLimit::AAstLimit()
{
 	// Set this actor to call Tick() every frame.  You can turn this off to improve performance if you don't need it.
	PrimaryActorTick.bCanEverTick = true;
	
	BoxCollision = CreateDefaultSubobject<UBoxComponent>("BoxCollision");
	RootComponent = BoxCollision;

}

// Called when the game starts or when spawned
void AAstLimit::BeginPlay()
{
	Super::BeginPlay();
	
}

// Called every frame
void AAstLimit::Tick(float DeltaTime)
{
	Super::Tick(DeltaTime);

}


