// Fill out your copyright notice in the Description page of Project Settings.

#pragma once

#include "CoreMinimal.h"
#include "Blueprint/UserWidget.h"
#include "ChatInputUI.generated.h"

class UEditableTextBox;
/**
 * 
 */
UCLASS()
class HOMEWORKIX_API UChatInputUI : public UUserWidget
{
	GENERATED_BODY()
	
public:
	UFUNCTION()
	void OnTextCommited(const FText& Text, ETextCommit::Type Arg);
	
protected:
	virtual void NativeConstruct() override;
	virtual void NativeDestruct() override;

public:
	UPROPERTY(meta=(BindWidget))
	TObjectPtr<UEditableTextBox> ChatInputBox;
};
