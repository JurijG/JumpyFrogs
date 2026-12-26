// Copyright(c) 2011-2026 Jurij Gantar. All Rights Reserved.

#include "GameInstances/JumpyFrogsGameInstance.h"
#include "SharedData.h"
#include "Data/JumpyFrogsSaveGame.h"
#include "Kismet/GameplayStatics.h"

UJumpyFrogsGameInstance::UJumpyFrogsGameInstance(const FObjectInitializer& ObjectInitializer)
	: Super(ObjectInitializer)
{


	struct FConstructorStatics
	{
		//ConstructorHelpers::FObjectFinder<UTexture2D> MainMenuTexture_Obj;
		// --- DataTables ---
		ConstructorHelpers::FObjectFinder<UDataTable> RatingStarsDT_Obj;
		ConstructorHelpers::FObjectFinder<UDataTable> LibDataTable_Obj;
		ConstructorHelpers::FObjectFinder<UDataTable> LibDataTableSlovenian_Obj;
		ConstructorHelpers::FObjectFinder<UDataTable> LibDataTableChinese_Obj;
		ConstructorHelpers::FObjectFinder<UDataTable> LibDataTableTrChinese_Obj;
		ConstructorHelpers::FObjectFinder<UDataTable> ScreenTextDataTable_Obj;
		ConstructorHelpers::FObjectFinder<UDataTable> AchDT_Obj;

		//// --- Fonts ---
		//ConstructorHelpers::FObjectFinder<UFont> JFont_Obj;
		//ConstructorHelpers::FObjectFinder<UFont> ChineseFont_Obj;

		// --- Textures ---

		//ConstructorHelpers::FObjectFinder<UTexture2D> Achievements_Obj;
		//ConstructorHelpers::FObjectFinder<UTexture2D> Stars_Obj;
		////ConstructorHelpers::FObjectFinder<UTexture2D> ScreenShot_Obj;
		//ConstructorHelpers::FObjectFinder<UTexture2D> ChinaLangSel_Obj;
		//ConstructorHelpers::FObjectFinder<UTexture2D> CreditsText_Obj;
		//ConstructorHelpers::FObjectFinder<UTexture2D> HUDbuttons1_Obj;
		//ConstructorHelpers::FObjectFinder<UTexture2D> HUDbuttons1b_Obj;
		//ConstructorHelpers::FObjectFinder<UTexture2D> HUDbuttons2_Obj;
		//ConstructorHelpers::FObjectFinder<UTexture2D> HUDbuttonsBuy_Obj;
		//ConstructorHelpers::FObjectFinder<UTexture2D> Arrows_Obj;
		//ConstructorHelpers::FObjectFinder<UTexture2D> GreenLayer_Obj;
		//ConstructorHelpers::FObjectFinder<UTexture2D> WideButton_Obj;
		//ConstructorHelpers::FObjectFinder<UTexture2D> LevelSelectFrontMenu_Obj;
		//ConstructorHelpers::FObjectFinder<UTexture2D> LockTexture_Obj;
		//ConstructorHelpers::FObjectFinder<UTexture2D> PlayLevelMenu_1_Obj;
		//ConstructorHelpers::FObjectFinder<UTexture2D> PlayLevelMenu_2_Obj;
		//ConstructorHelpers::FObjectFinder<UTexture2D> PlayLevelMenu_3_Obj;
		//ConstructorHelpers::FObjectFinder<UTexture2D> PlayLevelMenu_4_Obj;

		//ConstructorHelpers::FObjectFinder<UTexture2D> Flags_Obj;
		//ConstructorHelpers::FObjectFinder<UTexture2D> ButtonColors_Obj;


		FConstructorStatics()
			: RatingStarsDT_Obj(TEXT("/Game/DataTables/RatingStarsDT"))
			, LibDataTable_Obj(TEXT("/Game/DataTables/LibraryDataTable"))
			, LibDataTableSlovenian_Obj(TEXT("/Game/DataTables/SlovenianLibDT"))
			, LibDataTableChinese_Obj(TEXT("/Game/DataTables/Chinese_LibDT"))
			, LibDataTableTrChinese_Obj(TEXT("/Game/DataTables/TraditionalChinese_LibDT"))
			, ScreenTextDataTable_Obj(TEXT("/Game/DataTables/ScreenTextDataTable"))
			, AchDT_Obj(TEXT("/Game/DataTables/AchDataTable"))

			//, JFont_Obj(TEXT("/Game/UI/JFont_Font"))
			//, ChineseFont_Obj(TEXT("/Game/UI/DroidSansFallback_Font"))

			//, Achievements_Obj(TEXT("/Game/UI/Textures/Achievements.Achievements"))
			//, Stars_Obj(TEXT("/Game/UI/Textures/Stars.Stars"))
			////, ScreenShot_Obj(TEXT("/Game/UI/test.test"))
			//, ChinaLangSel_Obj(TEXT("/Game/UI/Textures/ChineseLangSel.ChineseLangSel"))
			//, CreditsText_Obj(TEXT("/Game/UI/Textures/CreditsText.CreditsText"))
			//, HUDbuttons1_Obj(TEXT("/Game/UI/Textures/Buttons1.Buttons1"))

			//, HUDbuttons1b_Obj(TEXT("/Game/UI/Textures/Buttons1b.Buttons1b"))
			//, HUDbuttons2_Obj(TEXT("/Game/UI/Textures/Buttons2.Buttons2"))
			//, HUDbuttonsBuy_Obj(TEXT("/Game/UI/Textures/ButtonsBuy.ButtonsBuy"))
			//, Arrows_Obj(TEXT("/Game/UI/Textures/Arrows.Arrows"))
			//, GreenLayer_Obj(TEXT("/Game/UI/Textures/GreenLayer.GreenLayer"))
			//, WideButton_Obj(TEXT("/Game/UI/Textures/NewWideButton"))
			//, LevelSelectFrontMenu_Obj(TEXT("/Game/UI/Textures/LevelSelectFrontMenu.LevelSelectFrontMenu"))
			//, LockTexture_Obj(TEXT("/Game/UI/Textures/LockTexture.LockTexture"))
			//, PlayLevelMenu_1_Obj(TEXT("/Game/UI/Textures/PlayLevelMenu_1.PlayLevelMenu_1"))
			//, PlayLevelMenu_2_Obj(TEXT("/Game/UI/Textures/PlayLevelMenu_2.PlayLevelMenu_2"))
			//, PlayLevelMenu_3_Obj(TEXT("/Game/UI/Textures/PlayLevelMenu_3.PlayLevelMenu_3"))
			//, PlayLevelMenu_4_Obj(TEXT("/Game/UI/Textures/PlayLevelMenu_4.PlayLevelMenu_4"))
			//, Flags_Obj(TEXT("/Game/UI/Textures/Flags"))
			//, ButtonColors_Obj(TEXT("/Game/UI/Textures/ButtonColors.ButtonColors"))
		{
		}
	};
	static FConstructorStatics ConstructorStatics;

	// Assign (no null checks needed if you're confident paths are valid)
	RatingStarsDT = ConstructorStatics.RatingStarsDT_Obj.Object;
	LibDataTable = ConstructorStatics.LibDataTable_Obj.Object;
	LibDataTableSlovenian = ConstructorStatics.LibDataTableSlovenian_Obj.Object;
	LibDataTableChinese = ConstructorStatics.LibDataTableChinese_Obj.Object;
	LibDataTableTrChinese = ConstructorStatics.LibDataTableTrChinese_Obj.Object;
	ScreenTextDataTable = ConstructorStatics.ScreenTextDataTable_Obj.Object;
	AchDT = ConstructorStatics.AchDT_Obj.Object;

	//JFont = ConstructorStatics.JFont_Obj.Object;
	//ChineseFont = ConstructorStatics.ChineseFont_Obj.Object;

	//Achievements = ConstructorStatics.Achievements_Obj.Object;
	//Stars = ConstructorStatics.Stars_Obj.Object;
	////ScreenShot = ConstructorStatics.ScreenShot_Obj.Object;
	//ChinaLangSel = ConstructorStatics.ChinaLangSel_Obj.Object;
	//CreditsText = ConstructorStatics.CreditsText_Obj.Object;
	//Buttons1 = ConstructorStatics.HUDbuttons1_Obj.Object;
	////HUDbuttons1b = ConstructorStatics.HUDbuttons1b_Obj.Object;
	//Buttons2 = ConstructorStatics.HUDbuttons2_Obj.Object;
	////HUDbuttonsBuy = ConstructorStatics.HUDbuttonsBuy_Obj.Object;
	//Arrows = ConstructorStatics.Arrows_Obj.Object;
	//GreenLayer = ConstructorStatics.GreenLayer_Obj.Object;
	//WideButton = ConstructorStatics.WideButton_Obj.Object;
	//LevelSelectFrontMenu = ConstructorStatics.LevelSelectFrontMenu_Obj.Object;
	//LockTexture = ConstructorStatics.LockTexture_Obj.Object;
	//PlayLevelMenu_1 = ConstructorStatics.PlayLevelMenu_1_Obj.Object;
	//PlayLevelMenu_2 = ConstructorStatics.PlayLevelMenu_2_Obj.Object;
	//PlayLevelMenu_3 = ConstructorStatics.PlayLevelMenu_3_Obj.Object;
	//PlayLevelMenu_4 = ConstructorStatics.PlayLevelMenu_4_Obj.Object;

	//Flags = ConstructorStatics.Flags_Obj.Object;
	//ButtonColors = ConstructorStatics.ButtonColors_Obj.Object;
}
void UJumpyFrogsGameInstance::LoadScreenTexts()
{
	TArray<FScreenTextData*> ScrTextsList;

	ScreenTextDataTable->GetAllRows<FScreenTextData>("Some Debug Message String if Fails", ScrTextsList);

	ScreenTexts.Reset();
	const int32 LanguageIndex = static_cast<int32>(Language);
	ScreenTexts.Add(ScrTextsList[LanguageIndex]->LevelStr);
	ScreenTexts.Add(ScrTextsList[LanguageIndex]->FailedStr);
	ScreenTexts.Add(ScrTextsList[LanguageIndex]->CompleteStr);
	ScreenTexts.Add(ScrTextsList[LanguageIndex]->UnlockedStr);
	ScreenTexts.Add(ScrTextsList[LanguageIndex]->LevScoreStr);
	ScreenTexts.Add(ScrTextsList[LanguageIndex]->TimeBonStr);
	ScreenTexts.Add(ScrTextsList[LanguageIndex]->TotScoreStr);
	ScreenTexts.Add(ScrTextsList[LanguageIndex]->RatingStr);
	ScreenTexts.Add(ScrTextsList[LanguageIndex]->AchUnlockStr);
	ScreenTexts.Add(ScrTextsList[LanguageIndex]->TipUnlockStr);
	ScreenTexts.Add(ScrTextsList[LanguageIndex]->ResetStr);
	ScreenTexts.Add(ScrTextsList[LanguageIndex]->SureStr);
	ScreenTexts.Add(ScrTextsList[LanguageIndex]->BuyStr);
	ScreenTexts.Add(ScrTextsList[LanguageIndex]->Buy2Str);
	ScreenTexts.Add(ScrTextsList[LanguageIndex]->Buy3Str);
	ScreenTexts.Add(ScrTextsList[LanguageIndex]->BuyConfirm);
	ScreenTexts.Add(ScrTextsList[LanguageIndex]->BuyConfirm2);
	ScreenTexts.Add(ScrTextsList[LanguageIndex]->BuyConfirm3);
	ScreenTexts.Add(ScrTextsList[LanguageIndex]->RestorePurch);
	ScreenTexts.Add(ScrTextsList[LanguageIndex]->RestorePurch2);
	ScreenTexts.Add(ScrTextsList[LanguageIndex]->RestorePurch3);
	ScreenTexts.Add(ScrTextsList[LanguageIndex]->Price);
	ScreenTexts.Add(ScrTextsList[LanguageIndex]->Thanks);
	ScreenTexts.Add(ScrTextsList[LanguageIndex]->Failed);
	ScreenTexts.Add(ScrTextsList[LanguageIndex]->Failed2);
	ScreenTexts.Add(ScrTextsList[LanguageIndex]->Failed3);
	ScreenTexts.Add(ScrTextsList[LanguageIndex]->Restored);
	ScreenTexts.Add(ScrTextsList[LanguageIndex]->Wait);
	ScreenTexts.Add(ScrTextsList[LanguageIndex]->Askios);
	ScreenTexts.Add(ScrTextsList[LanguageIndex]->AskAndroid);

	TArray<FAchText*> FAchTextsList;
	AchDT->GetAllRows<FAchText>("Some Debug Message String if Fails", FAchTextsList);
	AchievementTexts.Reset();
	AchievementTexts.Add(FAchTextsList[LanguageIndex]->First);
	AchievementTexts.Add(FAchTextsList[LanguageIndex]->Second);
	AchievementTexts.Add(FAchTextsList[LanguageIndex]->Third);
	AchievementTexts.Add(FAchTextsList[LanguageIndex]->Fourth);
	AchievementTexts.Add(FAchTextsList[LanguageIndex]->Fifth);
	AchievementTexts.Add(FAchTextsList[LanguageIndex]->Sixth);
	AchievementTexts.Add(FAchTextsList[LanguageIndex]->Seven);
	AchievementTexts.Add(FAchTextsList[LanguageIndex]->Eight);
	AchievementTexts.Add(FAchTextsList[LanguageIndex]->Nine);
	AchievementTexts.Add(FAchTextsList[LanguageIndex]->Ten);
	AchievementTexts.Add(FAchTextsList[LanguageIndex]->Eleven);
	AchievementTexts.Add(FAchTextsList[LanguageIndex]->Twelwe);
	AchievementTexts.Add(FAchTextsList[LanguageIndex]->Thirteen);
	AchievementTexts.Add(FAchTextsList[LanguageIndex]->Fourteen);
	AchievementTexts.Add(FAchTextsList[LanguageIndex]->Fifteen);
	AchievementTexts.Add(FAchTextsList[LanguageIndex]->Sixteen);
}

