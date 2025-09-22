// Fill out your copyright notice in the Description page of Project Settings.


#include "Asteroide.h"
#include "AstLimit.h"
#include "Bullet.h"
#include "Components/SphereComponent.h"

// Sets default values
AAsteroide::AAsteroide()
{
 	// Set this actor to call Tick() every frame.  You can turn this off to improve performance if you don't need it.
	PrimaryActorTick.bCanEverTick = true;

	BoxCollision = CreateDefaultSubobject<USphereComponent>("BoxCollision");
	RootComponent = BoxCollision;
	
	StaticMesh = CreateDefaultSubobject<UStaticMeshComponent>(TEXT("StaticMesh"));
	StaticMesh->SetupAttachment(BoxCollision);
	PrimitiveRoot= Cast<UPrimitiveComponent>(GetRootComponent());
	PrimitiveRoot->SetSimulatePhysics(true);
	PrimitiveRoot->SetEnableGravity(false);
	hp = FMath::RandRange(1, 3);
	score = hp*10;
}

// Called when the game starts or when spawned
void AAsteroide::BeginPlay()
{
	Super::BeginPlay();
	SpaceShip = Cast<ASpaceShip>(GetWorld()->GetFirstPlayerController()->GetPawn());
	FVector vTarget = SpaceShip->GetActorLocation();
	vDesired = vTarget - GetActorLocation();
	vDesired.Normalize();
	vDesired *= dMaxSpeed/hp;
	RootComponent=Cast<UPrimitiveComponent>(GetRootComponent());
	BoxCollision->OnComponentBeginOverlap.AddDynamic(this, &AAsteroide::OnOverlapStart);
	PrimitiveRoot->AddForce(vDesired);
}

// Called every frame
void AAsteroide::Tick(float DeltaTime)
{
	Super::Tick(DeltaTime);
	//PrimitiveRoot->AddForce(vDesired);
}

void AAsteroide::OnOverlapStart(UPrimitiveComponent* OverlapComp, AActor* OtherActor, UPrimitiveComponent* OtherComp,
	int32 OtherBodyIndex, bool bFromSweep, const FHitResult& SweepResult)
{
	ASpaceShip* ship = Cast<ASpaceShip>(OtherActor);
	ABullet* bullet = Cast<ABullet>(OtherActor);
	AAstLimit* limit = Cast<AAstLimit>(OtherActor);
	AAsteroide* asteroide = Cast<AAsteroide>(OtherActor);
	

	if (ship!=nullptr)
	{
		SpaceShip->LoseHp();
		Explode();
		Destroy();
	}
	if (bullet!=nullptr)
	{
		hp--;
		bullet->Destroy();
		if (hp<=0)
		{
			SpaceShip->AddScore(score);
			Explode();
			Destroy();
		}
	}

	if (limit!=nullptr)
	{
		Destroy();
	}
	if (asteroide!=nullptr)
	{
		hp--;
		if (hp<=0)
		{
			Explode();
			Destroy();
		}
	}
}

void AAsteroide::Explode_Implementation()
{
}


