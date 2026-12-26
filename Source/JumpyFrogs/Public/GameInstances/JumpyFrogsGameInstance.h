// Copyright(c) 2011-2026 Jurij Gantar. All Rights Reserved.

#pragma once

#include "CoreMinimal.h"
#include "Engine/GameInstance.h"
#include "Data/JumpyFrogsConstants.h"
#include "Interfaces/JumpyFrogsGameInstanceInterface.h"
#include "JumpyFrogsGameInstance.generated.h"

/**
 * 
 */

class UJumpyFrogsSaveGame;

UCLASS()
class JUMPYFROGS_API UJumpyFrogsGameInstance : public UGameInstance, public IJumpyFrogsGameInstanceInterface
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

	

	int32 GetCurrentLevel_Implementation() const
	{
		return CurrentLevel;
	}

	void SetCurrentLevel_Implementation(const int32& NewLevel)
	{
		CurrentLevel = NewLevel;
		if (CurrentLevel == JumpyFrogs::MaxLevelClassic+1) { CurrentLevel = JumpyFrogs::MinLevelTeleporters; }
		else if (CurrentLevel == JumpyFrogs::MaxLevelTeleporters + 1) { CurrentLevel = JumpyFrogs::MinLevelsWizards; }
		else if (CurrentLevel == JumpyFrogs::MaxLevelsWizards + 1) { CurrentLevel = JumpyFrogs::MinLevelTeleportedWizards; }
		else if (CurrentLevel > JumpyFrogs::MaxLevels) { CurrentLevel = JumpyFrogs::MaxLevels; }
	}

	EGameLanguage GetLanguage_Implementation() const
	{
		return Language;
	}
	void SetLanguage_Implementation(const EGameLanguage NewLanguage)
	{
		Language = NewLanguage;
	}
	bool IsLanguageChinese_Implementation() const
	{
		return (Language == EGameLanguage::ChineseSimplified || Language == EGameLanguage::ChineseTraditional);
	}

	bool GetIsSoundOn_Implementation() const;
	
	void SetIsSoundOn_Implementation(const bool bIsSoundOnNew);
	
	/*void SetGameDataLoaded()
	{
		bGameDataLoaded = true;
	}*/

	//const TArray<bool>& GetAchievementsArray() const
	//{
	//	return CurrentSaveGame->AchievementsArray;
	//}

	//void SetAchievementsArray(const TArray<bool>& NewAchievementsArray)
	//{
	//	CurrentSaveGame->AchievementsArray = NewAchievementsArray;
	//}
	void SetLevelHighScore_Implementation(const int32 NewHighScoreArray);
	
	/*
	const int32 GetSaveCount() const
	{
		return CurrentSaveGame->SaveCount;
	}
	void SetSaveCount_Implementation(const int32 NewSaveCount)
	{
		CurrentSaveGame->SaveCount = NewSaveCount;
	}*/

	/*const FDateTime& GetLastSaveTime() const
	{
		return LastSaveTime;
	}
	void SetLastSaveTime(const FDateTime NewSaveTime)
	{
		LastSaveTime = NewSaveTime;
	}*/