void UJumpyFrogsGameInstance::LoadTextsAtStart()
{
	//HUDFont = Language == EGameLanguage::ChineseSimplified || Language == EGameLanguage::ChineseTraditional ? ChineseFont : JFont;
	
	//LoadRatingLimits();
	//LoadScrOff();
	//class UJumpyFrogsGameInstance* GameInstanceReference = (UJumpyFrogsGameInstance*)GetWorld()->GetGameInstance();
	//LoadScreenTexts(GameInstanceReference->Language);
	//HighScoreArray.Init(0, 321); // 321 elements, all initialized to 0
	//UnlockedArray.Init(false, 321);
	//for (int32 i = 0; i < 321; ++i)
	//{
	//	HighScoreArray[i] = 0; //Set all levels highscore to 0, then we load in if savefile exists
	//}

	//UnlockedArray[0] = false;
	//for (int32 i = 1; i < 321; ++i)
	//{
	//	UnlockedArray[i] = false; //change to true to make save system work properly
	//}

	//if (UObject* GM = (UObject*)GetWorld()->GetAuthGameMode())
	//{
	//	if (GM->Implements<UGameplayGameModeInterface>())
	//	{
	//		UnlockedArray = IGameplayGameModeInterface::Execute_GetUnlockedArray(GM);
	//		//HighScoreArray = IGameplayGameModeInterface::Execute_GetHighScoreArray(GM);
	//		//PlayTime = IGameplayGameModeInterface::Execute_GetPlayTime(GM);
	//		//CurrentLevel = IGameplayGameModeInterface::Execute_GetCurrentLevel(GM);
	//		//Score = IGameplayGameModeInterface::Execute_GetScore(GM);
	//		//TimeBonus = IGameplayGameModeInterface::Execute_GetTimeBonus(GM);

	//		//bBlockClicks = IGameplayGameModeInterface::Execute_GetBlockClicks(GM);
	//		//bAchievementUnlocked = IGameplayGameModeInterface::Execute_GetAchievementUnlocked(GM);
	//		//bNewLevUnlocked = IGameplayGameModeInterface::Execute_GetNewLevUnlocked(GM);
	//		//AchIndex = IGameplayGameModeInterface::Execute_GetAchIndex(GM);

	//		//UJumpyFrogsGameInstance* GameInstanceReference = Cast<UJumpyFrogsGameInstance>(GetWorld()->GetGameInstance());
	//		//const int32 Language = Language;
	//	}
	//}
}
bool UJumpyFrogsGameInstance::IsLevelUnlocked_Implementation(const int32 Level) const
{
	if (!CurrentSaveGame || !CurrentSaveGame->UnlockedArray.IsValidIndex(Level))
	{
		UE_LOG(LogTemp, Error, TEXT("IsLevelUnlocked_Implementation->SaveGame not valid or UnlockedArray array index it not valid!"));
		return false;
	}
	return CurrentSaveGame->UnlockedArray[Level];
}
void UJumpyFrogsGameInstance::SetLevelUnlocked_Implementation(const int32 Level)
{
	if (!CurrentSaveGame || !CurrentSaveGame->UnlockedArray.IsValidIndex(Level))
	{
		UE_LOG(LogTemp, Error, TEXT("SetLevelUnlocked_Implementatio-> SaveGame not valid or UnlockedArray array index it not valid!"));
		return;
	}
	CurrentSaveGame->UnlockedArray[Level] = true;
}
int32 UJumpyFrogsGameInstance::GetLevelHighScore_Implementation(const int32 Level) const
{
	if (!CurrentSaveGame || !CurrentSaveGame->HighScoreArray.IsValidIndex(Level))
	{
		UE_LOG(LogTemp, Error, TEXT("GetLevelHighScore_Implementation->SaveGame not valid or LevelHighScore array index it not valid!"));
		return false;
	}
	return CurrentSaveGame->HighScoreArray[Level];
}
//void AMainMenuHUD::LoadScrOff()
//{
//	//bDrawLoadingScreen = false;
//	CurrentScreen = EJumpyFrogsDrawScreen::StartMenu;
//	//CurrentScreen == EJumpyFrogsDrawScreen::StartMenu = true;
//}
void UJumpyFrogsGameInstance::LoadStarLimits()
{
	TwoStarLimits.Reset();
	ThreeStarLimits.Reset();
	//GameModeReference->TimeLimitsArray.Reset();
	TArray<FRatingLimitsDT*> RatingLimitsList;

	RatingStarsDT->GetAllRows<FRatingLimitsDT>("Rating stars Data Table failed loading...", RatingLimitsList);
	uint16 Max = RatingLimitsList.Num();
	for (uint16 i = 0; i < Max; i++)
	{
		TwoStarLimits.Add(RatingLimitsList[i]->TwoStars);
		ThreeStarLimits.Add(RatingLimitsList[i]->ThreeStars);
		//GameModeReference->TimeLimitsArray.Add(RatingLimitsList[i]->TimeLimit);
	}
}

