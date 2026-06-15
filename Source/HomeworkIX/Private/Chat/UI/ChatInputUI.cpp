// Fill out your copyright notice in the Description page of Project Settings.


#include "Chat/UI/ChatInputUI.h"

#include "Chat/Controller/ChatPlayerController.h"
#include "Components/EditableTextBox.h"

void UChatInputUI::OnTextCommited(const FText& Text, ETextCommit::Type Arg)
{
	if(Arg == ETextCommit::OnEnter)
	{
		if (APlayerController* PC = GetOwningPlayer())
		{
			if (AChatPlayerController* Controller = Cast<AChatPlayerController>(PC))
			{
				Controller->SetMessage(Text.ToString());
				ChatInputBox->SetText(FText());
			}
		}	
	}
}

void UChatInputUI::NativeConstruct()
{
	Super::NativeConstruct();
	if (ChatInputBox->OnTextCommitted.IsAlreadyBound(this, &ThisClass::OnTextCommited) == false)
	{
		ChatInputBox->OnTextCommitted.AddDynamic(this, &ThisClass::OnTextCommited);
	}
}

void UChatInputUI::NativeDestruct()
{
	Super::NativeDestruct();
	if (ChatInputBox->OnTextCommitted.IsAlreadyBound(this, &ThisClass::OnTextCommited) == true)
	{
		ChatInputBox->OnTextCommitted.RemoveDynamic(this, &ThisClass::OnTextCommited);
	}
}
