// Copyright(c) 2011-2026 Jurij Gantar. All Rights Reserved.


#include "Controllers/JumpyFrogsPlayerController.h"
//#include "Engine/HitResult.h"
#include "Engine/World.h"
#include "Engine/Engine.h"
#include "GameModes/JumpyFrogsGameState.h"
#include "Engine/GameViewportClient.h"
#include "Kismet/GameplayStatics.h"
#include "Camera/CameraActor.h"

//AJumpyFrogsPlayerController::AJumpyFrogsPlayerController()
//{
//    bShowMouseCursor = true;       // Show the cursor
//    bEnableClickEvents = true;     // Enable OnClicked events
//    bEnableTouchEvents = true;
//
//}

void AJumpyFrogsPlayerController::BeginPlay()
{
    Super::BeginPlay();
    UE_LOG(LogTemp, Warning, TEXT("AJumpyFrogsPlayerController BeginPlay, setting camera view"));

    AActor* MenuCamera = UGameplayStatics::GetActorOfClass(GetWorld(), ACameraActor::StaticClass());
    if (MenuCamera)
    {
        SetViewTarget(MenuCamera);
    }
}

//void AJumpyFrogsPlayerController::BeginPlay()
//{
//    Super::BeginPlay();
//    if (UEnhancedInputLocalPlayerSubsystem* Subsystem = ULocalPlayer::GetSubsystem<UEnhancedInputLocalPlayerSubsystem>(this->GetLocalPlayer()))
//{
//    if (!IMC_Default_MappingContext) return;
//    Subsystem->AddMappingContext(IMC_Default_MappingContext, 0);
//    /* if (!IMC_Hands_MappingContext) return;
//        Subsystem->AddMappingContext(IMC_Hands_MappingContext, 1);*/
//}
//  
//}



void AJumpyFrogsPlayerController::ProcessTouchHitResult(const FInputDeviceId DeviceId, uint32 Handle, ETouchType::Type Type, const FVector2D& TouchLocation, const FHitResult& HitResult, const bool bHit)
{
    FVector2D AdjustedLocation = TouchLocation;

    // Apply coordinate correction here, once established.
   /* UE_LOG(LogTemp, Warning,
        TEXT("TouchLocation: X=%f Y=%f"),
        TouchLocation.X,
        TouchLocation.Y);
    if (GEngine)
    {
        GEngine->AddOnScreenDebugMessage(
            123,
            5.0f,
            FColor::Yellow,
            FString::Printf(
                TEXT("Touch: X=%.1f Y=%.1f"),
                TouchLocation.X,
                TouchLocation.Y
            )
        );
    }*/

    AJumpyFrogsGameState* GameState = GetWorld()->GetGameState<AJumpyFrogsGameState>();

    if (GetHUD() && GameState)
    {
        const FVector2D CanvasSize = GameState ? GameState->GetLastDrawCanvasSize() : FVector2D::ZeroVector;

        FVector2D ViewportSize = FVector2D::ZeroVector;
        if (GEngine && GEngine->GameViewport)
        {
            GEngine->GameViewport->GetViewportSize(ViewportSize);
        }
       /* GEngine->AddOnScreenDebugMessage(126, 5.0f, FColor::Yellow, FString::Printf(TEXT("CanvasSize: %s"), *CanvasSize.ToString()));
        GEngine->AddOnScreenDebugMessage(127, 5.0f, FColor::Yellow, FString::Printf(TEXT("ViewportSize: %s"), *ViewportSize.ToString()));
        UE_LOG(LogTemp, Warning,
            TEXT("TOUCH RAW: X=%.2f Y=%.2f | Viewport: %.2f x %.2f | Canvas: %.2f x %.2f"),
            TouchLocation.X,
            TouchLocation.Y,
            ViewportSize.X,
            ViewportSize.Y,
            CanvasSize.X,
            CanvasSize.Y
        );*/

        if (ViewportSize != CanvasSize)
        {
            double Offset = (ViewportSize.X - CanvasSize.X) * 0.5f;
            AdjustedLocation.X = TouchLocation.X - Offset;
            double OffsetY = ViewportSize.Y - CanvasSize.Y;
            AdjustedLocation.Y = TouchLocation.Y + OffsetY;
            //GEngine->AddOnScreenDebugMessage(124, 5.0f, FColor::Yellow, FString::Printf(TEXT("InputTouch : ViewportSize.Y != CanvasSize.Y")));
        }
       /* UE_LOG(LogTemp, Warning,
            TEXT("HUD TOUCH: Raw=(%.2f, %.2f) Adjusted=(%.2f, %.2f)"),
            TouchLocation.X,
            TouchLocation.Y,
            AdjustedLocation.X,
            AdjustedLocation.Y
        );*/
    }
    Super::ProcessTouchHitResult(DeviceId, Handle, Type, AdjustedLocation, HitResult, bHit);
}