void UJumpyFrogsGameInstance::LoadInterestingFacts()
{
	int32 Max;
	InterestingFacts.Reset();
	class UJumpyFrogsGameInstance* GameInstanceReference = (UJumpyFrogsGameInstance*)GetWorld()->GetGameInstance();
	if (Language == EGameLanguage::USEnglish || Language == EGameLanguage::UKEnglish)
	{
		if (!IsValid(LibDataTable))
		{
			UE_LOG(LogTemp, Error, TEXT("LibDataTable is invalid!"));
			return;
		}
		TArray<FLibraryData*> LibTipsList;
		LibDataTable->GetAllRows<FLibraryData>("loading english DataTable", LibTipsList);
		Max = LibTipsList.Num();
		for (int32 i = 0; i < Max; i++)
		{
			InterestingFacts.Add(LibTipsList[i]->English);
		}
	}
	else if (Language == EGameLanguage::Slovenian)
	{
		if (!IsValid(LibDataTableSlovenian))
		{
			UE_LOG(LogTemp, Error, TEXT("LibDataTableSlovenian is invalid!"));
			return;
		}
		TArray<FLibraryData*> LibSlovenianTipsList;
		LibDataTableSlovenian->GetAllRows<FLibraryData>("loading Slovenian DataTable", LibSlovenianTipsList);
		Max = LibSlovenianTipsList.Num();
		for (int32 i = 0; i < Max; i++)
		{
			InterestingFacts.Add(LibSlovenianTipsList[i]->English);
		}
	}
	else if (Language == EGameLanguage::ChineseSimplified)//Simplified chinese
	{
		//HUDFont = ChineseFont;
		if (!IsValid(LibDataTableChinese))
		{
			UE_LOG(LogTemp, Error, TEXT("LibDataTableChinese is invalid!"));
			return;
		}
		TArray<FLibraryData*> LibChineseTipsList; //simplified chinese
		LibDataTableChinese->GetAllRows<FLibraryData>("loading simplified Chinese DataTable", LibChineseTipsList);
		Max = LibChineseTipsList.Num();
		for (int32 i = 0; i < Max; i++)
		{
			InterestingFacts.Add(LibChineseTipsList[i]->English);
		}
	}
	else if (Language == EGameLanguage::ChineseTraditional) //traditional chinese
	{
		//HUDFont = ChineseFont;
		if (!IsValid(LibDataTableTrChinese))
		{
			UE_LOG(LogTemp, Error, TEXT("LibDataTableTrChinese is invalid!"));
			return;
		}
		TArray<FLibraryData*> LibChineseTipsList;
		LibDataTableTrChinese->GetAllRows<FLibraryData>("loading Traditional Chinese DataTable", LibChineseTipsList);
		Max = LibChineseTipsList.Num();
		for (int32 i = 0; i < Max; i++)
		{
			InterestingFacts.Add(LibChineseTipsList[i]->English);
		}
	}
}




