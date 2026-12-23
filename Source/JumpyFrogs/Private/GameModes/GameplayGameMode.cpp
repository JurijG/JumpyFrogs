// Copyright(c) 2011-2026 Jurij Gantar. All Rights Reserved.


#include "GameModes/GameplayGameMode.h"

//#include "Pawns/PlayerPawn.h"
#include "Controllers/GameplayPlayerController.h"
#include "UI/JumpyFrogsHUD.h"
#include "UObject/ConstructorHelpers.h"

#include "Actors/Frog.h"
#include "Actors/WizardFrog.h"
#include "Actors/Teleporter.h"
//#include "Actors/LilyPads.h"
#include "Actors/EmptySlot.h"
#include "Actors/Water.h"
//#include "GameInstances/JumpyFrogsGameInstance.h"

#include "HAL/PlatformFilemanager.h"
#include "Serialization/BufferArchive.h"

#include "Interfaces/NiagaraSpawnInterface.h"

#include "Engine/World.h"

#include "Engine/Engine.h"

#include "TimerManager.h"
#include "Audio/AudioPlayer.h"
#include "Effects/NiagaraSpawner.h"
#include "Engine/DataTable.h"

#include "Data/JumpyFrogsSaveGame.h"

#include "Data/JumpyFrogsConstants.h"
#include "Interfaces/JumpyFrogsGameInstanceInterface.h"
//#include "Actors/TeleportShadowGhost.h"

//#include "Actors/EmptySlot.h"
//#include "TimerManager.h"

//#include "Private/Teleporter.h"
//#include "Private/LilyFlowers.h"
//#include "Private/Water.h"
//#include "Private/CameraDirector.h"
//#include "Private/JFPlayerController.h"
//#include "JumpyFrogsGameInstance.h"
//#include "Private/Arrow.h"
//#include "UObject/ConstructorHelpers.h"
//#include "Components/StaticMeshComponent.h"
//#include "Materials/MaterialInstance.h"
#include "Components/AudioComponent.h"
#include "Kismet/GameplayStatics.h"
//#include "Sound/SoundCue.h"
//#include "Engine/World.h"
//#include "Particles/ParticleSystemComponent.h"
//#include "HAL/PlatformFilemanager.h"
//#include "Serialization/BufferArchive.h"
//#include "Serialization/MemoryWriter.h"
//#include "Serialization/MemoryReader.h"
//#include "Runtime/Engine/Public/EngineUtils.h"
//#include "Private/LensFlare.h"
//#include "Misc/FileHelper.h"
//#include "Animation/AnimMontage.h"

#include "SharedData.h"
#include "Actors/LilyPad.h"
#include "GameModes/JumpyFrogsGameState.h"

