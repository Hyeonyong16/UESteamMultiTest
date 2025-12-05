// Fill out your copyright notice in the Description page of Project Settings.


#include "UI/PlayerRowWidget.h"

#include "Components/TextBlock.h"
#include "GameFramework/PlayerState.h"

void UPlayerRowWidget::NativeConstruct()
{
	Super::NativeConstruct();
}

void UPlayerRowWidget::Init(APlayerState* PlayerState)
{
	if (PlayerState && Text_PlayerName)
	{
		Text_PlayerName->SetText(FText::FromString(PlayerState->GetPlayerName()));
	}
}
