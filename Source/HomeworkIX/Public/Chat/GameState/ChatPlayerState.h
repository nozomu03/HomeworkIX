// Fill out your copyright notice in the Description page of Project Settings.

#pragma once

#include "CoreMinimal.h"
#include "GameFramework/PlayerState.h"
#include "ChatPlayerState.generated.h"

/**
 * 
 */
UCLASS()
class HOMEWORKIX_API AChatPlayerState : public APlayerState
{
	GENERATED_BODY()
	
public:
	AChatPlayerState();
	AChatPlayerState(int32 Count);
	virtual void SetPlayerName(const FString& S) override;
	int32 GetMaxTryCount() const;
	int32 GetNowTryCount() const;
	void SetNowTryCount(int32 Count);
	
protected:	
	UPROPERTY(Replicated)
	int32 MaxTryCount;
	UPROPERTY(Replicated)
	int32 NowTryCount;
	
	virtual void GetLifetimeReplicatedProps(TArray<class FLifetimeProperty>& OutLifetimeProps) const override;
};
