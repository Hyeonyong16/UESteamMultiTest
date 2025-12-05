// Fill out your copyright notice in the Description page of Project Settings.

#pragma once

#include "CoreMinimal.h"
#include "Subsystems/GameInstanceSubsystem.h"

#include "OnlineSubsystem.h"
#include "OnlineSessionSettings.h"
#include "Interfaces/OnlineSessionInterface.h"

#include "MTOnlineSessionSubsystem.generated.h"

/**
 * 
 */

DECLARE_DYNAMIC_MULTICAST_DELEGATE_OneParam(FOnSessionUpdated, int32, NumResults);

DECLARE_DYNAMIC_MULTICAST_DELEGATE_OneParam(FOnSessionJoined, bool, bSuccess);

DECLARE_DYNAMIC_MULTICAST_DELEGATE_OneParam(FOnSessionDestoryed, bool, bSuccess);


UCLASS()
class MULTITEST_API UMTOnlineSessionSubsystem : public UGameInstanceSubsystem
{
	GENERATED_BODY()

public:
	void Initialize(FSubsystemCollectionBase& Collection) override;
	void Deinitialize() override;

	UFUNCTION(BlueprintCallable, Category="Steam|Session")
	void CreateSession(int32 MaxPlayers);

	UFUNCTION(BlueprintCallable, Category="Steam|Session")
	void FindSession();

	// FOnlineSessionSearchResult 는 리플렉션이 지원되지 않음
	// UFunction 에 인자로 들어가면 UnrealHeaderTool이 인식하지 못해 오류 발생
	UFUNCTION(BlueprintCallable, Category="Steam|Session")
	void JoinSteamSession(int32 index);

	UFUNCTION(BlueprintCallable, Category="Steam|Session")
	void DestroySteamSession();

	// Connect String 을 얻는걸 도와줄 함수
	bool GetResolvedConnectString(FString& OutConnectString);

	// UI 이벤트
	UPROPERTY(BlueprintAssignable)
	FOnSessionUpdated OnSessionsUpdated;

	UPROPERTY(BlueprintAssignable)
	FOnSessionJoined OnSessionsJoined;

	UPROPERTY(BlueprintAssignable)
	FOnSessionDestoryed OnSessionsDestoryed;


	TArray<FOnlineSessionSearchResult> SessionSearchResults;
	
	bool IsHost() const { return bIsHost; }

	class UMTMainLobbyWidget* GetCurrentLobbyWidget();

private:
	// 온라인 서브시스템 인터페이스
	IOnlineSubsystem* OnlineSubsystem = nullptr;
	IOnlineSessionPtr SessionInterface;

	// 세션 검색 결과
	TSharedPtr<FOnlineSessionSearch> SessionSearch;

	// 현재 Host 여부
	bool bIsHost = false;

	// 세션 관련 델리게이트
	FOnCreateSessionCompleteDelegate OnCreateSessionCompleteDelegate;
	FDelegateHandle OnCreateSessionCompleteDelegateHandle;

	FOnFindSessionsCompleteDelegate OnFindSessionsCompleteDelegate;
	FDelegateHandle OnFindSessionsCompleteDelegateHandle;

	FOnJoinSessionCompleteDelegate OnJoinSessionCompleteDelegate;
	FDelegateHandle OnJoinSessionCompleteDelegateHandle;

	FOnDestroySessionCompleteDelegate OnDestroySessionCompleteDelegate;
	FDelegateHandle OnDestroySessionCompleteDelegateHandle;

	// 델리게이트 콜백 함수들
	void OnCreateSessionComplete(FName SessionName, bool Success);
	void OnFindSessionComplete(bool Success);
	void OnJoinSessionComplete(FName SessionName, EOnJoinSessionCompleteResult::Type Result);
	void OnDestroySessionComplete(FName SessionName, bool Success);

	// 바인딩 함수
	void BindDelegates();
	void UnbindDelegates();
};
