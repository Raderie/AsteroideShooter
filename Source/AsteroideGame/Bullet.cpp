// Fill out your copyright notice in the Description page of Project Settings.


#include "Bullet.h"
#include "AstLimit.h"
#include "Components/SphereComponent.h"

// Sets default values
ABullet::ABullet()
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
}

// Called when the game starts or when spawned
void ABullet::BeginPlay()
{
	Super::BeginPlay();
}

// Called every frame
void ABullet::Tick(float DeltaTime)
{
	Super::Tick(DeltaTime);

}

void ABullet::OnOverlapStart(UPrimitiveComponent* OverlapComp, AActor* OtherActor, UPrimitiveComponent* OtherComp,
	int32 OtherBodyIndex, bool bFromSweep, const FHitResult& SweepResult)
{
	AAstLimit* limit = Cast<AAstLimit>(OtherActor);

	if (limit!=nullptr)
	{
		Destroy();
	}
}

void ABullet::move(FVector dir)
{
	vDesired = dir;
	vDesired.Normalize();
	vDesired *= dMaxSpeed;
	RootComponent=Cast<UPrimitiveComponent>(GetRootComponent());
	BoxCollision->OnComponentBeginOverlap.AddDynamic(this, &ABullet::OnOverlapStart);
	PrimitiveRoot->AddForce(vDesired);
}

