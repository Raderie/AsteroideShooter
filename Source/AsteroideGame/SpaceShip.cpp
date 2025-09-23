// Fill out your copyright notice in the Description page of Project Settings.


#include "SpaceShip.h"
#include "AsteroideGamePlayerController.h"
#include "Components/BoxComponent.h"
#include "GameFramework/FloatingPawnMovement.h"

// Sets default values
ASpaceShip::ASpaceShip()
{
 	// Set this pawn to call Tick() every frame.  You can turn this off to improve performance if you don't need it.
	PrimaryActorTick.bCanEverTick = true;

	BoxCollision = CreateDefaultSubobject<UBoxComponent>("BoxCollision");
	RootComponent = BoxCollision;
	
	StaticMesh = CreateDefaultSubobject<UStaticMeshComponent>(TEXT("StaticMesh"));
	StaticMesh->SetupAttachment(BoxCollision);

	Movement = CreateDefaultSubobject<UFloatingPawnMovement>(TEXT("Movement"));

	MoveScale = 1.f;
	RotateScale = 200.f;
}

void ASpaceShip::Move(const FInputActionValue& ActionValue)
{
	FVector Input = ActionValue.Get<FInputActionValue::Axis3D>();
	AddMovementInput(GetActorRotation().RotateVector(Input), MoveScale);
}

void ASpaceShip::Rotate(const FInputActionValue& ActionValue)
{
FRotator Input(ActionValue[1], ActionValue[0], ActionValue[2]);
	Input *= GetWorld()->GetDeltaSeconds()*RotateScale;
	Input += GetActorRotation();
	Input.Pitch = FMath::Clamp(Input.Pitch, -89.9f, 89.9f);
	Input.Roll = 0;
	SetActorRotation(Input);
}

// Called when the game starts or when spawned
void ASpaceShip::BeginPlay()
{
	Super::BeginPlay();

}

void ASpaceShip::ChangeShoot()
{
	bShoot =false;
}

// Called every frame
void ASpaceShip::Tick(float DeltaTime)
{
	Super::Tick(DeltaTime);

}

void ASpaceShip::refresh_Implementation()
{
}

void ASpaceShip::LoseHp()
{
	hp--;
	refresh();
	/*
	 if(hp<=0){
	 losegame()
	 }
	 */
}

void ASpaceShip::AddScore(int a)
{
	score += a;
	refresh();
}

// Called to bind functionality to input


void ASpaceShip::SetupPlayerInputComponent(UInputComponent* PlayerInputComponent)
{
Super::SetupPlayerInputComponent(PlayerInputComponent);

	UEnhancedInputComponent* EIC = Cast<UEnhancedInputComponent>(PlayerInputComponent);
	AAsteroideGamePlayerController* FPC = Cast<AAsteroideGamePlayerController>(Controller);
	check(EIC &&& FPC);
	EIC->BindAction(FPC->MoveAction, ETriggerEvent::Triggered, this, &ASpaceShip::Move);
	EIC->BindAction(FPC->RotateAction, ETriggerEvent::Triggered, this, &ASpaceShip::Rotate);
	EIC->BindAction(FPC->ShootAction, ETriggerEvent::Triggered, this, &ASpaceShip::Shoot);
	
	ULocalPlayer* LocalPlayer = FPC->GetLocalPlayer();;
	check(LocalPlayer);
	UEnhancedInputLocalPlayerSubsystem* Subsystem =
		LocalPlayer->GetSubsystem<UEnhancedInputLocalPlayerSubsystem>();
	check(Subsystem);
	Subsystem->ClearAllMappings();
	Subsystem->AddMappingContext(FPC->PawnMappingContext,0);
}

void ASpaceShip::Shoot()
{
	if (bShoot==false)
	{
		bShoot=true;
		FVector SpawnLocation = FVector(GetActorLocation());//+(GetActorForwardVector()*FrontDist)
		Explode();
		ABullet* b = GetWorld()->SpawnActor<ABullet>(bullet, SpawnLocation, FRotator::ZeroRotator);
		if (b!=nullptr)
		{
			b->move(GetActorForwardVector());
		}
		FTimerHandle MyTimerHandle;
		GetWorldTimerManager().SetTimer(MyTimerHandle, this, &ASpaceShip::ChangeShoot, 0.3, false);
	}
}
void ASpaceShip::Explode_Implementation()
{
}

