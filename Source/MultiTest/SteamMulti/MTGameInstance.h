// Fill out your copyright notice in the Description page of Project Settings.

#pragma once

#include "CoreMinimal.h"
#include "Engine/GameInstance.h"
#include "MTGameInstance.generated.h"

/**
 * 
 */
UCLASS()
class MULTITEST_API UMTGameInstance : public UGameInstance
{
	GENERATED_BODY()

public:
	virtual void Init() override;
	virtual void Shutdown() override;

	UFUNCTION(BlueprintCallable, Category= "Steam|Session")
	class UMTOnlineSessionSubsystem* GetOnlineSessionSubsystem();
};
