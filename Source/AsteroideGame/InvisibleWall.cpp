// Fill out your copyright notice in the Description page of Project Settings.


#include "InvisibleWall.h"
#include "Components/BoxComponent.h"

// Sets default values
AInvisibleWall::AInvisibleWall()
{
 	// Set this actor to call Tick() every frame.  You can turn this off to improve performance if you don't need it.
	PrimaryActorTick.bCanEverTick = true;

	BoxCollision = CreateDefaultSubobject<UBoxComponent>("BoxCollision");
	RootComponent = BoxCollision;

}

// Called when the game starts or when spawned
void AInvisibleWall::BeginPlay()
{
	Super::BeginPlay();

	nextTimer = FMath::RandRange(timerMin, timerMax);
	FTimerHandle MyTimerHandle;
	GetWorldTimerManager().SetTimer(MyTimerHandle, this, &AInvisibleWall::OnTimer, nextTimer, true);
}

// Called every frame
void AInvisibleWall::Tick(float DeltaTime)
{
	Super::Tick(DeltaTime);
	//OnTimer();

}

void AInvisibleWall::OnTimer()
{
	// Increment the counter and debug
	// Are we done counting?
		//TimerCount = 0;
		if (timerMax>timerMin + 20)
		{
			timerMax-=5;
		}
		nextTimer += FMath::RandRange(timerMin, timerMax);
		//GetWorldTimerManager().ClearTimer(MyTimerHandle);
		//GetWorldTimerManager().SetTimer(MyTimerHandle, this, &AInvisibleWall::OnTimer, nextTimer, true);
		FVector SpawnLocation = FVector(FMath::RandRange(GetActorLocation().X-xMin, GetActorLocation().X+xMax),
			FMath::RandRange(GetActorLocation().Y-yMin, GetActorLocation().Y+yMax),
			GetActorLocation().Z);
		FRotator SpawnRotation = FRotator::ZeroRotator;

		GetWorld()->SpawnActor<AAsteroide>(Asteroide, SpawnLocation, SpawnRotation);
		
	//}
}

void AInvisibleWall::EndPlay(const EEndPlayReason::Type EndPlayReason)
{
	Super::EndPlay(EndPlayReason);

	//..GetWorldTimerManager().ClearTimer(MyTimerHandle);
}