bool UJumpyFrogsGameInstance::GetIsSoundOn_Implementation() const
{
	return CurrentSaveGame->bSoundOn;
}

void UJumpyFrogsGameInstance::SetIsSoundOn_Implementation(const bool bIsSoundOnNew)
{
	if (CurrentSaveGame)
	{
		CurrentSaveGame->bSoundOn = bIsSoundOnNew;
	}
}

void UJumpyFrogsGameInstance::SetLevelHighScore_Implementation(const int32 NewHighScoreArray)
{
	CurrentSaveGame->HighScoreArray[CurrentLevel] = NewHighScoreArray;
}

bool UJumpyFrogsGameInstance::LoadSavedData_Implementation()
{
	const FString SlotName = TEXT("JumpyFrogsSave");
	const int32 UserIndex = 0;

	if (UGameplayStatics::DoesSaveGameExist(SlotName, UserIndex))
	{
		
		CurrentSaveGame = Cast<UJumpyFrogsSaveGame>(UGameplayStatics::LoadGameFromSlot(SlotName, UserIndex));
		
		if (!CurrentSaveGame)
		{
			//TODO:: ask user if it's ok to create a new save file
			//The saved game could not be loaded. The file may be corrupted or incompatible with this game version.

			//Would you like to create a new save ? Your existing save file will be preserved unless you explicitly choose to replace it.
			/*-Create New Save — preserve the old file separately, then initialize a new save.
				- Exit Game — don't modify anything.
				I'd actually rename or back up the existing save before creating a replacement. That gives us a recovery option if the player later discovers the old file contained recoverable data.

				Also, distinguish a version mismatch from corruption where possible.If the file loads successfully but has an unsupported SaveVersion, we can give a more specific message and potentially implement a migration.*/
			UE_LOG(LogTemp, Error, TEXT("Failed to load existing save!"));
			return false;
		}
		else if (CurrentSaveGame->SaveVersion != JumpyFrogs::SaveVersion)
		{
			// TODO: Handle save version compatibility / migration.
			UE_LOG(LogTemp, Error, TEXT("SaveVersion mismatch!"));
		}
	}
	else
	{
		UE_LOG(LogTemp, Error, TEXT("No save file found, creating new save file!"));
		CurrentSaveGame = Cast<UJumpyFrogsSaveGame>(UGameplayStatics::CreateSaveGameObject(UJumpyFrogsSaveGame::StaticClass()));
		if (!CurrentSaveGame)
		{
			return false;
		}
		CurrentSaveGame->bSoundOn = true;
		CurrentSaveGame->Language = EGameLanguage::USEnglish;

		CurrentSaveGame->AchievementsArray.Init(false, 12);
		CurrentSaveGame->UnlockedArray.Init(true, JumpyFrogs::MaxLevels + 1);
		CurrentSaveGame->HighScoreArray.Init(0, JumpyFrogs::MaxLevels + 1);
		CurrentSaveGame->UnlockedArray[0] = true;
		CurrentSaveGame->SaveCount = 1;
		CurrentSaveGame->LastSaveTime = FDateTime::UtcNow(); //FDateTime::Now(); /#include "CoreMinimal.h"
		CurrentSaveGame->SaveVersion = JumpyFrogs::SaveVersion;
		if (!UGameplayStatics::SaveGameToSlot(CurrentSaveGame, SlotName, UserIndex))
		{
			//TODO:: notify user that new save file was unable to save and ask to continue without saving progress to disk
			return false;
		}
	}
	return true;
}