AGameplayGameMode::AGameplayGameMode()
{
	//DefaultPawnClass = APlayerPawn::StaticClass();
	DefaultPawnClass = nullptr;
	PlayerControllerClass = AGameplayPlayerController::StaticClass();
	HUDClass = AJumpyFrogsHUD::StaticClass();
	GameStateClass = AJumpyFrogsGameState::StaticClass();

	// Structure to hold one-time initialization
	struct FConstructorStatics
	{

		ConstructorHelpers::FObjectFinder<UDataTable> TelAndBombsDTObj;
		ConstructorHelpers::FObjectFinder<UDataTable> SpawnLevelsDTObj;

		FConstructorStatics()
			: TelAndBombsDTObj(TEXT("/Game/DataTables/FTelAndBombsDataList.FTelAndBombsDataList"))
			, SpawnLevelsDTObj(TEXT("/Game/DataTables/SpawnLevelsDataTable.SpawnLevelsDataTable"))
		{
		}
	};
	static ConstructorHelpers::FObjectFinder<UDataTable> TelAndBombsDT_BP(TEXT("/Game/DataTables/FTelAndBombsDataList.FTelAndBombsDataList"));
	if (TelAndBombsDT_BP.Object != NULL)
	{
		TelAndBombsDT = TelAndBombsDT_BP.Object;
	}
	static ConstructorHelpers::FObjectFinder<UDataTable> SpawnLevelsDT_BP(TEXT("/Game/DataTables/SpawnLevelsDataTable.SpawnLevelsDataTable"));
	if (SpawnLevelsDT_BP.Object != NULL)
	{
		SpawnLevelsDT = SpawnLevelsDT_BP.Object;
	}
}
void AGameplayGameMode::BeginPlay()
{
	SpawnFrogsAndProps();
	ContinueGame();
	//spawn NiagaraParticleSpawner and AudioPlayer classes:
	if (ANiagaraSpawner* NiagaraSpawner = GetWorld()->SpawnActor<ANiagaraSpawner>(FVector(0.0f, 0.0f, 2000.0f), FRotator::ZeroRotator))
	{
		NiagaraSpawnerWPtr = NiagaraSpawner;
		UE_LOG(LogTemp, Warning, TEXT("NiagaraSpawnerWPtr() set in BeginPlay"));
	}
	if (AAudioPlayer* AudioPlayer = GetWorld()->SpawnActor<AAudioPlayer>(FVector(0.0f, 0.0f, 2010.0f), FRotator::ZeroRotator))
	{
		AudioPlayerWPtr = AudioPlayer;
		UE_LOG(LogTemp, Warning, TEXT("NiagaraSpawnerWPtr() set in BeginPlay"));
	}


}
#pragma region SpawningLevels
void AGameplayGameMode::AddFrog(FVector2D Pos)
{
	FVector T;
	T.X = Pos.X;
	T.Y = Pos.Y;
	T.Z = 202.0f;//T.Z = 278.0f;
	FrogsArray.Add(GetWorld()->SpawnActor<AFrog>(T, FRotator::ZeroRotator));
}
void AGameplayGameMode::AddWizardFrog(FVector2D Pos)
{
	FVector T;
	T.X = Pos.X;
	T.Y = Pos.Y;
	T.Z = 202.0f;//T.Z = 278.0f;
	//AWizardFrog* Wiz = 
	FrogsArray.Add(GetWorld()->SpawnActor<AWizardFrog>(T, FRotator::ZeroRotator));
}
void AGameplayGameMode::AddSlot(FVector2D Pos)
{
	FVector T;
	T.X = Pos.X;
	T.Y = Pos.Y;//T.Z = 278.0f-70.f;
	T.Z = 202.0f;
	SlotsArray.Add(GetWorld()->SpawnActor<AEmptySlot>(T, FRotator::ZeroRotator));
}

void AGameplayGameMode::LoadMainMenu_Implementation()
{
	UGameplayStatics::OpenLevel(this, FName("MainMenuMap"));
}

int32 AGameplayGameMode::GetScore_Implementation() const
{
	return Score;
}

TArray<bool> AGameplayGameMode::GetUnlockedArray_Implementation() const
{
	return UnlockedArray;
}

TArray<int32> AGameplayGameMode::GetHighScoreArray_Implementation() const
{
	return HighScoreArray;
}

bool AGameplayGameMode::GetBlockClicks_Implementation() const
{
	return bBlockClicks;
}

bool AGameplayGameMode::GetAchievementUnlocked_Implementation() const
{
	return bAchievementUnlocked;
}

bool AGameplayGameMode::GetNewLevUnlocked_Implementation() const
{
	return bNewLevUnlocked;
}

int32 AGameplayGameMode::GetAchIndex_Implementation() const
{
	return AchIndex;
}

bool AGameplayGameMode::IsMoveValidCheck_Implementation(const FVector Location)
{
	for (AActor* Frog : FrogsArray)
	{
		if (!IsValid(Frog)) continue;
		if (Frog->GetActorLocation() == Location)
		{
			return true;
		}
	}
	//UE_LOG(LogTemp, Warning, TEXT("Actor: %s"), *Actor->GetName());
	return false;
}


void AGameplayGameMode::RemoveFrogAddSlot_Implementation(const FVector StartFrogLoc, const  FVector EndFrogLoc)
{
	const FVector MiddleLoc = (StartFrogLoc + EndFrogLoc) / 2;

	//AActor* SlotRef = nullptr;
	for (AActor* Slot : SlotsArray)
	{
		if (!IsValid(Slot)) continue;
		if (Slot->GetActorLocation() == EndFrogLoc)
		{
			Slot->SetActorLocation(FVector(StartFrogLoc));
			//SlotRef = Slot;
			break;
		}
	}
	/*if (SlotRef != nullptr)
	{
		SlotsArray.RemoveSingle(SlotRef);
	}*/


	//find the frog at InFrogLoc location and remove it, and spawn slot in those locations
	AActor* FrogRef = nullptr;
	for (AActor* Frog : FrogsArray)
	{
		if (!IsValid(Frog)) continue;
		if (Frog->GetActorLocation() == MiddleLoc)
		{
			FrogRef = Frog;
			break;
		}
	}
	if (FrogRef != nullptr)
	{
		IFrogInterface::Execute_JumpAway(FrogRef);
		AddSlot(FVector2d(MiddleLoc.X, MiddleLoc.Y));
		//AddSlot(FVector2d(StartFrogLoc.X, StartFrogLoc.Y));
		FrogsArray.RemoveSingle(FrogRef);
	}
}
//bool AGameplayGameMode::ShouldTeleport_Implementation(FVector FrogLoc)
//{
//	for (AActor* Teleporter : TeleportersArray)
//	{
//		if (!IsValid(Teleporter)) continue;
//		if (Teleporter->GetActorLocation() == FrogLoc)
//		{
//			return true;
//		}
//	}
//	return false;
//}

