// Fill out your copyright notice in the Description page of Project Settings.


#include "Chat/Controller/ChatPlayerController.h"

#include "Chat/GameState/ChatGameMode.h"
#include "Chat/UI/ChatInputUI.h"
#include "HomeworkIX/HomeworkIX.h"
#include "Kismet/GameplayStatics.h"
#include "Chat/GameState/ChatPlayerState.h"
#include "Net/UnrealNetwork.h"

void AChatPlayerController::HideUI_Implementation()
{
	UE_LOG(LogTemp, Warning, TEXT("IsValid(AlertUIInstance) : %d"), IsValid(AlertUIInstance));
	if (IsValid(AlertUIInstance))
	{
		AlertUIInstance.Get()->SetVisibility(ESlateVisibility::Hidden);
	}
}

void AChatPlayerController::BeginPlay()
{
	Super::BeginPlay();
	if (IsLocalController() == false)
	{
		return;
	}
	
	FInputModeUIOnly InputModeUIOnly;
	SetInputMode(InputModeUIOnly);
	
	if (IsValid(ChatInputUIClass) == true)
	{
		ChatInputUIInstance = CreateWidget<UChatInputUI>(this, ChatInputUIClass);
		if (IsValid(ChatInputUIInstance) == true)
		{
			ChatInputUIInstance->AddToViewport();
		}
	}
	
	if (AlertUIClass)
	{
		AlertUIInstance = CreateWidget<UUserWidget>(this, AlertUIClass);
		if (AlertUIInstance)
		{
			AlertUIInstance->AddToViewport();
		}
	}
}

void AChatPlayerController::ReceiveMessageFromServer_Implementation(const FString& NowMessage)
{
	PrintMessage(NowMessage);
}

void AChatPlayerController::SendMessageToServer_Implementation(const FString& NowMessage)
{
	// for (TActorIterator<AChatPlayerController> ActorItr(GetWorld()); ActorItr; ++ActorItr)
	// {
	// 	AChatPlayerController* PC = *ActorItr;
	// 	if (IsValid(PC) == true)
	// 	{
	// 		PC->ReceiveMessageFromServer(NowMessage);
	// 	}
	// }
	if (AGameModeBase* GameModeBase = UGameplayStatics::GetGameMode(this))
	{
		if (AChatGameMode* ChatGameMode = Cast<AChatGameMode>(GameModeBase))
		{
			ChatGameMode->HandleClientMessage(this, NowMessage);
		}
	}
}

FText AChatPlayerController::GetAlertText()
{
	return AlertText;  
}

void AChatPlayerController::SetAlertText(const FText& NewText)
{
	AlertText = NewText;
}

void AChatPlayerController::ShowUI_Implementation()
{
	UE_LOG(LogTemp, Warning, TEXT("IsValid(AlertUIInstance) : %d"), IsValid(AlertUIInstance));
	if (IsValid(AlertUIInstance))
	{
		AlertUIInstance.Get()->SetVisibility(ESlateVisibility::Visible);
	}
}

void AChatPlayerController::SetMessage(FString NewMessage)
{
	Message = NewMessage;
	if (IsLocalController())
	{
		SendMessageToServer(Message);
	}
}

FString AChatPlayerController::GetMessage()
{
	return Message;
}

void AChatPlayerController::PrintMessage(const FString& NowMessage)
{
	HomeWorkIXLibrary::MyPrintString(this, NowMessage, 10.f);
}

void AChatPlayerController::GetLifetimeReplicatedProps(TArray<class FLifetimeProperty>& OutLifetimeProps) const
{
	Super::GetLifetimeReplicatedProps(OutLifetimeProps);
	DOREPLIFETIME(ThisClass, AlertText);
}
