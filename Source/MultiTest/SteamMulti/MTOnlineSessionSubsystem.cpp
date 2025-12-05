// Fill out your copyright notice in the Description page of Project Settings.


#include "SteamMulti/MTOnlineSessionSubsystem.h"

#include "OnlineSubsystemUtils.h"
#include "Blueprint/WidgetBlueprintLibrary.h"
#include "Interfaces/IHttpResponse.h"
#include "Kismet/GameplayStatics.h"
#include "Online/OnlineSessionNames.h"
#include "UI/MTMainLobbyWidget.h"

void UMTOnlineSessionSubsystem::Initialize(FSubsystemCollectionBase& Collection)
{
	Super::Initialize(Collection);

	// 세션 인터페이스 불러오기
	OnlineSubsystem = Online::GetSubsystem(GetWorld());
	if (OnlineSubsystem)
	{
		SessionInterface = OnlineSubsystem->GetSessionInterface();
	}

	// 델리게이트 함수 바인딩
	BindDelegates();
}

void UMTOnlineSessionSubsystem::Deinitialize()
{
	UnbindDelegates();
	SessionInterface = nullptr;
	OnlineSubsystem = nullptr;
	
	Super::Deinitialize();
}

void UMTOnlineSessionSubsystem::CreateSession(int32 MaxPlayers)
{
	if (SessionInterface.IsValid() == false)
	{
		UE_LOG(LogTemp, Log, TEXT("[SteamSession] SessionInterface is Invalid"));
		return;
	}
	UE_LOG(LogTemp, Log, TEXT("[SteamSession] [UMTOnlineSessionSubsystem] CreateSession Start ================================================="));
	
	bIsHost = true;

	// 이미 세션이 존재하고 있으면 세션 Destroy
	FNamedOnlineSession* ExistingSession = SessionInterface->GetNamedSession(NAME_GameSession);
	if (ExistingSession != nullptr)
	{
		SessionInterface->DestroySession(NAME_GameSession);
	}

	FOnlineSessionSettings Settings;
	Settings.bIsLANMatch = false;					// LAN 로컬 네트워크 전용 세션인지 여부 (외부에서는 보이지 않음)
	Settings.bUsesPresence = true;					// Presence(온라인 상태 표시 관련 기능)를 사용할지 여부
	Settings.bAllowJoinViaPresence = true;			// Presence 기반의 참가(목록 클릭 등)를 허용할지 여부
	Settings.bAllowJoinInProgress = true;			// 게임이 이미 진행 중이여도 참가가 가능한지 여부
	Settings.bShouldAdvertise = true;				// 세션을 온라인 서비스에 공개(리스트에 표시)할지 여부
	Settings.bIsDedicated = false;					// 서버가 Dedicated 서버인지, 플레이어가 호스트하는 Listen 서버인지 여부
	Settings.NumPublicConnections = MaxPlayers;		// 공개적으로 참여 가능한 최대 플레이어 수
	Settings.bUseLobbiesIfAvailable = true;			// 플랫폼이 지원하면 로비 시스템을 우선 사용할지 여부

	SessionInterface->CreateSession(0, NAME_GameSession, Settings);
	
	UE_LOG(LogTemp, Log, TEXT("[SteamSession] [UMTOnlineSessionSubsystem] CreateSession End ================================================="));
}

void UMTOnlineSessionSubsystem::FindSession()
{
	if (SessionInterface.IsValid() == false)
	{
		UE_LOG(LogTemp, Log, TEXT("[SteamSession] SessionInterface is Invalid"));
		return;
	}

	SessionSearch = MakeShareable(new FOnlineSessionSearch());
	SessionSearch->bIsLanQuery = false;
	SessionSearch->MaxSearchResults = 50;

	SessionInterface->FindSessions(0, SessionSearch.ToSharedRef());
}