void AGameplayGameMode::FrogJumpingEnded_Implementation(AActor* FrogInAction, FVector PrevLoc)
{
	///FrogJumpingEnded

	FVector FrogLoc = FrogInAction->GetActorLocation();

	FTimerHandle TimerHandle;
	FTimerDelegate Delegate;

	bool bPerformTeleport = false;
	for (AActor* Teleporter : TeleportersArray)
	{
		if (!IsValid(Teleporter)) continue;
		if (ITeleporterInterface::Execute_AlreadyUsed(Teleporter)) { continue; }

		FVector TelStart = ITeleporterInterface::Execute_GetStartLocation(Teleporter);
		FVector TelEnd = ITeleporterInterface::Execute_GetEndLocation(Teleporter);
		if (TelStart == FrogLoc)
		{
			bPerformTeleport = true;
			if (NiagaraSpawnerWPtr.IsValid())
			{
				if (IFrogInterface::Execute_IsAWizard(FrogInAction))
				{
					INiagaraSpawnInterface::Execute_SpawnNiagara(NiagaraSpawnerWPtr.Get(), ENiagaraFX::TeleportOutWizard, TelStart);
					INiagaraSpawnInterface::Execute_SpawnNiagara(NiagaraSpawnerWPtr.Get(), ENiagaraFX::TeleportInWizard, TelEnd);
				}
				else
				{
					INiagaraSpawnInterface::Execute_SpawnNiagara(NiagaraSpawnerWPtr.Get(), ENiagaraFX::TeleportOut, TelStart);
					INiagaraSpawnInterface::Execute_SpawnNiagara(NiagaraSpawnerWPtr.Get(), ENiagaraFX::TeleportIn, TelEnd);
				}

			}
			FrogInAction->SetActorHiddenInGame(true);
			//FrogInAction->SetActorLocation(TelEnd);

			/*ATeleportShadowGhost* TelShadow = GetWorld()->SpawnActor<ATeleportShadowGhost>(TelStart, FRotator::ZeroRotator);
			TelShadow->SetRelativeEndLocation(TelEnd - TelStart);*/

			Delegate.BindUObject(this, &AGameplayGameMode::TeleportTheFrog, FrogInAction, TelEnd);// , (AActor*)TelShadow);
			GetWorld()->GetTimerManager().SetTimer(TimerHandle, Delegate, 0.5f, false);

			ITeleporterInterface::Execute_Deactivate(Teleporter);
			AddSlot(FVector2D(TelStart.X, TelStart.Y));
			AddSlot(FVector2D(PrevLoc.X, PrevLoc.Y));
			break;
		}
		else if (TelEnd == FrogLoc)
		{
			bPerformTeleport = true;
			if (NiagaraSpawnerWPtr.IsValid())
			{
				INiagaraSpawnInterface::Execute_SpawnNiagara(NiagaraSpawnerWPtr.Get(), ENiagaraFX::TeleportIn, TelStart);
				INiagaraSpawnInterface::Execute_SpawnNiagara(NiagaraSpawnerWPtr.Get(), ENiagaraFX::TeleportOut, TelEnd);
			}
			FrogInAction->SetActorHiddenInGame(true);
			//FrogInAction->SetActorLocation(TelStart);

			//ATeleportShadowGhost* TelShadow = GetWorld()->SpawnActor<ATeleportShadowGhost>(TelEnd, FRotator::ZeroRotator);
			//TelShadow->SetRelativeEndLocation(TelStart - TelEnd);

			Delegate.BindUObject(this, &AGameplayGameMode::TeleportTheFrog, FrogInAction, TelStart);//, (AActor*)TelShadow);
			GetWorld()->GetTimerManager().SetTimer(TimerHandle, Delegate, 0.5f, false);

			ITeleporterInterface::Execute_Deactivate(Teleporter);

			AddSlot(FVector2D(TelEnd.X, TelEnd.Y));
			break;
		}
	}

	if (bPerformTeleport)
	{
		if (NiagaraSpawnerWPtr.IsValid())
		{
			/*	INiagaraSpawnInterface::Execute_SpawnNiagara(NiagaraSpawnerWPtr.Get(), ENiagaraFX::TeleportOut, TelStart);
				INiagaraSpawnInterface::Execute_SpawnNiagara(NiagaraSpawnerWPtr.Get(), ENiagaraFX::TeleportIn, TelEnd);
				*/
				//INiagaraSpawnInterface::Execute_SpawnNiagara(NiagaraSpawnerWPtr.Get(), ENiagaraFX::WaterMagic, FrogLoc);
		}
	}
	else
	{
		ContinueGame();
	}
}
void AGameplayGameMode::SetupSplashEffect_Implementation(FVector SplashLoc)
{
	FTimerHandle TimerHandle;
	FTimerDelegate Delegate;
	Delegate.BindUObject(this, &AGameplayGameMode::SpawnWaterSplash, SplashLoc);//, (AActor*)TelShadow);
	GetWorld()->GetTimerManager().SetTimer(TimerHandle, Delegate, 0.2f, false);
}
void AGameplayGameMode::SpawnWaterSplash(FVector SplashLoc)
{
	if (NiagaraSpawnerWPtr.IsValid())
	{
		INiagaraSpawnInterface::Execute_SpawnNiagara(NiagaraSpawnerWPtr.Get(), ENiagaraFX::WaterSplash, SplashLoc);
		INiagaraSpawnInterface::Execute_SpawnNiagara(NiagaraSpawnerWPtr.Get(), ENiagaraFX::WaterSplashRipple, SplashLoc);
	}
}

