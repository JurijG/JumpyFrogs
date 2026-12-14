// Copyright(c) 2011-2026 Jurij Gantar. All Rights Reserved.


#include "GameModes/MainMenuGameMode.h"
#include "UI/MainMenuHUD.h"
#include "Controllers/MainMenuPlayerController.h"
#include "Kismet/GameplayStatics.h"
#include "GameInstances/JumpyFrogsGameInstance.h"
#include "Data/JumpyFrogsSaveGame.h"

AMainMenuGameMode::AMainMenuGameMode()
{
	DefaultPawnClass = nullptr;
	PlayerControllerClass = AMainMenuPlayerController::StaticClass();
	HUDClass = AMainMenuHUD::StaticClass();
	//GameStateClass = AJumpyFrogsGameState::StaticClass();
}
//void AMainMenuGameMode::StartGame()
//{
//	UGameplayStatics::OpenLevel(this, FName("GameMap"));
//}
void AMainMenuGameMode::LoadLevel_Implementation()
{
	//CurrentLevel = LevelNumber;
	/*UJumpyFrogsGameInstance* GameInstanceReference = Cast<UJumpyFrogsGameInstance>(GetWorld()->GetGameInstance());
	GameInstanceReference->CurrentLevel = Level;*/
	LoadMap();
}

void AMainMenuGameMode::LoadMap()
{
	/*UJumpyFrogsGameInstance* GameInstanceReference = Cast<UJumpyFrogsGameInstance>(GetWorld()->GetGameInstance());
	GameInstanceReference->SetCurrentLevel(Level);*/
	UGameplayStatics::OpenLevel(this, FName("GameMap"));
	//UGameplayStatics::OpenLevel(this, FName(*(GetWorld()->GetName())), false);
}
void AMainMenuGameMode::BeginPlay()
{
	UJumpyFrogsGameInstance* GI = Cast<UJumpyFrogsGameInstance>(GetWorld()->GetGameInstance());
	if (!GI) return;
	if (!GI->IsGameDataLoaded())
	{
		// Load save data
		// Transfer values to GameInstance
		if (LoadPlayerData())
		{
			GI->SetGameDataLoaded();
		}
	}
}

bool AMainMenuGameMode::LoadPlayerData()
{
	const FString SlotName = TEXT("JumpyFrogsSave");
	const int32 UserIndex = 0;

	if (UGameplayStatics::DoesSaveGameExist(SlotName, UserIndex))
	{
		CurrentSaveGame = Cast<UJumpyFrogsSaveGame>(
			UGameplayStatics::LoadGameFromSlot(SlotName, UserIndex));
	}

	if (!CurrentSaveGame)
	{
		CurrentSaveGame = Cast<UJumpyFrogsSaveGame>(UGameplayStatics::CreateSaveGameObject(UJumpyFrogsSaveGame::StaticClass()));
		if (CurrentSaveGame)
		{
			CurrentSaveGame->bSoundOn = true;
			CurrentSaveGame->Language = 0;

			CurrentSaveGame->AchievementsArray.Init(false, 12);
			CurrentSaveGame->UnlockedArray.Init(false, 321);
			CurrentSaveGame->HighScoreArray.Init(0, 321);
			CurrentSaveGame->UnlockedArray[1] = true;

			UGameplayStatics::SaveGameToSlot(CurrentSaveGame,TEXT("JumpyFrogsSave"),0);
		}
	}
	if (CurrentSaveGame)
	{
		UJumpyFrogsGameInstance* GI = Cast<UJumpyFrogsGameInstance>(GetWorld()->GetGameInstance());
		if (!GI) return false;
		GI->SetIsSoundOn(CurrentSaveGame->bSoundOn);
		GI->SetLanguage(CurrentSaveGame->Language);
		GI->SetAchievementsArray(CurrentSaveGame->AchievementsArray);
		GI->SetUnlockedArray(CurrentSaveGame->UnlockedArray);
		GI->SetHighScoreArray(CurrentSaveGame->HighScoreArray);
		return true;
	}
	return false;
}

void AMainMenuGameMode::SavePlayerData()
{
	if (!CurrentSaveGame)
		return;

	UJumpyFrogsGameInstance* GI = Cast<UJumpyFrogsGameInstance>(GetWorld()->GetGameInstance());
	if (!GI) return;

	CurrentSaveGame->bSoundOn = GI->GetIsSoundOn();
	CurrentSaveGame->Language = GI->GetLanguage();
	CurrentSaveGame->AchievementsArray = GI->GetAchievementsArray();
	CurrentSaveGame->UnlockedArray = GI->GetUnlockedArray();
	CurrentSaveGame->HighScoreArray = GI->GetHighScoreArray();

	UGameplayStatics::SaveGameToSlot(CurrentSaveGame, TEXT("JumpyFrogsSave"), 0);
}