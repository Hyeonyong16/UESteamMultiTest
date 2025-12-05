// Fill out your copyright notice in the Description page of Project Settings.

#pragma once

#include "CoreMinimal.h"
#include "OnlineSessionSettings.h"
#include "Blueprint/UserWidget.h"
#include "SteamMulti/MTOnlineSessionSubsystem.h"
#include "SessionRowWidget.generated.h"

class UButton;
class UTextBlock;
/**
 * 
 */
UCLASS()
class MULTITEST_API USessionRowWidget : public UUserWidget
{
	GENERATED_BODY()

protected:
	virtual void NativeConstruct() override;

	UPROPERTY(meta = (BindWidget))
	TObjectPtr<UTextBlock> Text_ServerName;

	UPROPERTY(meta = (BindWidget))
	TObjectPtr<UTextBlock> Text_Ping;

	UPROPERTY(meta = (BindWidget))
	TObjectPtr<UButton> Button_Join;

private:
	FOnlineSessionSearchResult CachedResult;
	int32 Index = INDEX_NONE;

	UPROPERTY()
	TObjectPtr<UMTOnlineSessionSubsystem> SessionSubsystem;

	UFUNCTION()
	void OnJoinClicked();

public:
	void Init(const FOnlineSessionSearchResult& InResult, int32 InIndex, UMTOnlineSessionSubsystem* InSubSystem);
};