void AGameplayGameMode::TeleportTheFrog(AActor* FrogToMove, FVector MoveToLoc)
{
	FrogToMove->SetActorLocation(MoveToLoc);

	FTimerHandle TimerHandle;
	FTimerDelegate Delegate;
	Delegate.BindUObject(this, &AGameplayGameMode::FinishTeleport, FrogToMove);//, (AActor*)TelShadow);
	GetWorld()->GetTimerManager().SetTimer(TimerHandle, Delegate, 0.48f, false);
}
//void AGameplayGameMode::TeleportTheFrog(AActor* FrogToMove, FVector StartLoc, FVector EndLoc)
//{
//	if (NiagaraSpawnerWPtr.IsValid())
//	{
//		INiagaraSpawnInterface::Execute_SpawnNiagara(NiagaraSpawnerWPtr.Get(), ENiagaraFX::TeleportOut, FrogToMove->GetActorLocation());
//		INiagaraSpawnInterface::Execute_SpawnNiagara(NiagaraSpawnerWPtr.Get(), ENiagaraFX::TeleportIn, EndLoc);
//
//		//INiagaraSpawnInterface::Execute_SpawnNiagara(NiagaraSpawnerWPtr.Get(), ENiagaraFX::TeleportIn, FrogLoc);
//		//INiagaraSpawnInterface::Execute_SpawnNiagara(NiagaraSpawnerWPtr.Get(), ENiagaraFX::WaterMagic, FrogLoc);
//	}
//	FrogToMove->SetActorHiddenInGame(true);
//	FTimerHandle TimerHandle;
//	FTimerDelegate Delegate;
//	Delegate.BindUObject(this, &AGameplayGameMode::FinishTeleport, FrogToMove);
//	GetWorld()->GetTimerManager().SetTimer(TimerHandle, Delegate, 0.98f, false);
//}
void AGameplayGameMode::FinishTeleport(AActor* FrogToMove)//, AActor* FrogShadow)
{
	FrogToMove->SetActorHiddenInGame(false);

	//FrogShadow->Destroy();
	ContinueGame();
}
void AGameplayGameMode::ContinueGame()
{
	AGameplayPlayerController* const MyPlayer = Cast<AGameplayPlayerController>(GEngine->GetFirstLocalPlayerController(GetWorld()));
	if (MyPlayer != NULL)
	{
		EnableInput(MyPlayer);
		MyPlayer->EnableDisableInput(false);
	}
}


void AGameplayGameMode::DisableInput_Implementation(const bool bDisabled)
{
	AGameplayPlayerController* const MyPC = Cast<AGameplayPlayerController>(GEngine->GetFirstLocalPlayerController(GetWorld()));
	if (MyPC != NULL)
	{
		MyPC->EnableDisableInput(bDisabled);
	}
}