void UMTOnlineSessionSubsystem::JoinSteamSession(int32 index)
{
	if (SessionInterface.IsValid() == false)
	{
		return;
	}
	if (SessionSearch.IsValid() == false)
	{
		return;
	}
	if (SessionSearch->SearchResults.IsValidIndex(index) == false)
	{
		return;
	}

	bIsHost = false;
	
	const FOnlineSessionSearchResult& Result = SessionSearch->SearchResults[index];
	
	SessionInterface->JoinSession(0, NAME_GameSession, Result);
}

void UMTOnlineSessionSubsystem::DestroySteamSession()
{
	if (SessionInterface.IsValid() == false)
	{
		return;
	}

	SessionInterface->DestroySession(NAME_GameSession);
}

bool UMTOnlineSessionSubsystem::GetResolvedConnectString(FString& OutConnectString)
{
	if (SessionInterface.IsValid() == false)
	{
		return false;
	}
	return SessionInterface->GetResolvedConnectString(NAME_GameSession, OutConnectString);
}

UMTMainLobbyWidget* UMTOnlineSessionSubsystem::GetCurrentLobbyWidget()
{
	if (!GEngine || !GEngine->GameViewport)
	{
		return nullptr;
	}

	TArray<UUserWidget*> Widgets;
	UWidgetBlueprintLibrary::GetAllWidgetsOfClass(GetWorld(), Widgets, UMTMainLobbyWidget::StaticClass(), false);

	if (Widgets.Num() > 0)
	{
		return Cast<UMTMainLobbyWidget>(Widgets[0]);
	}

	return nullptr;
}

void UMTOnlineSessionSubsystem::OnCreateSessionComplete(FName SessionName, bool Success)
{
	UE_LOG(LogTemp, Log, TEXT("[SteamSession] OnCreateSessionComplete: %s, Success = %d"), *SessionName.ToString(), Success);
	// 로비 생성에 실패했으면 반환
	if (Success == false)
	{
		return;
	}

	// 로비 맵을 리슨서버로 이동
	UWorld* World = GetWorld();
	if (!World)
	{
		return;
	}

	// 이미 로비 맵인 경우 ServerTravel 하지 않기
	FString CurrentMap = World->GetMapName();
	if (!CurrentMap.Contains("Lobby"))
	{
		World->ServerTravel(TEXT("/Game/Maps/Lobby?listen"));
	}
	else
	{
		// 이미 로비인 경우 UI만 전환
		if (UMTMainLobbyWidget* LobbyUI = GetCurrentLobbyWidget())
		{
			LobbyUI->ShowLobby();
		}
	}
}

void UMTOnlineSessionSubsystem::OnFindSessionComplete(bool Success)
{
	// 오래된 탐색 결과 비우기
	SessionSearchResults.Empty();
	
	// 세션 찾기 실패 시 반환
	if (Success == false || SessionSearch.IsValid() == false)
	{
		OnSessionsUpdated.Broadcast(0);
		return;
	}
	
	UE_LOG(LogTemp, Log, TEXT("[SteamSession] OnFindSessionComplete, Success = %d"), Success);

	// 검색된 세션 정리 및 저장
	for (const FOnlineSessionSearchResult& Result : SessionSearch->SearchResults)
	{
		SessionSearchResults.Add(Result);

		// UI 또는 Log 출력용 정보
		FString ServerName;
		Result.Session.SessionSettings.Get(FName("MAPNAME"), ServerName);

		UE_LOG(LogTemp, Log, TEXT("[SteamSession] Found Session: %s, Ping: %d ms"), *ServerName, Result.PingInMs);
	}

	// UI 에 SessionSearchResults 넘겨주기
	OnSessionsUpdated.Broadcast(SessionSearchResults.Num());
}

