// Fill out your copyright notice in the Description page of Project Settings.


#include "MyActor.h"

// Sets default values
AMyActor::AMyActor()
{
 	// Set this actor to call Tick() every frame.  You can turn this off to improve performance if you don't need it.
	PrimaryActorTick.bCanEverTick = false; // Æ½ ½Å°æ ¤¤

}

// Called when the game starts or when spawned

void AMyActor::BeginPlay()
{
	Super::BeginPlay();

	SetActorLocation(FVector(0, 0, 50));

	for (int32 MoveCount = 1; MoveCount <= 10; ++MoveCount)
	{
		FVector BeforeLocation = GetActorLocation();

		Move();

		if (FMath::FRand() < 0.5)
		{
			TriggerEvent();
		}

		FVector AfterLocation = GetActorLocation();
		double MoveDistance = FVector::Dist(BeforeLocation, AfterLocation);

		if (GEngine)
		{
			GEngine->AddOnScreenDebugMessage(-1, 5, FColor::Yellow, FString::Printf(TEXT("Move %d : %s : Dist %.2f"), MoveCount, *AfterLocation.ToString(), MoveDistance));
		}
	}

	for (int32 TurnCount = 1; TurnCount <= 10; ++TurnCount)
	{
		Turn();
	}
}

void AMyActor::TriggerEvent()
{

    if (GEngine)
    {
        GEngine->AddOnScreenDebugMessage( -1, 5, FColor::Yellow, FString::Printf(TEXT("Event On")));
    }
}

// Called every frame
void AMyActor::Tick(float DeltaTime)
{
	Super::Tick(DeltaTime);

}

void AMyActor::Move()
{
	FVector Target;
	
	// -50 ¿¡¼­ 50 ±îÁö ·£´ý
	Target.X = FMath::FRandRange(-50.0, 50.0);
	Target.Y = FMath::FRandRange(-50.0, 50.0);
	Target.Z = 0;

	AddActorLocalOffset(Target);

	FVector CurrentLocation = GetActorLocation();
	if (GEngine)
	{
		GEngine->AddOnScreenDebugMessage(-1, 5, FColor::Red, CurrentLocation.ToString());
	}
	UE_LOG(LogTemp, Warning, TEXT("Location = %s"), *CurrentLocation.ToString());
}
void AMyActor::Turn()
{
	FRotator DeltaRotation;
	DeltaRotation.Yaw = FMath::FRandRange(-180.0, 180.0);
	DeltaRotation.Pitch = 0;
	DeltaRotation.Roll = 0;

	AddActorLocalRotation(DeltaRotation);

	FRotator CurrentRotation = GetActorRotation();
	if (GEngine)
	{
		GEngine->AddOnScreenDebugMessage(-1, 5, FColor::Red, CurrentRotation.ToString());
	}
	UE_LOG(LogTemp, Warning, TEXT("Rotation = %s"), *CurrentRotation.ToString());


}