void AGameplayGameMode::RemoveFrogsAndAddSlots_Implementation(FVector SelectedFrogLoc, TArray<FVector>& InMarkedSlots)
{
	//remove slot from the new frog location 
	for (AActor* Slot : SlotsArray)
	{
		if (!IsValid(Slot)) continue;
		if (Slot->GetActorLocation() == InMarkedSlots[InMarkedSlots.Num() - 1])
		{
			Slot->Destroy();
			break;
		}
	}
	TArray<FVector> MarkedSlots = InMarkedSlots;
	MarkedSlots.Insert(SelectedFrogLoc, 0);
	//MarkedSlots.Pop();//remove last item from array, because there will be the frog after jump
	TArray<FVector> RemoveFrogLocations;
	//calculate in between positions to remove the frogs and spawn slots:
	for (uint8 i = 0; i < MarkedSlots.Num() - 1; i++)
	{
		RemoveFrogLocations.Add((MarkedSlots[i] + MarkedSlots[i + 1]) / 2);
	}
	//now find the frogs in those mid locations and eliminate them, and also spawn slots in those locations
	for (const FVector FrogLoc : RemoveFrogLocations)
	{
		for (AActor* Frog : FrogsArray)
		{
			if (!IsValid(Frog)) continue;
			if (Frog->GetActorLocation() == FrogLoc)
			{
				//IFrogInterface::Execute_Remove(Frog);
				AddSlot(FVector2d(FrogLoc.X, FrogLoc.Y));
			}
		}

	}
	//Spawn slot where the frog was before jumping:
	AddSlot(FVector2d(SelectedFrogLoc.X, SelectedFrogLoc.Y));
}
void AGameplayGameMode::SpawnFrogsAndProps()
{
	//UJumpyFrogsGameInstance* GI = Cast<UJumpyFrogsGameInstance>(GetWorld()->GetGameInstance());
	
	if (UObject* GI = (UObject*)GetWorld()->GetGameInstance())
	{
		if (GI->Implements<UJumpyFrogsGameInstanceInterface>())
		{
			const int32 Level = IJumpyFrogsGameInstanceInterface::Execute_GetCurrentLevel(GI);
			//Level = 100;
			TArray<FLevelsDataList*> SpawnLevelsList;
			TArray<FTelAndBombsDataList*> TelAndBombsList;
			SpawnLevelsDT->GetAllRows<FLevelsDataList>("Some Debug Message String if Fails", SpawnLevelsList);
			TelAndBombsDT->GetAllRows<FTelAndBombsDataList>("Some Debug Message String if Fails", TelAndBombsList);

			FrogsRemaining = SpawnLevelsList[Level]->FrogsList;

			//ALilyPads* LilyPadsObject = GetWorld()->SpawnActor<ALilyPads>(FVector(0.0f, 0.0f, 0.0f), FRotator::ZeroRotator);
			////LilyPadsObject->ReApplyStaticMesh(LilyPadsMeshNumList[Level]);
			//LilyPadsObject->ReApplyStaticMesh(SpawnLevelsList[Level]->LilyPadsMeshNumList);
			//LilyPadsObject->ReApplyStaticMesh(5);

			ALilyPad* LilyPads = GetWorld()->SpawnActor<ALilyPad>(FVector(0.0f, 0.0f, 0.0f), FRotator::ZeroRotator);

			int32 iMax; int32 deltai = 0;
			if (Level > 200)
			{
				//deltai = NumOfBombsList[Level - 200];
				deltai = TelAndBombsList[Level - 100]->NumOfBombsList;
				iMax = deltai;
				for (int32 i = 0; i < iMax; i++)
				{
					//AddFrog(LevelsList[Level][i]);
					AddWizardFrog(SpawnLevelsList[Level]->Level[i]);
					LilyPads->AddLilyPad(SpawnLevelsList[Level]->Level[i]);
					//FrogsArray[i]->bWizardFrog = true;
				}
				//LilyPads->SpawnLilyPads(SpawnLevelsList);
			}
			iMax = FrogsRemaining;
			for (int32 i = 0 + deltai; i < iMax; i++)
			{
				//AddFrog(LevelsList[Level][i]);
				AddFrog(SpawnLevelsList[Level]->Level[i]);
				LilyPads->AddLilyPad(SpawnLevelsList[Level]->Level[i]);
			}
			//then we spawn empty slots based on remaining number of vectors in the LevelsList 
			//iMax = LevelsList[Level].Num();
			iMax = SpawnLevelsList[Level]->Level.Num();
			for (int32 i = FrogsRemaining; i < iMax; i++)
			{
				AddSlot(SpawnLevelsList[Level]->Level[i]);
				LilyPads->AddLilyPad(SpawnLevelsList[Level]->Level[i]);
			}
			//now we spawn the teleporters if there are any
			if (Level > 100)
			{
				//int32 TelNmb = TeleportersList[Level - 100].Num() / 4;
				int32 TelNmb = TelAndBombsList[Level - 100]->TeleportersList.Num() / 4;
				for (int32 i = 0; i < TelNmb; i++)
				{
					//TheTeleportersArray.Add(GetWorld()->SpawnActor<ATeleporter>(TeleportersList[Level - 100][i * 4], Rot));
					//TheTeleportersArray[i]->RepositionTeleportersAndApplyMaterial(TelDataList[Level - 100][i * 3], TelDataList[Level - 100][i * 3 + 1], TeleportersList[Level - 100][i * 4 + 1], (int32)TelDataList[Level - 100][i * 3 + 2], TeleportersList[Level - 100][i * 4 + 2], TeleportersList[Level - 100][i * 4 + 3]);
					TeleportersArray.Add(GetWorld()->SpawnActor<ATeleporter>(TelAndBombsList[Level - 100]->TeleportersList[i * 4], FRotator::ZeroRotator));
					//TheTeleportersArray[i]->RepositionTeleportersAndApplyMaterial(TelAndBombsList[Level - 100]->TelDataList[i * 3], TelAndBombsList[Level - 100]->TelDataList[i * 3 + 1], TelAndBombsList[Level - 100]->TeleportersList[i * 4 + 1], (int32)TelAndBombsList[Level - 100]->TelDataList[i * 3 + 2], TelAndBombsList[Level - 100]->TeleportersList[i * 4 + 2], TelAndBombsList[Level - 100]->TeleportersList[i * 4 + 3]);
					if (ATeleporter* Tel = Cast<ATeleporter>(TeleportersArray[i]))
					{
						Tel->RepositionTeleportersAndApplyMaterial(TelAndBombsList[Level - 100]->TelDataList[i * 3], TelAndBombsList[Level - 100]->TelDataList[i * 3 + 1], TelAndBombsList[Level - 100]->TeleportersList[i * 4 + 1], (int32)TelAndBombsList[Level - 100]->TelDataList[i * 3 + 2], TelAndBombsList[Level - 100]->TeleportersList[i * 4 + 2], TelAndBombsList[Level - 100]->TeleportersList[i * 4 + 3]);
					}
				}
			}
		}
	}
}

