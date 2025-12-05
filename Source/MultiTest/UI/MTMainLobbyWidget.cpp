// Fill out your copyright notice in the Description page of Project Settings.


#include "UI/MTMainLobbyWidget.h"

#include "PlayerRowWidget.h"
#include "SessionRowWidget.h"
#include "Components/Button.h"
#include "Components/ScrollBox.h"
#include "Components/TextBlock.h"
#include "GameFramework/GameStateBase.h"
#include "Kismet/GameplayStatics.h"
#include "Kismet/KismetSystemLibrary.h"

void UMTMainLobbyWidget::NativeConstruct()
{
	Super::NativeConstruct();

	SessionSubsystem = GetGameInstance()->GetSubsystem<UMTOnlineSessionSubsystem>();

	if (Button_Refresh)
	{
		Button_Refresh->OnClicked.AddDynamic(this, &UMTMainLobbyWidget::OnRefreshClicked);
	}

	if (Button_CreateSession)
	{
		Button_CreateSession->OnClicked.AddDynamic(this, &UMTMainLobbyWidget::OnCreateSessionClicked);
	}

	if (Button_Exit)
	{
		Button_Exit->OnClicked.AddDynamic(this, &UMTMainLobbyWidget::OnExitClicked);
	}

	if (Button_Leave)
	{
		Button_Leave->OnClicked.AddDynamic(this, &UMTMainLobbyWidget::OnLeaveClicked);
	}

	if (Button_StartGame)
	{
		Button_StartGame->OnClicked.AddDynamic(this, &UMTMainLobbyWidget::OnStartGameClicked);
	}

	if (Button_Ready)
	{
		Button_Ready->OnClicked.AddDynamic(this, &UMTMainLobbyWidget::OnReadyClicked);
	}

	if (SessionSubsystem)
	{
		SessionSubsystem->OnSessionsUpdated.AddDynamic(this, &UMTMainLobbyWidget::HandleSessionUpdated);
		SessionSubsystem->OnSessionsJoined.AddDynamic(this, &UMTMainLobbyWidget::HandleSessionJoined);
		SessionSubsystem->OnSessionsDestoryed.AddDynamic(this, &UMTMainLobbyWidget::HandleSessionDestroyed);

		// 시작 시 바로 세션 검색 진행
		SessionSubsystem->FindSession();
	}

	if (SessionSubsystem && SessionSubsystem->IsHost())
	{
		ShowLobby();
	}
	else
	{
		ShowBrowser();
	}
}

void UMTMainLobbyWidget::OnRefreshClicked()
{
	if (SessionSubsystem)
	{
		SessionSubsystem->FindSession();
	}
}

void UMTMainLobbyWidget::OnCreateSessionClicked()
{
	UE_LOG(LogTemp, Log, TEXT("[SteamSession] CreateSession Button Clicked=========================================================="));
	if (SessionSubsystem)
	{
		SessionSubsystem->CreateSession(8);
	}
}

void UMTMainLobbyWidget::OnExitClicked()
{
	UKismetSystemLibrary::QuitGame(this, GetOwningPlayer(), EQuitPreference::Quit, true);
}

void UMTMainLobbyWidget::OnLeaveClicked()
{
	if (SessionSubsystem)
	{
		SessionSubsystem->DestroySteamSession();
	}
}

void UMTMainLobbyWidget::OnStartGameClicked()
{
	if (!SessionSubsystem)
	{
		return;
	}

	if (SessionSubsystem->IsHost() == false)
	{
		return;
	}

	// 인게임으로 이동
	UE_LOG(LogTemp, Log, TEXT("[SteamSession] Host Clicked Start Btn"));
}

void UMTMainLobbyWidget::OnReadyClicked()
{
	UE_LOG(LogTemp, Log, TEXT("[SteamSession] Client Clicked Ready Btn"));
}

void UMTMainLobbyWidget::HandleSessionUpdated(int32 NumResults)
{
	UE_LOG(LogTemp, Log, TEXT("[SteamSession] HandleSessionUpdated"));
	RefreshSessionList();
}

void UMTMainLobbyWidget::HandleSessionJoined(bool Success)
{
	if (Success)
	{
		ShowLobby();
	}
}

void UMTMainLobbyWidget::HandleSessionDestroyed(bool Success)
{
	ShowBrowser();
}

void UMTMainLobbyWidget::ShowBrowser()
{
	UE_LOG(LogTemp, Log, TEXT("[SteamSession] ShowBrowser"));
	if (Panel_Browser)
	{
		//Panel_Browser->SetVisibility(ESlateVisibility::Visible);
	}

	if (Panel_Lobby)
	{
		Panel_Lobby->SetVisibility(ESlateVisibility::Collapsed);
	}

	// 방 목록 초기화
	RefreshSessionList();
}

void UMTMainLobbyWidget::ShowLobby()
{
	UE_LOG(LogTemp, Log, TEXT("[SteamSession] ShowLobby"));
	if (Panel_Browser)
	{
		//Panel_Browser->SetVisibility(ESlateVisibility::Collapsed);
	}

	if (Panel_Lobby)
	{
		Panel_Lobby->SetVisibility(ESlateVisibility::Visible);
	}

	UpdateLobbyInfo();
	RefreshPlayerList();
}

void UMTMainLobbyWidget::RefreshSessionList()
{
	if (!ScrollBox_SessionList)
	{
		return;
	}

	if (!SessionSubsystem)
	{
		return;
	}

	ScrollBox_SessionList->ClearChildren();

	if (!SessionRowClass)
	{
		return;
	}

	const TArray<FOnlineSessionSearchResult>& Results = SessionSubsystem->SessionSearchResults;

	UE_LOG(LogTemp, Log, TEXT("[SteamSession] Lobby Num : %d================================================================"), Results.Num());
	
	for (int32 i = 0; i < Results.Num(); ++i)
	{
		USessionRowWidget* Row = CreateWidget<USessionRowWidget>(this, SessionRowClass);
		if (Row)
		{
			Row->Init(Results[i], i, SessionSubsystem);
			ScrollBox_SessionList->AddChild(Row);
		}
	}
}

void UMTMainLobbyWidget::RefreshPlayerList()
{
	if (!ScrollBox_PlayerList)
	{
		return;
	}

	ScrollBox_PlayerList->ClearChildren();

	if (!PlayerRowClass)
	{
		return;
	}

	AGameStateBase* GameStateBase = UGameplayStatics::GetGameState(this);
	if (!GameStateBase)
	{
		return;
	}

	for (APlayerState* PlayerState : GameStateBase->PlayerArray)
	{
		UPlayerRowWidget* Row = CreateWidget<UPlayerRowWidget>(this, PlayerRowClass);
		if (Row)
		{
			Row->Init(PlayerState);
			ScrollBox_PlayerList->AddChild(Row);
		}
	}

	// 인원 정보 갱신
	FString CountStr = FString::Printf(TEXT("%d / 8"), GameStateBase->PlayerArray.Num());
	if (Text_PlayerCount)
	{
		Text_PlayerCount->SetText(FText::FromString(CountStr));
	}
}

void UMTMainLobbyWidget::UpdateLobbyInfo()
{
	if (Text_RoomName)
	{
		Text_RoomName->SetText(FText::FromString(TEXT("Lobby")));
	}

	if (Text_Ping)
	{
		Text_Ping->SetText(FText::FromString(TEXT("-")));
	}
}
