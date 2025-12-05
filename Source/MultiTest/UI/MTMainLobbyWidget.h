// Fill out your copyright notice in the Description page of Project Settings.

#pragma once

#include "CoreMinimal.h"
#include "Blueprint/UserWidget.h"
#include "SteamMulti/MTOnlineSessionSubsystem.h"
#include "MTMainLobbyWidget.generated.h"

class UTextBlock;
class USessionRowWidget;
class UPlayerRowWidget;
class UButton;
class UScrollBox;
/**
 * 
 */
UCLASS()
class MULTITEST_API UMTMainLobbyWidget : public UUserWidget
{
	GENERATED_BODY()

protected:
	virtual void NativeConstruct() override;

	// 패널 ==============================================
	UPROPERTY(meta = (BindWidget))
	TObjectPtr<UWidget> Panel_Browser;

	UPROPERTY(meta = (BindWidget))
	TObjectPtr<UWidget> Panel_Lobby;

	// 브라우저 ===========================================
	UPROPERTY(meta = (BindWidget))
	TObjectPtr<UScrollBox> ScrollBox_SessionList;

	UPROPERTY(meta = (BindWidget))
	TObjectPtr<UButton> Button_Refresh;

	UPROPERTY(meta = (BindWidget))
	TObjectPtr<UButton> Button_CreateSession;

	UPROPERTY(meta = (BindWidget))
	TObjectPtr<UButton> Button_Exit;

	// 로비 ==============================================
	UPROPERTY(meta = (BindWidget))
	TObjectPtr<UScrollBox> ScrollBox_PlayerList;

	UPROPERTY(meta = (BindWidget))
	TObjectPtr<UTextBlock> Text_RoomName;

	UPROPERTY(meta = (BindWidget))
	TObjectPtr<UTextBlock> Text_PlayerCount;

	UPROPERTY(meta = (BindWidget))
	TObjectPtr<UTextBlock> Text_Ping;

	UPROPERTY(meta = (BindWidget))
	TObjectPtr<UButton> Button_StartGame;

	UPROPERTY(meta = (BindWidget))
	TObjectPtr<UButton> Button_Ready;

	UPROPERTY(meta = (BindWidget))
	TObjectPtr<UButton> Button_Leave;

	// 스크롤 박스에 들어갈 위젯 클래스
	UPROPERTY(EditAnywhere, Category = "Lobby")
	TSubclassOf<USessionRowWidget> SessionRowClass;

	UPROPERTY(EditAnywhere, Category = "Lobby")
	TSubclassOf<UPlayerRowWidget> PlayerRowClass;
	
	
private:
	UFUNCTION()
	void OnRefreshClicked();

	UFUNCTION()
	void OnCreateSessionClicked();

	UFUNCTION()
	void OnExitClicked();

	UFUNCTION()
	void OnLeaveClicked();

	UFUNCTION()
	void OnStartGameClicked();

	UFUNCTION()
	void OnReadyClicked();

	//Subsystem 이벤트 바인딩용
	UFUNCTION()
	void HandleSessionUpdated(int32 NumResults);

	UFUNCTION()
	void HandleSessionJoined(bool Success);

	UFUNCTION()
	void HandleSessionDestroyed(bool Success);


	void RefreshSessionList();
	void RefreshPlayerList();
	void UpdateLobbyInfo();

	UPROPERTY()
	TObjectPtr<UMTOnlineSessionSubsystem> SessionSubsystem;

	
public:
	void ShowBrowser();
	void ShowLobby();
};