#pragma endregion


void AGameplayGameMode::ResetGameData()
{
	for (int32 i = 0; i < JumpyFrogs::MaxLevels + 1; ++i)
	{
		HighScoreArray[i] = 0; //Set all levels highscore to 0, then we load in if savefile exists
	}

	UnlockedArray[0] = false;
	for (int32 i = 1; i < JumpyFrogs::MaxLevels + 1; ++i)
	{
		UnlockedArray[i] = true; //change to true to make save system work properly
	}
	//NumGemsCollected = 43;
	//PlayerLocation = FVector(448.0f, 672.0f, 278.0f);
	//AchievementsArray.Add(FRotator(448.0f, 672.0f, 278.0f));
	//FString Path = FPaths::GameDir();
	SaveGameDataToFile(); //SaveGameDataToFile("C:\\JumpyFrogsSaves\\SaveData\\jumpyfrogs.save");
	AchievementsArray = { false,false,false,false,false,false,false,false,false,false,false,false,false,false,false,false };
	//TODO: here you should add the order to also delete achievements from the game center and or google play
}


void AGameplayGameMode::LoadLevel_Implementation()
{

	/*UJumpyFrogsGameInstance* GameInstanceReference = Cast<UJumpyFrogsGameInstance>(GetWorld()->GetGameInstance());
	GameInstanceReference->Level = LevelNumber;*/
	LoadMap();
}
void AGameplayGameMode::CastWizardFrogSpell_Implementation(AActor* WizardFrog)
{

	AWizardFrog* TheWizardFrog = Cast<AWizardFrog>(WizardFrog);
	if (TheWizardFrog)
	{
		TheWizardFrog->CastSpell();

		FTimerHandle TimerHandle;
		FTimerDelegate Delegate;
		Delegate.BindUObject(this, &AGameplayGameMode::SpawnWaterSpell, WizardFrog);// , (AActor*)TelShadow);
		GetWorld()->GetTimerManager().SetTimer(TimerHandle, Delegate, 2.f, false);

	}

}
void AGameplayGameMode::SpawnWaterSpell(AActor* FrogWizard)//, FVector MoveToLoc)
{
	if (NiagaraSpawnerWPtr.IsValid())
	{
		FVector SpawnLoc = FrogWizard->GetActorLocation();
		INiagaraSpawnInterface::Execute_SpawnNiagara(NiagaraSpawnerWPtr.Get(), ENiagaraFX::WaterMagicBuff, SpawnLoc);
		SpawnLoc.Z += 50.f;
		INiagaraSpawnInterface::Execute_SpawnNiagara(NiagaraSpawnerWPtr.Get(), ENiagaraFX::WaterMagic, SpawnLoc);
		//INiagaraSpawnInte-rface::Execute_SpawnNiagara(NiagaraSpawnerWPtr.Get(), ENiagaraFX::WaterMagic, FrogLoc);

		//FTimerHandle TimerHandle;
		//FTimerDelegate Delegate;
		//Delegate.BindUObject(this, &AGameplayGameMode::FrogsTeleportOut, FrogWizard);// , (AActor*)TelShadow);
		//GetWorld()->GetTimerManager().SetTimer(TimerHandle, Delegate, 2.0f, false);
	}

	/*if (GameplayPlayerController* PC = Cast<GameplayPlayerController>(GetWorld()->GetFirstPlayerController()))
	{
		PC->ResetVizualizer();
	}*/

}
//void AGameplayGameMode::TeleportFrogs(AActor* FrogWizard)//, FVector MoveToLoc)
//{
//
//
//}
void AGameplayGameMode::FrogsTeleportOut_Implementation(AActor* FrogWizard)//, FVector MoveToLoc)
{
	//find all frogs in the circle
	FVector SpawnLoc = FrogWizard->GetActorLocation();
	TArray<AActor*> FrogsToTeleport = GetFrogsInRadius(SpawnLoc, 300.f);
	FrogsToTeleport.Remove(FrogWizard);
	if (NiagaraSpawnerWPtr.IsValid())
	{
		for (AActor* Frog : FrogsToTeleport)
		{
			FVector FrogLoc = Frog->GetActorLocation();
			INiagaraSpawnInterface::Execute_SpawnNiagara(NiagaraSpawnerWPtr.Get(), ENiagaraFX::TeleportOut, FrogLoc);
			INiagaraSpawnInterface::Execute_SpawnNiagara(NiagaraSpawnerWPtr.Get(), ENiagaraFX::JustBubbles, FrogLoc);
			FrogsArray.Remove(Frog);
			Frog->Destroy();
			AddSlot(FVector2D(FrogLoc.X, FrogLoc.Y));
		}
		INiagaraSpawnInterface::Execute_SpawnNiagara(NiagaraSpawnerWPtr.Get(), ENiagaraFX::TeleportOutWizardSpell, SpawnLoc);
		INiagaraSpawnInterface::Execute_SpawnNiagara(NiagaraSpawnerWPtr.Get(), ENiagaraFX::JustBubbles, SpawnLoc);
		FrogsArray.Remove(FrogWizard);
		FrogWizard->Destroy();
		AddSlot(FVector2D(SpawnLoc.X, SpawnLoc.Y));
	}
	ContinueGame();
}

