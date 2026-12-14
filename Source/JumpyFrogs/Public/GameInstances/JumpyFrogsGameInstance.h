// Copyright(c) 2011-2026 Jurij Gantar. All Rights Reserved.

#pragma once

#include "CoreMinimal.h"
#include "Engine/GameInstance.h"
#include "JumpyFrogsGameInstance.generated.h"

/**
 * 
 */
UCLASS()
class JUMPYFROGS_API UJumpyFrogsGameInstance : public UGameInstance
{
	GENERATED_BODY()
public:


	UJumpyFrogsGameInstance(const FObjectInitializer& ObjectInitializer);

	//bTransitionCam = false;
	//LevelNumber = 1;
	//bIsCamHome = true;
	//Distancee = 512.0f;
	//FlowerColors = {};
	//bDrawHudIcons = false;
	//bStartMenu = true;
	//bTransitionHitBox = false;
	//FlagUVPos = FVector2D(0.0f, 0.0f);
	//IsAiActive = false;
	
	//IsSaveProgressOn = true;
	//bShouldSetFrogMats = true;
	////FrogColors = {};
	////bFadeIn = true;

	//AudioStartTime = 0.0f;

	

	int32 GetCurrentLevel() const
	{
		return CurrentLevel;
	}
	void SetCurrentLevel(const int32 NewLevel)
	{
		CurrentLevel = NewLevel;
		if (CurrentLevel == 33) { CurrentLevel = 101; }
		else if (CurrentLevel == 141) { CurrentLevel = 201; }
		else if (CurrentLevel == 229) { CurrentLevel = 301; }
		else if (CurrentLevel == 321) { CurrentLevel = 320; }
		
	}

	uint8 GetLanguage() const
	{
		return Language;
	}
	void SetLanguage(const uint8 NewLanguage)
	{
		Language = NewLanguage;
	}

	bool GetIsSoundOn() const
	{
		return bIsSoundOn;
	}
	void SetIsSoundOn(const bool bIsSoundOnNew)
	{
		bIsSoundOn = bIsSoundOnNew;
	}
	
	//bool bFirstMapLoad = true;
	bool IsGameDataLoaded() const
	{
		return bGameDataLoaded;
	}
	void SetGameDataLoaded()
	{
		bGameDataLoaded = true;
	}

	const TArray<bool>& GetAchievementsArray() const
	{
		return AchievementsArray;
	}

	void SetAchievementsArray(const TArray<bool>& NewAchievementsArray)
	{
		AchievementsArray = NewAchievementsArray;
	}


	const TArray<bool>& GetUnlockedArray() const
	{
		return UnlockedArray;
	}

	void SetUnlockedArray(const TArray<bool>& NewUnlockedArray)
	{
		UnlockedArray = NewUnlockedArray;
	}


	const TArray<int32>& GetHighScoreArray() const
	{
		return HighScoreArray;
	}

	void SetHighScoreArray(const TArray<int32>& NewHighScoreArray)
	{
		HighScoreArray = NewHighScoreArray;
	}


private:
	bool bGameDataLoaded = false;

	//uint8 Language = 0;
	//bool bIsSoundOn = true;
	int32 CurrentLevel = 1;

	UPROPERTY()
	bool bIsSoundOn = true;
	UPROPERTY()
	uint8 Language = 0;
	UPROPERTY()
	TArray<bool> AchievementsArray;
	UPROPERTY()
	TArray<bool> UnlockedArray;
	UPROPERTY()
	TArray<int32> HighScoreArray;
	

	//Hud variables_:
	//bool IsSaveProgressOn;
	//bool bDrawHudIcons = false;
	//bool bStartMenu;
	//bool bTransitionHitBox;

	//bool bFadeIn;
	//bool bTransitionCam;
	//float AudioStartTime;
	//bool bShouldSetFrogMats;
	//TArray<int32> FrogColors;
	//TArray<int32> FlowerColors;

	
	////FString Language;
	//int32 SelLang = 1;
	//FVector2D FlagUVPos;
};
