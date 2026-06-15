// Fill out your copyright notice in the Description page of Project Settings.

#pragma once

#include "CoreMinimal.h"
#include "GameFramework/GameStateBase.h"
#include "ChatGameStateBase.generated.h"

/**
 * 
 */
UCLASS()
class HOMEWORKIX_API AChatGameStateBase : public AGameStateBase
{
	GENERATED_BODY()
	
public:
	UFUNCTION(NetMulticast, Reliable)
	void BroadcastJoinMessage(const FString& JoinMessage = TEXT("XXXXXX"));
};