//TArray<AActor*> GetActorsInRadius(const TArray<AActor*>& Actors, const FVector& Center, float Radius)
TArray<AActor*> AGameplayGameMode::GetFrogsInRadius(const FVector& Center, float Radius)
{
	TArray<AActor*> Result;
	const float RadiusSquared = Radius * Radius;

	for (AActor* Frog : FrogsArray)
	{
		if (!Frog) continue;

		const float DistSquared = FVector::DistSquared(Frog->GetActorLocation(), Center);

		if (DistSquared <= RadiusSquared)
		{
			Result.Add(Frog);
		}
	}
	return Result;
}

void AGameplayGameMode::LoadMap()
{
	/*UJumpyFrogsGameInstance* GI = (UJumpyFrogsGameInstance*)GetWorld()->GetGameInstance();
	int32 Level = 1;
	if (GI)
	{
		Level = 1;
		TArray<FLevelsDataList*> SpawnLevelsList;
		//TArray<FTelAndBombsDataList*> TelAndBombsList;
		SpawnLevelsDT->GetAllRows<FLevelsDataList>("Some Debug Message String if Fails", SpawnLevelsList);
		//TelAndBombsDT->GetAllRows<FTelAndBombsDataList>("Some Debug Message String if Fails", TelAndBombsList);
		UE_LOG(LogTemp, Warning, TEXT("LOAD LEVEL: %s"), *FString::FromInt(Level));
		UGameplayStatics::OpenLevel(this, FName(*(GetWorld()->GetName())), false);

	}
	else
	{
		UE_LOG(LogTemp, Warning, TEXT("LoadMap()->UJumpyFrogsGameInstance is not valid!"));
	}*/
	if (UObject* GI = (UObject*)GetWorld()->GetGameInstance())
	{
		if (GI->Implements<UJumpyFrogsGameInstanceInterface>())
		{
			//if (!IJumpyFrogsGameInstanceInterface::Execute_LoadPlayerData(GI))
			//UJumpyFrogsGameInstance* GI = (UJumpyFrogsGameInstance*)GetWorld()->GetGameInstance();
			IJumpyFrogsGameInstanceInterface::Execute_LoadPlayerData(GI);
			int32 Level = 1;
			Level = 1;
			TArray<FLevelsDataList*> SpawnLevelsList;
			//TArray<FTelAndBombsDataList*> TelAndBombsList;
			SpawnLevelsDT->GetAllRows<FLevelsDataList>("Some Debug Message String if Fails", SpawnLevelsList);
			//TelAndBombsDT->GetAllRows<FTelAndBombsDataList>("Some Debug Message String if Fails", TelAndBombsList);
			UE_LOG(LogTemp, Warning, TEXT("LOAD LEVEL: %s"), *FString::FromInt(Level));
			UGameplayStatics::OpenLevel(this, FName(*(GetWorld()->GetName())), false);

		}
		else
		{
			UE_LOG(LogTemp, Warning, TEXT("LoadMap()->UJumpyFrogsGameInstance is not valid!"));
		}
	}
}
//	UGameplayStatics::OpenLevel(this, FName(*(GetWorld()->GetName())), false);
//  UGameplayStatics::OpenLevel(this, FName(*(GetWorld()->GetName() + "?listen?game=AGameplayGameMode ")), false);

