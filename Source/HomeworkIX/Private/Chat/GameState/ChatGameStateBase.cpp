// Fill out your copyright notice in the Description page of Project Settings.


#include "Chat/GameState/ChatGameStateBase.h"

#include "Chat/Controller/ChatPlayerController.h"
#include "Kismet/GameplayStatics.h"

void AChatGameStateBase::BroadcastJoinMessage_Implementation(const FString& JoinMessage)
{
	if (HasAuthority() == false)
	{
		APlayerController* PC = UGameplayStatics::GetPlayerController(GetWorld(), 0);
		if (PC)
		{
			if (AChatPlayerController* CPC = Cast<AChatPlayerController>(PC))
			{
				FString BroadcastMessage = JoinMessage + TEXT(" Joined.");
				CPC->PrintMessage(BroadcastMessage);
			}
		}
	}
}
