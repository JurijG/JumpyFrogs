// Fill out your copyright notice in the Description page of Project Settings.

#pragma once

#include "CoreMinimal.h"
#include "GameFramework/GameModeBase.h"
//#include "Engine/DataTable.h"
#include "JumpyFrogsGameMode.generated.h"

/**
 * 
 */




UCLASS(Abstract)
class JUMPYFROGS_API AJumpyFrogsGameMode : public AGameModeBase
{
	GENERATED_BODY()

public:
	AJumpyFrogsGameMode();
	
protected:
	 
	virtual void BeginPlay() override;
	virtual void EndPlay(const EEndPlayReason::Type EndPlayReason) override;

#pragma region DeviceEvents
	UPROPERTY()
	class UApplicationLifecycleComponent* Lifecycle;
	UFUNCTION(Category = "Jumpy Frogs")
	void EnterBackground();
	UFUNCTION(Category = "Jumpy Frogs")
	void EnterForeground();
#pragma endregion




};

