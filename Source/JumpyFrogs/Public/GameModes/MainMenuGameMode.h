// Copyright(c) 2011-2026 Jurij Gantar. All Rights Reserved.

#pragma once

#include "CoreMinimal.h"
#include "JumpyFrogsGameMode.h"
#include "Interfaces/MenuGameModeInterface.h"
#include "MainMenuGameMode.generated.h"

/**
 * 
 */

//class UJumpyFrogsSaveGame;
UCLASS()
class JUMPYFROGS_API AMainMenuGameMode : public AJumpyFrogsGameMode, public IMenuGameModeInterface
{
	GENERATED_BODY()
	
	AMainMenuGameMode();
protected:
	virtual void BeginPlay() override;
	
	/*UPROPERTY()
	TObjectPtr<UJumpyFrogsSaveGame> CurrentSaveGame;*/

private:
	
	void LoadMap_Implementation();
	//void LoadMap();
};
