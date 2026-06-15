// Fill out your copyright notice in the Description page of Project Settings.


#include "Chat/Player/ChatPawn.h"

#include "HomeworkIX/HomeworkIX.h"


// Sets default values
AChatPawn::AChatPawn()
{
	// Set this pawn to call Tick() every frame.  You can turn this off to improve performance if you don't need it.
	PrimaryActorTick.bCanEverTick = true;
}

// Called when the game starts or when spawned
void AChatPawn::BeginPlay()
{
	Super::BeginPlay();
	FString NetRoleString = HomeWorkIXLibrary::GetRoleString(this);
	FString FinalString = FString::Printf(TEXT("BeginPlay by %s : %s"), *HomeWorkIXLibrary::GetNetModeString(this), *NetRoleString);
	HomeWorkIXLibrary::MyPrintString(this, FinalString, 10.f);
}

// Called every frame
void AChatPawn::Tick(float DeltaTime)
{
	Super::Tick(DeltaTime);
}

void AChatPawn::PossessedBy(AController* NewController)
{
	Super::PossessedBy(NewController);
	FString NetRoleString = HomeWorkIXLibrary::GetRoleString(this);
	FString FinalString = FString::Printf(TEXT("Possessed by %s : %s"), *HomeWorkIXLibrary::GetNetModeString(this), *NetRoleString);
	HomeWorkIXLibrary::MyPrintString(this, FinalString, 10.f);
	
}

// Called to bind functionality to input
void AChatPawn::SetupPlayerInputComponent(UInputComponent* PlayerInputComponent)
{
	Super::SetupPlayerInputComponent(PlayerInputComponent);
}

