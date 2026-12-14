//Copyright(c) 2011-2026 Jurij Gantar. All Rights Reserved.

#include "GameModes/JumpyFrogsGameMode.h"
//#include "Pawns/PlayerPawn.h"
//#include "Controllers/GameplayPlayerController.h"
//#include "UI/JumpyFrogsHUD.h"
//#include "UObject/ConstructorHelpers.h"
//
//#include "Actors/Frog.h"
//#include "Actors/WizardFrog.h"
//#include "Actors/Teleporter.h"
//#include "Actors/LilyPads.h"
//#include "Actors/EmptySlot.h"
//#include "Actors/Water.h"
//#include "GameInstances/JumpyFrogsGameInstance.h"
//
//#include "HAL/PlatformFilemanager.h"
//#include "Serialization/BufferArchive.h"
//
//#include "Interfaces/NiagaraSpawnInterface.h"
//
//#include "Engine/World.h"
//
//#include "Engine/Engine.h"
//
//#include "TimerManager.h"
//#include "Audio/AudioPlayer.h"
//#include "Effects/NiagaraSpawner.h"
//#include "Engine/DataTable.h"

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
//#include "Components/AudioComponent.h"
//#include "Kismet/GameplayStatics.h"
#include "Runtime/Engine/Classes/Components/ApplicationLifecycleComponent.h"
//#include "SharedData.h"
//#include "Actors/LilyPad.h"
//#include "GameModes/JumpyFrogsGameState.h"

AJumpyFrogsGameMode::AJumpyFrogsGameMode()
{
	Lifecycle = CreateDefaultSubobject<UApplicationLifecycleComponent>(TEXT("Lifecycle"));
	Lifecycle->SetActive(true);
}
void AJumpyFrogsGameMode::BeginPlay()
{
	Super::BeginPlay();
	Lifecycle->ApplicationWillEnterBackgroundDelegate.AddDynamic(this, &AJumpyFrogsGameMode::EnterBackground);
	Lifecycle->ApplicationWillDeactivateDelegate.AddDynamic(this, &AJumpyFrogsGameMode::EnterBackground);
	Lifecycle->ApplicationHasReactivatedDelegate.AddDynamic(this, &AJumpyFrogsGameMode::EnterForeground);
	Lifecycle->ApplicationHasEnteredForegroundDelegate.AddDynamic(this, &AJumpyFrogsGameMode::EnterForeground);
}
void AJumpyFrogsGameMode::EndPlay(const EEndPlayReason::Type EndPlayReason)
{
	if (Lifecycle)
	{
		Lifecycle->ApplicationWillEnterBackgroundDelegate.RemoveDynamic(
			this, &AJumpyFrogsGameMode::EnterBackground);

		Lifecycle->ApplicationWillDeactivateDelegate.RemoveDynamic(
			this, &AJumpyFrogsGameMode::EnterBackground);

		Lifecycle->ApplicationHasReactivatedDelegate.RemoveDynamic(
			this, &AJumpyFrogsGameMode::EnterForeground);

		Lifecycle->ApplicationHasEnteredForegroundDelegate.RemoveDynamic(
			this, &AJumpyFrogsGameMode::EnterForeground);
	}

	Super::EndPlay(EndPlayReason);
}
#pragma region DeviceEvents
void AJumpyFrogsGameMode::EnterBackground()
{
	APlayerController* const MyPlayer = Cast<APlayerController>(GEngine->GetFirstLocalPlayerController(GetWorld()));
	if (MyPlayer != NULL)
	{
		MyPlayer->SetPause(true);
	}
}
void AJumpyFrogsGameMode::EnterForeground()
{
	APlayerController* const MyPlayer = Cast<APlayerController>(GEngine->GetFirstLocalPlayerController(GetWorld()));
	if (MyPlayer != NULL)
	{
		MyPlayer->SetPause(false);
	}
}
#pragma endregion
