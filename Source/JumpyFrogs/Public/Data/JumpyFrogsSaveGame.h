// Copyright(c) 2011-2026 Jurij Gantar. All Rights Reserved.

#pragma once

#include "CoreMinimal.h"
#include "GameFramework/SaveGame.h"
#include "Data/GameplayEnums.h"
#include "JumpyFrogsSaveGame.generated.h"

/**
 * 
 */
UCLASS()
class JUMPYFROGS_API UJumpyFrogsSaveGame : public USaveGame
{
	GENERATED_BODY()

public:

    UPROPERTY(SaveGame)
    bool bSoundOn = true;

    UPROPERTY(SaveGame)
    EGameLanguage Language = EGameLanguage::USEnglish;

    UPROPERTY(SaveGame)
    TArray<bool> AchievementsArray;

    UPROPERTY(SaveGame)
    TArray<bool> UnlockedArray;

    UPROPERTY(SaveGame)
    TArray<int32> HighScoreArray;
    
    UPROPERTY(SaveGame)
    int32 SaveVersion = 1;

    UPROPERTY(SaveGame)
    int32 SaveCount = 0;

    UPROPERTY(SaveGame)
    FDateTime LastSaveTime;
};
