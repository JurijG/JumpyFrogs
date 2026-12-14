// Copyright(c) 2011-2026 Jurij Gantar. All Rights Reserved.

#pragma once

#include "CoreMinimal.h"
#include "GameFramework/SaveGame.h"
#include "JumpyFrogsSaveGame.generated.h"

/**
 * 
 */
UCLASS()
class JUMPYFROGS_API UJumpyFrogsSaveGame : public USaveGame
{
	GENERATED_BODY()

public:

    UPROPERTY()
    bool bSoundOn = true;

    UPROPERTY()
    uint8 Language = 0;

    UPROPERTY()
    TArray<bool> AchievementsArray;

    UPROPERTY()
    TArray<bool> UnlockedArray;

    UPROPERTY()
    TArray<int32> HighScoreArray;
};
