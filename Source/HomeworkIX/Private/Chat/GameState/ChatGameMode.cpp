// Fill out your copyright notice in the Description page of Project Settings.


#include "Chat/GameState/ChatGameMode.h"

#include "Chat/Controller/ChatPlayerController.h"
#include "Chat/GameState/ChatGameStateBase.h"
#include "Chat/GameState/ChatPlayerState.h"
#include "Chat/GameState/FJudgeResult.h"
#include "HomeworkIX/HomeworkIX.h"
#include "Kismet/GameplayStatics.h"
#include "Misc/DefaultValueHelper.h"

void AChatGameMode::PostLogin(APlayerController* NewPlayer)
{
	Super::PostLogin(NewPlayer);
	
	if (AChatPlayerController* PC = Cast<AChatPlayerController>(NewPlayer))
	{
		AllPlayerControllers.Add(PC);
		FString PlayerName = "Someone";
		PC->ChatPlayerState = PC->GetPlayerState<AChatPlayerState>();
		if (PC->ChatPlayerState)
		{
			PC->ChatPlayerState->SetPlayerName(FString::Printf(TEXT("Player %d"), AllPlayerControllers.Num()));
			PlayerName = PC->ChatPlayerState->GetPlayerName();
		}
		if (AChatGameStateBase* ChatGameState = GetGameState<AChatGameStateBase>())
		{
			ChatGameState->BroadcastJoinMessage(FString::Printf(TEXT("%s"), *PlayerName));
		}
		PC->SetAlertText(FText::FromString("Connected."));
	}
}

FString AChatGameMode::MakeDigit()
{
	TArray<char> Numbers = {'1', '2', '3', '4', '5', '6', '7', '8', '9'};
	FString Digit = "000";
	int32 NumberIndex = 0;
	for (int i = 0; i < Digit.Len(); i++)
	{
		NumberIndex = FMath::RandRange(0, Numbers.Num() - 1);
		Digit[i] = Numbers[NumberIndex];
		Numbers.RemoveAt(NumberIndex);
	}
	return Digit;
}

bool AChatGameMode::CheckString(const FString& InputString)
{
	if (InputString.Len() != 3)
	{
		return false;
	}
	int32 Digit;	
	if (FDefaultValueHelper::ParseInt(InputString, Digit))
	{
		TSet<int32> BreakDigit;
		BreakDigit.Add(Digit / 100);
		BreakDigit.Add((Digit / 10) % 10);
		BreakDigit.Add(Digit % 10);
		if (BreakDigit.Num() != 3)
		{
			return false;
		}
		for (int32 NowDigit : BreakDigit)
		{
			if (NowDigit == 0)
			{
				return false;
			}
		}
	}
	else
	{
		return false;
	}
	return true;
}

FJudgeResult AChatGameMode::JudgeString(const FString& Digit, const FString& InputString)
{
	int32 StrikeCount = 0, BallCount = 0;
	
	for (int i = 0; i < Digit.Len(); i++)
	{
		if (Digit[i] == InputString[i])
		{
			StrikeCount++;
		}
		else
		{
			if (Digit.Contains(FString::Chr(InputString[i])))
			{
				BallCount++;
			}
		}
	}
	
	FJudgeResult Result = {StrikeCount, BallCount};
	UE_LOG(LogTemp, Warning, TEXT("Digit: %s"), *Digit);
	// if (StrikeCount == 0 && BallCount == 0)
	// {
	// 	return TEXT("OUT");	
	// }
	// FString Result = FString::Printf(TEXT("%dS%dB"), StrikeCount, BallCount);
	return Result;
}

void AChatGameMode::HandleClientMessage(AChatPlayerController* CPC, const FString& InputString)
{
	TArray<FString> Strings;
	FString NetModeString = HomeWorkIXLibrary::GetNetModeString(this);
	bool bWin = false;
	bool bDraw = true;
	if (CPC->ChatPlayerState){
		FString PlayerName = CPC->ChatPlayerState->GetPlayerName();
		if (CheckString(InputString))
		{
			if (CPC->ChatPlayerState->GetNowTryCount() < CPC->ChatPlayerState->GetMaxTryCount())
			{
				FJudgeResult Result = JudgeString(SecretDigit, InputString);
				FString ResultString;
				CPC->ChatPlayerState->SetNowTryCount(CPC->ChatPlayerState->GetNowTryCount() + 1);
				if (Result.StrikeCount == 0 && Result.BallCount == 0)
				{
					 ResultString = TEXT("OUT");
				}
				else
				{
					UE_LOG(LogTemp, Warning, TEXT("Strike Count: %d"), Result.StrikeCount);
					if (Result.StrikeCount == 3)
					{
						bWin = true;
						bDraw = false;
					}
					ResultString = FString::Printf(TEXT("%s, %dS%dB To: %s (%d/%d)"), *NetModeString, Result.StrikeCount, Result.BallCount, *PlayerName, CPC->ChatPlayerState->GetNowTryCount(), CPC->ChatPlayerState->GetMaxTryCount());
				}
				Strings.Add(FString::Printf(TEXT("%s, %s"), *PlayerName, *InputString));
				Strings.Add(ResultString);
			}
			else
			{
				Strings.Add(FString::Printf(TEXT("%s, 더 이상 시도할 수 없음. To: %s"), *NetModeString, *PlayerName));
			}
		}
		else
		{
			Strings.Add(FString::Printf(TEXT("%s, %s. 다시 입력하세요."), *NetModeString, *PlayerName));
			bDraw = false;
		}
		for (AChatPlayerController* PC : AllPlayerControllers)
		{
			if (PC->ChatPlayerState->GetNowTryCount() < PC->ChatPlayerState->GetMaxTryCount())
			{
				bDraw = false;	
			}
		}

	}
	else
	{
		Strings.Add(FString::Printf(TEXT("%s, 경고: 알 수 없는 플레이어"), *NetModeString));
	}
	
	for (AChatPlayerController* PC : AllPlayerControllers)
	{
		if (bWin)
		{
			PC->SetAlertText(FText::FromString(FString::Printf(TEXT("%s has won the game"), *CPC->ChatPlayerState->GetPlayerName())));
		}
		if (bDraw)
		{
			PC->SetAlertText(FText::FromString(FString::Printf(TEXT("Draw!"))));
		}
		for (const FString& String : Strings)
		{
			PC->ReceiveMessageFromServer(String);
		}
		if (bWin || bDraw)
		{
			PC->ShowUI();
			GetWorld()->GetTimerManager().SetTimer(ResetTimerHandle, this, &AChatGameMode::ResetGame, 2.0f, false);
		}
	}
}

void AChatGameMode::BeginPlay()
{
	Super::BeginPlay();
	SecretDigit = MakeDigit();
	// GEngine->AddOnScreenDebugMessage(-1, 10.f, FColor::Red, FString::Printf(TEXT("Is Can? %d"), CheckString("91C")));
	UE_LOG(LogTemp, Warning, TEXT("Secret Digit: %s"), *SecretDigit);
}

void AChatGameMode::ResetGame()
{
	GetWorld()->GetTimerManager().ClearTimer(ResetTimerHandle);
	SecretDigit = MakeDigit();
	for (AChatPlayerController* PC : AllPlayerControllers)
	{
		PC->ChatPlayerState->SetNowTryCount(0);
		PC->HideUI();
	}
}
