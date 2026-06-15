// Fill out your copyright notice in the Description page of Project Settings.

#pragma once

#include "CoreMinimal.h"
#include "GameFramework/GameModeBase.h"
#include "ChatGameMode.generated.h"

struct FJudgeResult;
class AChatPlayerController;
/**
 * 
 */
UCLASS()
class HOMEWORKIX_API AChatGameMode : public AGameModeBase
{
	GENERATED_BODY()
	
public:
	
	virtual void PostLogin(APlayerController* NewPlayer) override;
	FString MakeDigit();
	bool CheckString(const FString& InputString);
	FJudgeResult JudgeString(const FString& Digit, const FString& InputString);

	void HandleClientMessage(AChatPlayerController* CPC, const FString& InputString);
	
protected:
	FString SecretDigit;
	TArray<TObjectPtr<AChatPlayerController>> AllPlayerControllers;
	
	virtual void BeginPlay() override;
	
	void ResetGame();
	
	FTimerHandle ResetTimerHandle;
};