void UMTOnlineSessionSubsystem::OnJoinSessionComplete(FName SessionName, EOnJoinSessionCompleteResult::Type Result)
{
	UE_LOG(LogTemp, Log, TEXT("[SteamSession] OnJoinSessionComplete: %s | Result = %d"), *SessionName.ToString(), (int32)Result);
	
	if (SessionInterface.IsValid() == false)
	{
		return;
	}

	FString ConnectString;
	if (SessionInterface->GetResolvedConnectString(SessionName, ConnectString))
	{
		APlayerController* PlayerController = UGameplayStatics::GetPlayerController(GetWorld(), 0);
		if (PlayerController)
		{
			PlayerController->ClientTravel(ConnectString, TRAVEL_Absolute);
		}
	}

	OnSessionsJoined.Broadcast(Result == EOnJoinSessionCompleteResult::Success);
}

void UMTOnlineSessionSubsystem::OnDestroySessionComplete(FName SessionName, bool Success)
{
	UE_LOG(LogTemp, Log, TEXT("[SteamSession] OnDestroySessionComplete: %s | Success: %d"), *SessionName.ToString(), Success);

	OnSessionsDestoryed.Broadcast(Success);
}

void UMTOnlineSessionSubsystem::BindDelegates()
{
	// 세션 인터페이스가 유효하지 않으면 반환
	if (SessionInterface.IsValid() == false)
	{
		return;
	}

	OnCreateSessionCompleteDelegate = FOnCreateSessionCompleteDelegate::CreateUObject(this, &UMTOnlineSessionSubsystem::OnCreateSessionComplete);
	OnCreateSessionCompleteDelegateHandle = SessionInterface->AddOnCreateSessionCompleteDelegate_Handle(OnCreateSessionCompleteDelegate);

	OnFindSessionsCompleteDelegate = FOnFindSessionsCompleteDelegate::CreateUObject(this, &UMTOnlineSessionSubsystem::OnFindSessionComplete);
	OnFindSessionsCompleteDelegateHandle = SessionInterface->AddOnFindSessionsCompleteDelegate_Handle(OnFindSessionsCompleteDelegate);

	OnJoinSessionCompleteDelegate = FOnJoinSessionCompleteDelegate::CreateUObject(this, &UMTOnlineSessionSubsystem::OnJoinSessionComplete);
	OnJoinSessionCompleteDelegateHandle = SessionInterface->AddOnJoinSessionCompleteDelegate_Handle(OnJoinSessionCompleteDelegate);

	OnDestroySessionCompleteDelegate = FOnDestroySessionCompleteDelegate::CreateUObject(this, &UMTOnlineSessionSubsystem::OnDestroySessionComplete);
	OnDestroySessionCompleteDelegateHandle = SessionInterface->AddOnDestroySessionCompleteDelegate_Handle(OnDestroySessionCompleteDelegate);
}

void UMTOnlineSessionSubsystem::UnbindDelegates()
{
	// 세션 인터페이스가 유효하지 않으면 반환
	if (SessionInterface.IsValid() == false)
	{
		return;
	}

	// 각 델리게이트 핸들이 유효하면 핸들 비워주기
	if (OnCreateSessionCompleteDelegateHandle.IsValid() == true)
	{
		SessionInterface->ClearOnCreateSessionCompleteDelegate_Handle(OnCreateSessionCompleteDelegateHandle);
	}
	if (OnFindSessionsCompleteDelegateHandle.IsValid() == true)
	{
		SessionInterface->ClearOnFindSessionsCompleteDelegate_Handle(OnFindSessionsCompleteDelegateHandle);
	}
	if (OnJoinSessionCompleteDelegateHandle.IsValid() == true)
	{
		SessionInterface->ClearOnJoinSessionCompleteDelegate_Handle(OnJoinSessionCompleteDelegateHandle);
	}
	if (OnDestroySessionCompleteDelegateHandle.IsValid() == true)
	{
		SessionInterface->ClearOnDestroySessionCompleteDelegate_Handle(OnDestroySessionCompleteDelegateHandle);
	}
}
