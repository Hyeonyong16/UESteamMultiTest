// Fill out your copyright notice in the Description page of Project Settings.


#include "SteamMulti/MTGameInstance.h"
#include "SteamMulti/MTOnlineSessionSubsystem.h"

void UMTGameInstance::Init()
{
	Super::Init();

	UMTOnlineSessionSubsystem* Subsystem = GetSubsystem<UMTOnlineSessionSubsystem>();
	if (Subsystem == nullptr)
	{
		UE_LOG(LogTemp, Warning, TEXT("[GameInstance] SteamSessionSubsystem not created."));
	}
}

void UMTGameInstance::Shutdown()
{
	Super::Shutdown();
}

UMTOnlineSessionSubsystem* UMTGameInstance::GetOnlineSessionSubsystem()
{
	return GetSubsystem<UMTOnlineSessionSubsystem>();
}
