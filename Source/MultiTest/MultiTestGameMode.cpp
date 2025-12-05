// Copyright Epic Games, Inc. All Rights Reserved.

#include "MultiTestGameMode.h"

#include "Blueprint/UserWidget.h"

AMultiTestGameMode::AMultiTestGameMode()
{
	// stub
}

void AMultiTestGameMode::BeginPlay()
{
	Super::BeginPlay();

	if (LobbyWidgetClass)
	{
		LobbyWidget = CreateWidget<UUserWidget>(GetWorld(), LobbyWidgetClass);
		if (LobbyWidget)
		{
			LobbyWidget->AddToViewport();
		}
	}
}
