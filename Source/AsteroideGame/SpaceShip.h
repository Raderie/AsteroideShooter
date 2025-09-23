// Fill out your copyright notice in the Description page of Project Settings.

#pragma once
#include "Bullet.h"
#include "CoreMinimal.h"
#include "GameFramework/Pawn.h"
#include "EnhancedInputComponent.h"
#include "InputActionValue.h"
#include "EnhancedInputSubsystems.h"
#include "SpaceShip.generated.h"

class UInputMappingContext;
class UInputAction;
class UInputComponent;


UCLASS()
class ASTEROIDEGAME_API ASpaceShip : public APawn
{
	GENERATED_BODY()

public:
	// Sets default values for this pawn's properties
	ASpaceShip();

	// Called to bind functionality to input
	virtual void SetupPlayerInputComponent(class UInputComponent* PlayerInputComponent) override;

	void Move(const struct FInputActionValue& ActionValue);

	void Rotate(const struct FInputActionValue& ActionValue);
	
	UPROPERTY(VisibleAnywhere)
	class UBoxComponent* BoxCollision;
	
	UPROPERTY(VisibleAnywhere, meta = (AllowPrivateAccess = "true"))
	class UStaticMeshComponent* StaticMesh;

	UPROPERTY(EditAnywhere)
	class UFloatingPawnMovement* Movement;

	UPROPERTY(EditAnywhere)
	float MoveScale;
	UPROPERTY(EditAnywhere)
	double RotateScale;
	UPROPERTY(EditAnywhere)
	double FrontDist =100;
	UPROPERTY(EditAnywhere,BlueprintReadWrite,Category="UI")
	int hp=3;
	UPROPERTY(EditAnywhere,BlueprintReadWrite,Category="UI")
	float score = 0;
	
protected:
	// Called when the game starts or when spawned
	virtual void BeginPlay() override;

	UFUNCTION()
	void Shoot();
	bool bShoot=false;

	UFUNCTION()
	void ChangeShoot();
public:	
	// Called every frame
	virtual void Tick(float DeltaTime) override;

	UPROPERTY(EditDefaultsOnly, Category = "Spawning")
	TSubclassOf<ABullet> bullet;

	UFUNCTION(BlueprintNativeEvent, BlueprintCallable)
	void refresh();
	void refresh_Implementation();

	UFUNCTION()
	void LoseHp();

	UFUNCTION()
	void AddScore(int a);
	
	UFUNCTION(BlueprintNativeEvent, BlueprintCallable)
    void Explode();
    void Explode_Implementation();
	
};