#pragma region DataTablesFunctions
	
	void EmptyInterestingFacts_Implementation()
	{
		InterestingFacts.Empty();
	}

	FString GetInterestingFact_Implementation(int32& FactIndex)
	{		
		if (InterestingFacts.IsEmpty())
		{
			LoadInterestingFacts();
			static const FString EmptyString;
			if (InterestingFacts.IsEmpty())
			{
				FactIndex = INDEX_NONE;
				return EmptyString;
			}
			
		}
		FactIndex = FMath::Clamp(FactIndex, 0, InterestingFacts.Num() - 1);
		return InterestingFacts[FactIndex];
		//check(!InterestingFacts.IsEmpty());
		//FactIndex = FMath::Clamp(FactIndex, 0, InterestingFacts.Num() - 1);
		//check(InterestingFacts.IsValidIndex(FactIndex));
		//return InterestingFacts[FactIndex];

		//FactIndex = FMath::Clamp(FactIndex, 0, InterestingFacts.Num()-1);
		//check(InterestingFacts.IsValidIndex(FactIndex));
		//return InterestingFacts[FactIndex];
	}
	const int32 GetInterestingFactsNum_Implementation() const
	{
		return InterestingFacts.Num();
	}
	
	const FString GetScreenText_Implementation(int32 TextIndex) const
	{
		static const FString EmptyString;
		if (ScreenTexts.IsEmpty())
		{
			TextIndex = INDEX_NONE;
			return EmptyString;
		}
		TextIndex = FMath::Clamp(TextIndex, 0, ScreenTexts.Num() - 1);
		return ScreenTexts[TextIndex];
	}
	const FString& GetAchievmentText(int32 TextIndex) const
	{
		static const FString EmptyString;
		if (AchievementTexts.IsEmpty())
		{
			TextIndex = INDEX_NONE;
			return EmptyString;
		}
		TextIndex = FMath::Clamp(TextIndex, 0, AchievementTexts.Num() - 1);
		return AchievementTexts[TextIndex];
	}
	/*const FIntPoint GetStarLimits(int32 Highscore) const
	{
		static const FString EmptyString;
		if (AchievementTexts.IsEmpty())
		{
			TextIndex = INDEX_NONE;
			return EmptyString;
		}
		TextIndex = FMath::Clamp(TextIndex, 0, AchievementTexts.Num() - 1);
		return AchievementTexts[TextIndex];
	}*/
	

	int32 GetTwoStarLimit_Implementation(int32 Level) const
	{
		if (TwoStarLimits.IsEmpty())
		{			
			return 0;
		}
		return TwoStarLimits[Level];
	}
	int32 GetThreeStarLimit_Implementation(int32 Level) const
	{
		if (ThreeStarLimits.IsEmpty())
		{
			return 0;
		}
		return ThreeStarLimits[Level];
	}
#pragma endregion DataTablesFunctions
	

private:

	//UPROPERTY()
	//UJumpyFrogsSaveGame* CurrentSaveGame;
	TObjectPtr<UJumpyFrogsSaveGame> CurrentSaveGame;

	UFUNCTION()
	bool LoadSavedData_Implementation();
	UFUNCTION()
	void SavePlayerData();

	bool bGameDataLoaded = false;

#pragma region InterfaceFunctions

	/*void UpdateGameInstanceFromSave_Implementation(
		const bool bIsSoundOnNew,
		const EGameLanguage NewLanguage,
		const TArray<bool>& NewAchievementsArray,
		const TArray<bool>& NewUnlockedArray,
		const TArray<int32>& NewHighScoreArray,
		const int32 NewSaveCount,
		const FDateTime NewLastSaveTime)
	{
		bIsSoundOn = bIsSoundOnNew;
		Language = NewLanguage;
		AchievementsArray = NewAchievementsArray;
		UnlockedArray = NewUnlockedArray;
		HighScoreArray = NewHighScoreArray;
		SaveCount = NewSaveCount;
		LastSaveTime = NewLastSaveTime;
		bGameDataLoaded = true;
	}*/

	bool IsLevelUnlocked_Implementation(const int32 Level) const;

	void SetLevelUnlocked_Implementation(const int32 Level);

	int32 GetLevelHighScore_Implementation(const int32 Level) const;

	void LoadStarLimits();
	void LoadInterestingFacts();

	void LoadScreenTexts();
	void LoadTextsAtStart();
	void LoadRatingLimits();
	//void LoadScrOff();

#pragma endregion InterfaceFunctions

#pragma region DataTables
	TArray <FString> InterestingFacts;
	TArray<FString> ScreenTexts;
	TArray<FString> AchievementTexts;

	TArray <int32> TwoStarLimits;
	TArray <int32> ThreeStarLimits;

	UDataTable* RatingStarsDT;
	UDataTable* LibDataTable;
	UDataTable* LibDataTableSlovenian;
	UDataTable* LibDataTableChinese;
	UDataTable* LibDataTableTrChinese;
	UDataTable* ScreenTextDataTable;
	UDataTable* AchDT;
#pragma endregion DataTables
	

	
	//UPROPERTY()
	EGameLanguage Language = EGameLanguage::USEnglish;

	

	//uint8 Language = 0;
	//bool bIsSoundOn = true;
	int32 CurrentLevel = 1;

	/*UPROPERTY()
	bool bIsSoundOn = true;*/
	//UPROPERTY()
	//uint8 Language = 0;
	/*UPROPERTY()
	TArray<bool> AchievementsArray;
	UPROPERTY()
	TArray<bool> UnlockedArray;
	UPROPERTY()
	TArray<int32> HighScoreArray;*/
	

	//UPROPERTY()
	//int32 SaveCount = 0;

	//UPROPERTY()
	//FDateTime LastSaveTime;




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
