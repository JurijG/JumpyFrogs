// Copyright(c) 2011-2026 Jurij Gantar. All Rights Reserved.


#include "Controllers/MainMenuPlayerController.h"
#include "Kismet/GameplayStatics.h"
#include "Camera/CameraActor.h"
#include "Engine/Engine.h"
#include "Engine/GameViewportClient.h"
#include "UI/MainMenuHUD.h"
//#include "MainMenuGameMode.h"

AMainMenuPlayerController::AMainMenuPlayerController()
{
    bShowMouseCursor = true;       // Show the cursor
    bEnableClickEvents = true;     // Enable OnClicked events
    bEnableTouchEvents = true;
}
