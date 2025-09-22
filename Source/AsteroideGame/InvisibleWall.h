// Fill out your copyright notice in the Description page of Project Settings.

#pragma once
#include "Asteroide.h"
#include "CoreMinimal.h"
#include "GameFramework/Actor.h"
#include "InvisibleWall.generated.h"

UCLASS()
class ASTEROIDEGAME_API AInvisibleWall : public AActor
{
	GENERATED_BODY()
	
public:	
	// Sets default values for this actor's properties
	AInvisibleWall();
	
	
	UPROPERTY(VisibleAnywhere)
	class UBoxComponent* BoxCollision;

	UPROPERTY(EditAnywhere,BlueprintReadWrite, Category="Timer")
	int timerMin=50;

	UPROPERTY(EditAnywhere,BlueprintReadWrite, Category="Timer")
	int timerMax=400;

	UPROPERTY(EditAnywhere,BlueprintReadWrite, Category="Spawn")
	int xMin;

	UPROPERTY(EditAnywhere,BlueprintReadWrite, Category="Spawn")
	int xMax;
	
	UPROPERTY(EditAnywhere,BlueprintReadWrite, Category="Spawn")
	int yMin;

	UPROPERTY(EditAnywhere,BlueprintReadWrite, Category="Spawn")
	int yMax;
protected:
	// Called when the game starts or when spawned
	virtual void BeginPlay() override;

	//FTimerHandle MyTimerHandle;
	
	int32 TimerCount = 0;

	void OnTimer();
	
	virtual void EndPlay(const EEndPlayReason::Type EndPlayReason) override;

	int nextTimer=40;
	
public:	
	// Called every frame
	virtual void Tick(float DeltaTime) override;

	UPROPERTY(EditDefaultsOnly, Category = "Spawning")
	TSubclassOf<AAsteroide> Asteroide;
};
