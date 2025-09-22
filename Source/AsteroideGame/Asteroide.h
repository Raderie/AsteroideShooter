// Fill out your copyright notice in the Description page of Project Settings.

#pragma once

#include "SpaceShip.h"
#include "CoreMinimal.h"
#include "GameFramework/Actor.h"
#include "Asteroide.generated.h"

UCLASS()
class ASTEROIDEGAME_API AAsteroide : public AActor
{
	GENERATED_BODY()
	
public:	
	// Sets default values for this actor's properties
	AAsteroide();

	UPROPERTY(VisibleAnywhere)
	class USphereComponent* BoxCollision;
	
	UPROPERTY(VisibleAnywhere, meta = (AllowPrivateAccess = "true"))
	class UStaticMeshComponent* StaticMesh;

	UPROPERTY(EditAnywhere)
	float dMaxSpeed = 1000;
	
	FVector vDesired;
	UPrimitiveComponent* PrimitiveRoot;

	UPROPERTY(EditAnywhere,BlueprintReadWrite)
	int hp=1;
	int score = 10;

	UPROPERTY(EditAnywhere)
	ASpaceShip* SpaceShip;

	UFUNCTION(BlueprintNativeEvent, BlueprintCallable)
	void Explode();
	void Explode_Implementation();
	


protected:
	// Called when the game starts or when spawned
	virtual void BeginPlay() override;

	UFUNCTION()
	void OnOverlapStart(UPrimitiveComponent* OverlapComp, AActor* OtherActor, UPrimitiveComponent* OtherComp,
		int32 OtherBodyIndex, bool bFromSweep, const FHitResult & SweepResult);
	
public:	
	// Called every frame
	virtual void Tick(float DeltaTime) override;
};
