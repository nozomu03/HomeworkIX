// Fill out your copyright notice in the Description page of Project Settings.


#include "Chat/UI/AlertUI.h"

#include "Components/Button.h"

void UAlertUI::NativeConstruct()
{
	Super::NativeConstruct();
	GetWorld()->GetTimerManager().SetTimer(HiddenTimerHandle, [this]()
	{
		SetVisibility(ESlateVisibility::Hidden);
		GetWorld()->GetTimerManager().ClearTimer(HiddenTimerHandle);
	}, 3.0f, false);
}

void UAlertUI::NativeDestruct()
{
	Super::NativeDestruct();
}
