// Fill out your copyright notice in the Description page of Project Settings.

#pragma once

#include "CoreMinimal.h"
#include "Blueprint/UserWidget.h"
#include "AlertUI.generated.h"

class UTextBlock;
class UButton;
/**
 * 
 */
UCLASS()
class HOMEWORKIX_API UAlertUI : public UUserWidget
{
	GENERATED_BODY()
	
public:
	UPROPERTY(meta=(BindWidget))
	UTextBlock* AlertText;

protected:
	virtual void NativeConstruct() override;
	virtual void NativeDestruct() override;
	
	FTimerHandle HiddenTimerHandle;
};