void UJumpyFrogsGameInstance::SavePlayerData()
{
	if (!CurrentSaveGame)
	{
		return;
	}
	CurrentSaveGame->SaveCount = CurrentSaveGame->SaveCount + 1;
	CurrentSaveGame->LastSaveTime = FDateTime::UtcNow();
	UGameplayStatics::SaveGameToSlot(CurrentSaveGame, TEXT("JumpyFrogsSave"), 0);
}


//void AGameplayGameMode::ResetGameData()
//{
//	for (int32 i = 0; i < JumpyFrogs::MaxLevels + 1; ++i)
//	{
//		HighScoreArray[i] = 0; //Set all levels highscore to 0, then we load in if savefile exists
//	}
//
//	UnlockedArray[0] = false;
//	for (int32 i = 1; i < JumpyFrogs::MaxLevels + 1; ++i)
//	{
//		UnlockedArray[i] = true; //change to true to make save system work properly
//	}
//	//NumGemsCollected = 43;
//	//PlayerLocation = FVector(448.0f, 672.0f, 278.0f);
//	//AchievementsArray.Add(FRotator(448.0f, 672.0f, 278.0f));
//	//FString Path = FPaths::GameDir();
//	SaveGameDataToFile(); //SaveGameDataToFile("C:\\JumpyFrogsSaves\\SaveData\\jumpyfrogs.save");
//	AchievementsArray = { false,false,false,false,false,false,false,false,false,false,false,false,false,false,false,false };
//	//TODO: here you should add the order to also delete achievements from the game center and or google play
//}
