// Copyright(c) 2011-2026 Jurij Gantar. All Rights Reserved.

#pragma once

#include "CoreMinimal.h"
#include "JumpyFrogsGameMode.h"
#include "Interfaces/GameplayGameModeInterface.h"
#include "GameplayGameMode.generated.h"

/**
 * 
 */

 //class UAnimMontage;
class ACameraManager;
class AFrog;
class AEmptySlot;
class UDataTable;
//class UJumpyFrogsSaveGame;
//class FVector2D;

UCLASS()
class JUMPYFROGS_API AGameplayGameMode : public AJumpyFrogsGameMode, public IGameplayGameModeInterface
{
	GENERATED_BODY()

//public:
	AGameplayGameMode();

protected:
	
	//UFUNCTION()
	//void SavePlayerData();

	/*UPROPERTY()
	TObjectPtr<UJumpyFrogsSaveGame> CurrentSaveGame;*/


	TWeakObjectPtr<UObject> NiagaraSpawnerWPtr;
	// Store a reference to the Audio Player in GameModeBase
	TWeakObjectPtr<UObject> AudioPlayerWPtr;

	//bool bNewLevUnlocked; //TODO: maybe move this to HUD?
	//bool bBlockClicks;    //TODO: maybe move this to HUD?
	//bool bAchievementUnlocked;    //TODO: maybe move this to HUD?
	//int32 AchIndex;    //TODO: maybe move this to HUD?

	//FVector PlayerLocation = FVector::ZeroVector;

	//bool IsNewAch = false;
	//bool IsNewTip = false;
	//bool SaveProgress = false;
	//bool bNewModeUnlocked = false;

#pragma region DrawHUD
	int32 Score;
	/*int32 HighScore;
	int32 MaxScoreTime;
	TArray <int32> HighScoreArray;
	TArray <float> TimeLimitsArray;
	int32 TimeBonus;*/

#pragma endregion

	//int32 CurrentLevel = 10; //  100 -> TESTLEVEL;

	// Called when the game starts or when spawned
	virtual void BeginPlay() override;

#pragma region GameData

	//TArray<bool> AchievementsArray;
	//TArray <bool> UnlockedArray;


	uint8 Language; //TODO: rename 	int32 NumGemsCollected to something meaningfull..renamed to Language

	void ResetGameData();
	

	void SetAudioPlayerWPtr();

	void SetNiagaraSpawnerWPtr();

	//void SaveVarsAndLoadMap();

	//void SaveLoadData(FArchive& Ar, bool& bSoundOn, uint8& SaveDataInt32, TArray<bool>& SaveDataAchievementsArray, TArray<bool>& SaveDataUnlockedArray, TArray<int32>& SaveDataHighScoreArray);

	//bool SaveGameDataToFile();//const FString& FullFilePath); //, FBufferArchive& ToBinary);

	//bool LoadGameDataFromFile(const FString& FullFilePath, bool& bSoundOn, uint8& SaveDataInt32, TArray<bool>& SaveDataAchievementsArray, TArray<bool>& SaveDataUnlockedArray, TArray<int32>& SaveDataHighScoreArray);


	//void SaveGame();
	//void SaveGameQuick();
	//void SaveLanguage();
	//void ChkAchGlobal();


#pragma endregion


public:
#pragma region Camera

	//UPROPERTY(VisibleAnywhere, BlueprintReadOnly, Category = Gameplay)
	//ACameraManager* CamDirector;
	//UPROPERTY(VisibleAnywhere, BlueprintReadWrite, Category = JumpyFrogs)
	/*bool bIsCameraHome;
	FVector CamLoc;
	float  Distance;*/

#pragma endregion

	private:
		//void LoadMap();
		void LoadMap_Implementation();

		//void SpawnFrogsShort();
//void FirstSave();
		int32 FrogsRemaining = 0;
		TArray <AActor*> FrogsArray;
		TArray <AActor*> SlotsArray;
		TArray <AActor*> TeleportersArray;
		//TArray <AEmptySlot*> TheSlotsArray;

#pragma region DataTableVars
	//UDataTable* AiLevelsDT;
		UDataTable* TelAndBombsDT;
		UDataTable* SpawnLevelsDT;

#pragma endregion

#pragma region SpawningLevels

		void AddFrog(FVector2D Pos);
		void AddWizardFrog(FVector2D Pos);
		void AddSlot(FVector2D Pos);

		void LoadMainMenu_Implementation() override;
		int32 GetScore_Implementation() const override;
		/*TArray<bool> GetUnlockedArray_Implementation() const override;
		TArray<int32> GetHighScoreArray_Implementation() const override;

		bool GetBlockClicks_Implementation() const override;
		bool GetAchievementUnlocked_Implementation() const override;
		bool GetNewLevUnlocked_Implementation() const override;
		int32 GetAchIndex_Implementation() const override;*/

		bool IsMoveValidCheck_Implementation(const FVector Location);
		void RemoveFrogAddSlot_Implementation(const FVector NewFrogLoc, const  FVector MiddleLoc);

		//void TeleportTheFrog(AActor* FrogToMove);
		void TeleportTheFrog(AActor* FrogToMove, FVector MoveToLoc);
		void FinishTeleport(AActor* FrogToMove);//, AActor* FrogShadow);
		//bool ShouldTeleport_Implementation(FVector FrogLoc);
		void FrogJumpingEnded_Implementation(AActor* FrogInAction, FVector PrevLoc);
		void SetupSplashEffect_Implementation(FVector SplashLoc);
		void SpawnWaterSplash(FVector SplashLoc);
		void ContinueGame();

		void CastWizardFrogSpell_Implementation(AActor* WizardFrog);

		void SpawnWaterSpell(AActor* FrogWizard);//, FVector MoveToLoc);
		void FrogsTeleportOut_Implementation(AActor* FrogWizard);//, FVector MoveToLoc);

		TArray<AActor*> GetFrogsInRadius(const FVector& Center, float Radius);

		//void LoadNextLevel_Implementation();

		void DisableInput_Implementation(const bool bDisabled);
		void RemoveFrogsAndAddSlots_Implementation(FVector SelectedFrogLoc, TArray<FVector>& InMarkedSlots);
		void SpawnFrogsAndProps();


#pragma endregion

};
