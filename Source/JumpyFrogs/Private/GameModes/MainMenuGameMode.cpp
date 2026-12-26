// Copyright(c) 2011-2026 Jurij Gantar. All Rights Reserved.


#include "GameModes/MainMenuGameMode.h"
#include "UI/MainMenuHUD.h"
#include "Controllers/MainMenuPlayerController.h"
#include "Kismet/GameplayStatics.h"
//#include "GameInstances/JumpyFrogsGameInstance.h"

#include "CoreMinimal.h"
//#include "Data/JumpyFrogsConstants.h"
#include "Interfaces/JumpyFrogsGameInstanceInterface.h"
//#include "Data/GameplayEnums.h"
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
void AMainMenuGameMode::LoadMap_Implementation()
{
	//CurrentLevel = LevelNumber;
	/*UJumpyFrogsGameInstance* GameInstanceReference = Cast<UJumpyFrogsGameInstance>(GetWorld()->GetGameInstance());
	GameInstanceReference->CurrentLevel = Level;*/
	//UGameplayStatics::OpenLevel(this, FName("GameMap"));

	UGameplayStatics::OpenLevel(this, FName("GameMap"));
}
//
//void AMainMenuGameMode::LoadMap()
//{
//	/*UJumpyFrogsGameInstance* GameInstanceReference = Cast<UJumpyFrogsGameInstance>(GetWorld()->GetGameInstance());
//	GameInstanceReference->SetCurrentLevel(Level);*/
//	UGameplayStatics::OpenLevel(this, FName("GameMap"));
//	//UGameplayStatics::OpenLevel(this, FName(*(GetWorld()->GetName())), false);
//}
void AMainMenuGameMode::BeginPlay()
{
	if (UObject* GI = (UObject*)GetWorld()->GetGameInstance())
	{
		if (GI->Implements<UJumpyFrogsGameInstanceInterface>())
		{
			if (!IJumpyFrogsGameInstanceInterface::Execute_LoadSavedData(GI))
			{
				// TODO: maybe Handle if returned false
			}

		}
	}
}
