// Fill out your copyright notice in the Description page of Project Settings.

#pragma once

#include "CoreMinimal.h"
#include "GameFramework/PlayerController.h"
#include "ChatPlayerController.generated.h"

class AChatPlayerState;
class UChatInputUI;
/**
 * 
 */
UCLASS()
class HOMEWORKIX_API AChatPlayerController : public APlayerController
{
	GENERATED_BODY()
	
public:
	UFUNCTION(Server, Reliable)
	void SendMessageToServer(const FString& NowMessage);
	
	UFUNCTION(Client, Reliable)
	void ReceiveMessageFromServer(const FString& NowMessage);
	
	UFUNCTION(BlueprintCallable)
	FText GetAlertText();
	
	UFUNCTION(Client, Reliable)
	void ShowUI();
	
	UFUNCTION(Client, Reliable)
	void HideUI();


protected:
	virtual void BeginPlay() override;
	
	UPROPERTY(EditDefaultsOnly)
	TSubclassOf<UChatInputUI> ChatInputUIClass;
	UPROPERTY()
	TObjectPtr<UChatInputUI> ChatInputUIInstance;
	
	UPROPERTY(EditDefaultsOnly)
	TSubclassOf<UUserWidget> AlertUIClass;
	UPROPERTY()
	TObjectPtr<UUserWidget> AlertUIInstance;
	
	UPROPERTY(Replicated, BlueprintReadOnly)
	FText AlertText;
	
	
	FString Message;

public:
	UPROPERTY()
	TObjectPtr<AChatPlayerState> ChatPlayerState;

	void SetAlertText(const FText& NewText);
	
	void SetMessage(FString NewMessage);
	FString GetMessage();
	void PrintMessage(const FString& NowMessage);
	virtual void GetLifetimeReplicatedProps(TArray<class FLifetimeProperty>& OutLifetimeProps) const override;

	
};
