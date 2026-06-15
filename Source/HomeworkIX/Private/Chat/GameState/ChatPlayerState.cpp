// Fill out your copyright notice in the Description page of Project Settings.


#include "Chat/GameState/ChatPlayerState.h"

#include "Net/UnrealNetwork.h"

AChatPlayerState::AChatPlayerState()
{
	MaxTryCount = 3;
}

AChatPlayerState::AChatPlayerState(int32 Count)
{
	MaxTryCount = Count;
}

void AChatPlayerState::SetPlayerName(const FString& S)
{
	Super::SetPlayerName(S);
	UE_LOG(LogTemp, Warning, TEXT("PlayerName:%s"), *GetPlayerName());
}

int32 AChatPlayerState::GetMaxTryCount() const
{
	return MaxTryCount;
}

int32 AChatPlayerState::GetNowTryCount() const
{
	return NowTryCount;
}

void AChatPlayerState::SetNowTryCount(int32 Count)
{
	NowTryCount = Count;
}

void AChatPlayerState::GetLifetimeReplicatedProps(TArray<class FLifetimeProperty>& OutLifetimeProps) const
{
	Super::GetLifetimeReplicatedProps(OutLifetimeProps);
	DOREPLIFETIME(AChatPlayerState, MaxTryCount);
	DOREPLIFETIME(AChatPlayerState, NowTryCount);
}
