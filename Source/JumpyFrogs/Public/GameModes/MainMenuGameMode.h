// Copyright(c) 2011-2026 Jurij Gantar. All Rights Reserved.

#pragma once

#include "CoreMinimal.h"
#include "GameFramework/GameMode.h"
#include "Interfaces/MenuGameModeInterface.h"
#include "MainMenuGameMode.generated.h"

/**
 * 
 */


class UJumpyFrogsSaveGame;
UCLASS()
class JUMPYFROGS_API AMainMenuGameMode : public AGameModeBase, public IMenuGameModeInterface
{
	GENERATED_BODY()
	
	AMainMenuGameMode();
protected:
	virtual void BeginPlay() override;
	UFUNCTION()
	bool LoadPlayerData();
	UFUNCTION()
	void SavePlayerData();
	

	UPROPERTY()
	TObjectPtr<UJumpyFrogsSaveGame> CurrentSaveGame;

private:
	void LoadMap();
	void LoadLevel_Implementation();
};