void AGameplayGameMode::SetAudioPlayerWPtr()
{
	// Find the AudioPlayer actor and store a reference to it
	//UObject* AudioPlayer = Cast<UObject>(UGameplayStatics::GetActorOfClass(GetWorld(), AAudioPlayer::StaticClass()));
	UObject* AudioPlayer = UGameplayStatics::GetActorOfClass(GetWorld(), AAudioPlayer::StaticClass());
	if (AudioPlayer)
	{
		AudioPlayerWPtr = AudioPlayer;
		UE_LOG(LogTemp, Warning, TEXT("SetAudioPlayerWPtr() Called"));
	}
}
void AGameplayGameMode::SetNiagaraSpawnerWPtr()
{
	// Find the ParticleSpawner actor and store a reference to it
	//UObject* ParticleSpawner = Cast<UObject>(UGameplayStatics::GetActorOfClass(GetWorld(), AAudioPlayer::StaticClass()));
	UObject* ParticleSpawner = UGameplayStatics::GetActorOfClass(GetWorld(), ANiagaraSpawner::StaticClass());
	if (ParticleSpawner)
	{
		NiagaraSpawnerWPtr = ParticleSpawner;
		UE_LOG(LogTemp, Warning, TEXT("SetNiagaraSpawnerWPtr() Called"));
	}
}
//
//void AGameplayGameMode::SavePlayerData()
//{
//	TObjectPtr<UJumpyFrogsSaveGame> CurrentSaveGame = Cast<UJumpyFrogsSaveGame>(UGameplayStatics::CreateSaveGameObject(UJumpyFrogsSaveGame::StaticClass()));
//	
//	if (CurrentSaveGame)
//	{
//		UJumpyFrogsGameInstance* GI = Cast<UJumpyFrogsGameInstance>(GetWorld()->GetGameInstance());
//		if (!GI) return;
//
//		GI->SetSaveCount(CurrentSaveGame->SaveCount + 1);
//		GI->SetLastSaveTime(FDateTime::UtcNow());  //FDateTime::Now(); /#include "CoreMinimal.h"
//
//		CurrentSaveGame->SaveVersion = JumpyFrogs::SaveVersion;
//		CurrentSaveGame->SaveCount = GI->GetSaveCount();
//		CurrentSaveGame->LastSaveTime = GI->GetLastSaveTime();
//
//		CurrentSaveGame->bSoundOn = GI->GetIsSoundOn();
//		CurrentSaveGame->Language = GI->GetLanguage();
//		CurrentSaveGame->AchievementsArray = GI->GetAchievementsArray();
//		CurrentSaveGame->UnlockedArray = GI->GetUnlockedArray();
//		CurrentSaveGame->HighScoreArray = GI->GetHighScoreArray();
//		
//		UGameplayStatics::SaveGameToSlot(CurrentSaveGame, TEXT("JumpyFrogsSave"), 0);
//	}
//}