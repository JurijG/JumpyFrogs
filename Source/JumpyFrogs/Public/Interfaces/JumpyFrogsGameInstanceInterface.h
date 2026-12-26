// Copyright(c) 2011-2026 Jurij Gantar. All Rights Reserved.

#pragma once

#include "CoreMinimal.h"
#include "UObject/Interface.h"
#include "Data/GameplayEnums.h"
#include "JumpyFrogsGameInstanceInterface.generated.h"

// This class does not need to be modified.
UINTERFACE(MinimalAPI)
class UJumpyFrogsGameInstanceInterface : public UInterface
{
	GENERATED_BODY()
};

/**
 * 
 */
class JUMPYFROGS_API IJumpyFrogsGameInstanceInterface
{
	GENERATED_BODY()

	// Add interface functions to this class. This is the class that will be inherited to implement this interface.
public:
	UFUNCTION(BlueprintNativeEvent)
	void SetCurrentLevel(const int32& NewLevel);

	/*UFUNCTION(BlueprintNativeEvent)
	void NextLevel(const int32& NewLevel);*/

	UFUNCTION(BlueprintNativeEvent)
	void SetLanguage(const EGameLanguage NewLanguage);

	UFUNCTION(BlueprintNativeEvent)
	EGameLanguage GetLanguage() const;

	UFUNCTION(BlueprintNativeEvent)
	int32 GetCurrentLevel() const;

	
	UFUNCTION(BlueprintNativeEvent)
	bool GetIsSoundOn() const;

	UFUNCTION(BlueprintNativeEvent)
	void SetLevelHighScore(const int32 NewHighScoreArray);

	UFUNCTION(BlueprintNativeEvent)
	bool LoadSavedData();


	/*UFUNCTION(BlueprintNativeEvent)
	void SetSaveCount(const int32 NewSaveCount);*/

	/*UFUNCTION(BlueprintNativeEvent)
	void UpdateGameInstanceFromSave(
		const bool bIsSoundOnNew,
		const EGameLanguage NewLanguage,
		const TArray<bool>& NewAchievementsArray,
		const TArray<bool>& NewUnlockedArray,
		const TArray<int32>& NewHighScoreArray,
		const int32 NewSaveCount,
		const FDateTime NewLastSaveTime);*/

	UFUNCTION(BlueprintNativeEvent)
	void SetIsSoundOn(const bool bIsSoundOnNew);

	UFUNCTION(BlueprintNativeEvent)
	bool IsLanguageChinese() const;

	UFUNCTION(BlueprintNativeEvent)
	bool IsLevelUnlocked(const int32 Level) const;

	UFUNCTION(BlueprintNativeEvent)
	void SetLevelUnlocked(const int32 Level);
		
	UFUNCTION(BlueprintNativeEvent)
	int32 GetTwoStarLimit(const int32 Level) const;

	UFUNCTION(BlueprintNativeEvent)
	int32 GetThreeStarLimit(const int32 Level) const;
	
	UFUNCTION(BlueprintNativeEvent)
	int32 GetLevelHighScore(const int32 Level) const;
		
	UFUNCTION(BlueprintNativeEvent)
	const FString GetScreenText(int32 TextIndex) const;

	UFUNCTION(BlueprintNativeEvent)
	const int32 GetInterestingFactsNum() const;

	UFUNCTION(BlueprintNativeEvent)
	FString GetInterestingFact(int32& FactIndex);

	UFUNCTION(BlueprintNativeEvent)
	void EmptyInterestingFacts();
		
};
