// Fill out your copyright notice in the Description page of Project Settings.


#include "UI/SessionRowWidget.h"

#include "Components/Button.h"
#include "Components/TextBlock.h"
#include "Net/NetworkMetricsDefs.h"

void USessionRowWidget::NativeConstruct()
{
	Super::NativeConstruct();

	if (Button_Join)
	{
		Button_Join->OnClicked.AddDynamic(this, &USessionRowWidget::OnJoinClicked);
	}
}

void USessionRowWidget::OnJoinClicked()
{
	if (SessionSubsystem && Index != INDEX_NONE)
	{
		SessionSubsystem->JoinSteamSession(Index);
	}
}

void USessionRowWidget::Init(const FOnlineSessionSearchResult& InResult, int32 InIndex,
	UMTOnlineSessionSubsystem* InSubSystem)
{
	CachedResult = InResult;
	Index = InIndex;
	SessionSubsystem = InSubSystem;

	FString ServerName;
	CachedResult.Session.SessionSettings.Get(FName("MAPNAME"), ServerName);

	if (Text_ServerName)
	{
		Text_ServerName->SetText(FText::FromString(ServerName.IsEmpty() ? TEXT("NoName") : ServerName));
	}

	if (Text_Ping)
	{
		Text_Ping->SetText(FText::AsNumber(CachedResult.PingInMs));
	}
}
