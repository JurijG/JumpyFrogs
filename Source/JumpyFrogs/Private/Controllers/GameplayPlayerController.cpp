// Copyright(c) 2011-2026 Jurij Gantar. All Rights Reserved.


#include "Controllers/GameplayPlayerController.h"
#include "InputAction.h"
#include "InputActionValue.h"
#include "EnhancedInputComponent.h"
//#include "EnhancedInputComponent.h"
#include "EnhancedInputSubsystems.h"
#include "InputMappingContext.h"
#include "Actors/JumpVisualizer.h"
#include "Interfaces/FrogInterface.h"
#include "Interfaces/EmptySlotInterface.h"
#include "Interfaces/GameplayGameModeInterface.h"
#include "Interfaces/TeleporterInterface.h"
#include "SharedData.h"

#include "Engine/HitResult.h"
#include "Engine/World.h"
#include "TimerManager.h"
#include "Engine/LocalPlayer.h"
#include "Components/PrimitiveComponent.h"
#include "UObject/ConstructorHelpers.h"
#include "GameModes/JumpyFrogsGameState.h"

#include "UI/GameplayHUD.h"
#include "Engine/Engine.h"
#include "Engine/GameViewportClient.h"

#include "Kismet/GameplayStatics.h"
#include "Camera/CameraActor.h"

// Script / EnhancedInput.InputMappingContext'/Game/IA_DefaultMappingContext.IA_DefaultMappingContext'
// Script / EnhancedInput.InputAction'/Game/IA_MouseClick.IA_MouseClick'
// Script / EnhancedInput.InputAction'/Game/IA_MouseRelease.IA_MouseRelease'

///Script/EnhancedInput.InputAction'/Game/Input/IA_TouchEnd.IA_TouchEnd'
// Script / EnhancedInput.InputAction'/Game/Input/IA_TouchStart.IA_TouchStart'

AGameplayPlayerController::AGameplayPlayerController()
{
    bShowMouseCursor = true;       // Show the cursor
    bEnableClickEvents = true;     // Enable OnClicked events

    bEnableTouchEvents = true;

    //bEnableMouseOverEvents = true; // Enable hover events

    struct FConstructorStatics
    {
        ConstructorHelpers::FObjectFinderOptional<UInputMappingContext> IMC_DefaultObj;
        ConstructorHelpers::FObjectFinderOptional<UInputAction> IA_MouseClickObj;
        ConstructorHelpers::FObjectFinderOptional<UInputAction> IA_MouseReleaseObj;
        ConstructorHelpers::FObjectFinderOptional<UInputAction> IA_TouchStartObj;
        ConstructorHelpers::FObjectFinderOptional<UInputAction> IA_TouchEndObj;
        FConstructorStatics()
            : IMC_DefaultObj(TEXT("/Game/Input/IA_DefaultMappingContext"))
            , IA_MouseClickObj(TEXT("InputAction'/Game/Input/IA_MouseClick'"))
            , IA_MouseReleaseObj(TEXT("/Game/Input/IA_MouseRelease"))
            , IA_TouchStartObj(TEXT("/Game/Input/IA_TouchStart"))
            , IA_TouchEndObj(TEXT("/Game/Input/IA_TouchEnd"))
        {
        }
    };
    static FConstructorStatics ConstructorStatics;

    if (ConstructorStatics.IA_MouseClickObj.Succeeded())
    {

        IA_MouseClick = ConstructorStatics.IA_MouseClickObj.Get();
    }
    if (ConstructorStatics.IA_MouseReleaseObj.Succeeded())
    {
        IA_MouseRelease = ConstructorStatics.IA_MouseReleaseObj.Get();
    }
    if (ConstructorStatics.IA_TouchStartObj.Succeeded())
    {
        IA_TouchStart = ConstructorStatics.IA_TouchStartObj.Get();
    }
    if (ConstructorStatics.IA_TouchEndObj.Succeeded())
    {
        IA_TouchEnd = ConstructorStatics.IA_TouchEndObj.Get();
    }
    if (ConstructorStatics.IMC_DefaultObj.Succeeded())
    {
        IMC_Default_MappingContext = ConstructorStatics.IMC_DefaultObj.Get();
    }
}

void AGameplayPlayerController::SetupInputComponent()
{
    Super::SetupInputComponent();

    /*InputComponent->BindAction("LeftClick", IE_Pressed, this, &AGameplayPlayerController::OnClicked);
    InputComponent->BindAction("LeftClick", IE_Released, this, &AGameplayPlayerController::OnReleased);*/

    //InputComponent->BindTouch(IE_Pressed, this, &AGameplayPlayerController::OnTouchStart);
    //InputComponent->BindTouch(IE_Released, this, &AGameplayPlayerController::OnTouchEnd);

    if (UEnhancedInputComponent* EnhancedInput = Cast<UEnhancedInputComponent>(InputComponent))
    {
        EnhancedInput->BindAction(IA_MouseClick, ETriggerEvent::Started, this, &AGameplayPlayerController::OnMouseClicked);
        EnhancedInput->BindAction(IA_MouseClick, ETriggerEvent::Triggered, this, &AGameplayPlayerController::OnMousePulse);
        EnhancedInput->BindAction(IA_MouseRelease, ETriggerEvent::Completed, this, &AGameplayPlayerController::OnMouseReleased);

        EnhancedInput->BindAction(IA_TouchStart, ETriggerEvent::Started, this, &AGameplayPlayerController::OnTouchStart);
        EnhancedInput->BindAction(IA_TouchStart, ETriggerEvent::Triggered, this, &AGameplayPlayerController::OnTouchPulse);
        // EnhancedInput->BindAction(IA_TouchEnd, ETriggerEvent::Completed, this, &AGameplayPlayerController::OnTouchEnd);

         //EnhancedInput->BindAction(IA_TouchEnd, ETriggerEvent::Completed, this, &AGameplayPlayerController::OnTouchEnd);
        EnhancedInput->BindAction(IA_TouchEnd, ETriggerEvent::Canceled, this, &AGameplayPlayerController::OnTouchCanceled);

        // EnhancedInput->BindAction(IA_TouchStart, ETriggerEvent::Started, this, &AGameplayPlayerController::OnTouchStart);

        // EnhancedInput->BindAction(IA_TouchEnd, ETriggerEvent::Completed, this, &AGameplayPlayerController::OnTouchEnd);
    }

}

void AGameplayPlayerController::BeginPlay()
{
    Super::BeginPlay();
    UE_LOG(LogTemp, Warning, TEXT("TetromensionMenuPlayerController BeginPlay"));

   /* AActor* MenuCamera = UGameplayStatics::GetActorOfClass(GetWorld(), ACameraActor::StaticClass());
    if (MenuCamera)
    {
        SetViewTarget(MenuCamera);
    }*/
}

//void AGameplayPlayerController::BeginPlay()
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



void AGameplayPlayerController::UpdateTouchOrClick()
{
    UE_LOG(LogTemp, Warning, TEXT("UpdateTouchOrClick"));
    //if (!bMoveInAction)
    {
        FHitResult Hit;
        if (GetHitResultUnderCursor(ECC_Visibility, false, Hit))
        {
            if (AActor* HitActor = Hit.GetActor())
            {
                UE_LOG(LogTemp, Warning, TEXT("Hit: %s"), *HitActor->GetName());
                UWorld* World = GetWorld();
                if (World)
                {
                    if (HitActor->Implements<UFrogInterface>())
                    {
                        if (IFrogInterface::Execute_IsAWizard(HitActor) && bWasRecentlyClicked)
                        {
                            if (UObject* GM = (UObject*)GetWorld()->GetAuthGameMode())
                            {
                                if (GM->Implements<UGameplayGameModeInterface>())
                                {

                                    EnableDisableInput(true);
                                    IGameplayGameModeInterface::Execute_CastWizardFrogSpell(GM, HitActor);
                                    FTimerHandle rstvz;
                                    GetWorld()->GetTimerManager().SetTimer(rstvz, this, &AGameplayPlayerController::ResetVizualizer, 0.01f, false);
                                    //ResetVizualizer();
                                }
                            }
                        }
                        else
                        {
                            FTimerHandle ClickResetTimer;
                            GetWorld()->GetTimerManager().SetTimer(ClickResetTimer, this, &AGameplayPlayerController::ResetClickCount, 0.3f, false);
                            UE_LOG(LogTemp, Warning, TEXT("Double Click / Tap!"));
                            //GetWorld()->GetTimerManager().ClearTimer(ClickResetTimer);
                            bWasRecentlyClicked = true; // reset after detection
                        }

                        /* SelectedFrog = HitActor;
                         JumpVisualizer = GetWorld()->SpawnActor<AJumpVisualizer>(HitActor->GetActorLocation(), FRotator(0.0f, 0.f, 0.0f));
                         FVector StartLocation = JumpVisualizer->GetActorLocation();*/
                    }
                }
            }
        }
    }
}
void AGameplayPlayerController::UpdateJumpVisualizer()
{
    UE_LOG(LogTemp, Warning, TEXT("UpdateJumpVisualizer"));

    //if (!bMoveInAction)
    {
        FHitResult Hit;
        if (GetHitResultUnderCursor(ECC_Visibility, false, Hit))
        {
            if (AActor* HitActor = Hit.GetActor())
            {
                UE_LOG(LogTemp, Warning, TEXT("Hit: %s"), *HitActor->GetName());
                UWorld* World = GetWorld();
                if (World && !bTeleporterAdded)
                {
                    if (JumpVisualizer == nullptr)
                    {
                        if (HitActor->Implements<UFrogInterface>())
                        {
                            SelectedFrog = HitActor;
                            JumpVisualizer = GetWorld()->SpawnActor<AJumpVisualizer>(HitActor->GetActorLocation(), FRotator(0.0f, 0.f, 0.0f));
                            FVector StartLocation = JumpVisualizer->GetActorLocation();

                            JumpPathLocations.Empty();
                            JumpPathLocations.Add(StartLocation);
                            JumpPathLocations.Add(StartLocation);
                            JumpPathLocations.Add(StartLocation);
                        }
                    }
                    else
                    {
                        FVector StartOfCurve = JumpPathLocations[0];
                        FVector Midpoint = (StartOfCurve + Hit.Location) / 2.0f;
                        Midpoint.Z += FVector::Distance(StartOfCurve, Hit.Location) / 5.f;

                        JumpPathLocations[1] = Midpoint;
                        JumpPathLocations[2] = Hit.Location;

                        /*JumpPathLocations[JumpPathLocations.Num() - 1] = Hit.Location;*/
                        JumpVisualizer->SetTraceNiagaraVectorArray(JumpPathLocations);
                        if (HitActor->Implements<UEmptySlotInterface>())// || HitActor == SelectedFrog  //did we hit empty slot or selected frog
                        {
                            FVector SlotLocation = HitActor->GetActorLocation();
                            if (!IsSlotAlreadyMarked(SlotLocation))
                            {
                                if (UObject* GM = (UObject*)GetWorld()->GetAuthGameMode())
                                {
                                    if (GM->Implements<UGameplayGameModeInterface>())
                                    {
                                        //if we already have pre planned jump, get last marked slot location, so we take the previous Jump end location for next move, where frog will be located after jump is executed
                                        FVector StartLocation = MarkedSlots.Num() > 0 ? MarkedSlots[MarkedSlots.Num() - 1] : JumpVisualizer->GetActorLocation();
                                        //check if move is valid, if frog is in the inbetween position
                                        //UE_LOG(LogTemp, Warning, TEXT("Distance : %s"), *FString::SanitizeFloat(FVector::Distance(StartLocation, SlotLocation))); 
                                        //UE_LOG(LogTemp, Warning, TEXT("Distance from frog to emptyslot: %s"), *FString::SanitizeFloat(FVector::Distance(StartLocation, SlotLocation)));
                                        FVector MidLoc = (StartLocation + SlotLocation) / 2;
                                        if (FVector::Distance(StartLocation, SlotLocation) < 503.f && !CheckIfFrogAlreadyAdded(MidLoc))
                                        {
                                            if (IGameplayGameModeInterface::Execute_IsMoveValidCheck(GM, MidLoc))
                                            {
                                                MarkedSlots.Add(SlotLocation);
                                                // MappedJumps.Add(SlotLocation, ESlotType::Normal);
                                                FrogsToRemoveLocations.Add(MidLoc);
                                                JumpPathLocations[2] = SlotLocation;
                                                JumpVisualizer->AddDestinationRing(SlotLocation, JumpPathLocations);
                                                JumpPathLocations[0] = SlotLocation;
                                                JumpPathLocations[1] = SlotLocation;

                                                //JumpPathLocations[2] = SlotLocation;
                                                /*JumpPathLocations[JumpPathLocations.Num() - 1] = SlotLocation;
                                                JumpPathLocations.Add(SlotLocation);
                                                JumpPathLocations.Add(SlotLocation);*/

                                                //JumpVisualizer->SetTraceNiagaraVectorArray(JumpPathLocations);
                                            }
                                        }
                                    }
                                }
                            }
                        }
                        else if (HitActor->Implements<UTeleporterInterface>())
                        {


                            //UActorComponent* HitComponent = Hit.GetComponent();// ->GetWorldLocation()  Location();
                            USceneComponent* TelComponent = Cast<USceneComponent>(Hit.GetComponent());
                            if (TelComponent)
                            {
                                //FVector TeleporterLocation = TelComponent->GetComponentLocation();
                                bool bIsStart = ITeleporterInterface::Execute_IsThisStart((UObject*)HitActor, TelComponent);

                                FVector TelStart = ITeleporterInterface::Execute_GetStartLocation((UObject*)HitActor);
                                FVector TelEnd = ITeleporterInterface::Execute_GetEndLocation((UObject*)HitActor);
                                FVector Start = bIsStart ? TelStart : TelEnd;
                                FVector End = bIsStart ? TelEnd : TelStart;

                                //if (!IsTeleporterAlreadyMarked(Start))
                                {
                                    if (UObject* GM = (UObject*)GetWorld()->GetAuthGameMode())
                                    {
                                        if (GM->Implements<UGameplayGameModeInterface>())
                                        {
                                            //if we already have pre planned jump, get last marked slot location, so we take the previous Jump end location for next move, where frog will be located after jump is executed
                                            FVector StartLocation = MarkedSlots.Num() > 0 ? MarkedSlots[MarkedSlots.Num() - 1] : JumpVisualizer->GetActorLocation();
                                            //check if move is valid, if frog is in the inbetween position
                                            //UE_LOG(LogTemp, Warning, TEXT("Distance : %s"), *FString::SanitizeFloat(FVector::Distance(StartLocation, SlotLocation))); 
                                            //UE_LOG(LogTemp, Warning, TEXT("Distance from frog to emptyslot: %s"), *FString::SanitizeFloat(FVector::Distance(StartLocation, SlotLocation)));
                                            FVector MidLoc = (StartLocation + Start) / 2;
                                            if (FVector::Distance(StartLocation, Start) < 503.f && !CheckIfFrogAlreadyAdded(MidLoc))
                                            {
                                                if (IGameplayGameModeInterface::Execute_IsMoveValidCheck(GM, MidLoc))
                                                {
                                                    MarkedSlots.Add(Start);
                                                    // MarkedTeleporterLoc.Add(Start);
                                                    // MarkedTeleporterLoc.Add(End);

                                                     //MappedJumps.Add(Start, ESlotType::Teleporter);

                                                    FrogsToRemoveLocations.Add(MidLoc);
                                                    JumpPathLocations[2] = Start;
                                                    JumpVisualizer->AddDestinationRing(Start, JumpPathLocations);
                                                    //JumpVisualizer->AddDestinationRing(End, JumpPathLocations);

                                                /*    JumpPathLocations[0] = Start;
                                                    JumpPathLocations[1] = Start;*/

                                                    bTeleporterAdded = true;
                                                    JumpVisualizer->SetTraceNiagaraVectorArray(JumpPathLocations);
                                                    //JumpPathLocations[0] = End;
                                                    //JumpPathLocations[1] = End;

                                                    //JumpPathLocations[2] = SlotLocation;
                                                    /*JumpPathLocations[JumpPathLocations.Num() - 1] = SlotLocation;
                                                    JumpPathLocations.Add(SlotLocation);
                                                    JumpPathLocations.Add(SlotLocation);*/

                                                    //JumpVisualizer->SetTraceNiagaraVectorArray(JumpPathLocations);
                                                }
                                            }
                                        }
                                    }
                                }
                            }
                        }
                        //else
                        //{
                        //    FVector StartOfCurve = JumpPathLocations[0];
                        //    FVector Midpoint = (StartOfCurve + Hit.Location) / 2.0f;
                        //    Midpoint.Z += FVector::Distance(StartOfCurve, Hit.Location) / 5.f;

                        //    JumpPathLocations[1] = Midpoint;
                        //    FVector MouseLoc = Hit.Location;
                        //    MouseLoc.Z -= 50.f;
                        //    JumpPathLocations[2] = MouseLoc;

                        //    /*JumpPathLocations[JumpPathLocations.Num() - 1] = Hit.Location;*/
                        //    JumpVisualizer->SetTraceNiagaraVectorArray(JumpPathLocations);
                        //}
                    }
                }
            }
            else if (JumpVisualizer != nullptr && !bTeleporterAdded)
            {
                FVector Midpoint = (JumpPathLocations[0] + Hit.Location) / 2.0f;
                Midpoint.Z += FVector::Distance(JumpPathLocations[0], Hit.Location) / 5.f;

                JumpPathLocations[1] = Midpoint;
                JumpPathLocations[2] = Hit.Location;

                /*JumpPathLocations[JumpPathLocations.Num() - 1] = Hit.Location;*/
                JumpVisualizer->SetTraceNiagaraVectorArray(JumpPathLocations);
            }
        }
    }
    /*else if (JumpVisualizer != nullptr)
    {*/
    //float MouseX, MouseY;
    //if (GetMousePosition(MouseX, MouseY))
    //{
    //    UE_LOG(LogTemp, Warning, TEXT("Cursor Screen Position: X=%f Y=%f"), MouseX, MouseY);

    //    FVector ProjectedLoc = FVector(MouseX, MouseY, 200.f);
    //    FVector Midpoint = (JumpPathLocations[0] + ProjectedLoc) / 2.0f;
    //    Midpoint.Z += FVector::Distance(JumpPathLocations[0], ProjectedLoc) / 2.f;
    //    //Midpoint.Z = JumpPathLocations[1].Z;

    //    JumpPathLocations[1] = Midpoint;
    //    JumpPathLocations[2] = ProjectedLoc;
    //    /*JumpPathLocations[JumpPathLocations.Num() - 1] = Hit.Location;*/
    //    JumpVisualizer->SetTraceNiagaraVectorArray(JumpPathLocations);
    //}

    //FVector WorldLocation, WorldDirection;
    //if (DeprojectMousePositionToWorld(WorldLocation, WorldDirection))
    //{
    //    // WorldLocation = camera position
    //    // WorldDirection = ray from camera through cursor

    //    // Example: project onto a plane Z = 0
    //    float t = -WorldLocation.Z / WorldDirection.Z; // intersection with Z=0 plane
    //    FVector CursorWorld = WorldLocation + t * WorldDirection;
    //    WorldLocation.Z = 200.f;
    //    FVector Midpoint = (JumpPathLocations[0] + WorldLocation) / 2.0f;
    //    Midpoint.Z += FVector::Distance(JumpPathLocations[0], WorldLocation) / 2.f;
    //    //Midpoint.Z = JumpPathLocations[1].Z;

    //    JumpPathLocations[1] = Midpoint;
    //    JumpPathLocations[2] = WorldLocation;
    //    /*JumpPathLocations[JumpPathLocations.Num() - 1] = Hit.Location;*/
    //    JumpVisualizer->SetTraceNiagaraVectorArray(JumpPathLocations);
    //}
//}

}

bool AGameplayPlayerController::CheckIfFrogAlreadyAdded(const FVector InFrogLoc)
{
    for (const FVector& FrogLoc : FrogsToRemoveLocations)
    {
        if (InFrogLoc == FrogLoc)
        {
            return true;
        }
    }
    return false;
}
void AGameplayPlayerController::OnMouseClicked()
{
    UE_LOG(LogTemp, Warning, TEXT("OnMouseClicked"));
    UpdateTouchOrClick();
}
void AGameplayPlayerController::OnTouchStart(const FInputActionValue& Value)
{
    UE_LOG(LogTemp, Warning, TEXT("OnTouchBegin"));
    // Value.Get<bool>() returns true if pressed
    if (Value.Get<bool>())
    {
        FHitResult Hit;
        GetHitResultUnderFinger(ETouchIndex::Touch1, ECC_Visibility, false, Hit);
        if (Hit.GetActor())
        {
            UE_LOG(LogTemp, Warning, TEXT("Touch Start: %s"), *Hit.GetActor()->GetName());
            UpdateTouchOrClick();
        }
    }
}
void AGameplayPlayerController::ResetClickCount()
{
    bWasRecentlyClicked = false;
}
void AGameplayPlayerController::OnMousePulse()
{
    UE_LOG(LogTemp, Warning, TEXT("OnMousePulse"));
    UpdateJumpVisualizer();
}


void AGameplayPlayerController::OnMouseReleased()
{
    UE_LOG(LogTemp, Warning, TEXT("OnMouseReleased"));
    MouseOrTouchEnd();
}

void AGameplayPlayerController::MouseOrTouchEnd()
{
    //set all remaining slots bHasVisualizerRing to false;
   /* for (UObject* Slot : MarkedSlots)
    {
        if (!IsValid(Slot)) continue;
        IEmptySlotInterface::Execute_SetHasVisualizerRing(Slot, false);
    }*/
    //execute frog jump(s)
    if (SelectedFrog && MarkedSlots.Num() > 0)
    {
        EnableDisableInput(true);
        /* DisableInput(this);
         bMoveInAction = true;*/

         //IFrogInterface::Execute_Jump(SelectedFrog, MappedJumps, MarkedSlots);
        IFrogInterface::Execute_Jump(SelectedFrog, MarkedSlots);

        ////Spawn EmptySlots in places where frogs dissapear
        //if (UObject* GM = (UObject*)GetWorld()->GetAuthGameMode())
        //{
        //    if (GM->Implements<UGameplayGameModeInterface>())
        //    {
        //        IGameplayGameModeInterface::Execute_RemoveFrogsAndAddSlots(GM, JumpVisualizer->GetActorLocation(), MarkedSlots);
        //    }
        //}
    }
    ResetVizualizer();

}
void AGameplayPlayerController::ResetVizualizer()
{
    SelectedFrog = nullptr;
    bTeleporterAdded = false;
    MarkedSlots.Empty();
    FrogsToRemoveLocations.Empty();

    if (JumpVisualizer != nullptr)
    {
        JumpVisualizer->Destroy();
        JumpVisualizer = nullptr;
    }
}

void AGameplayPlayerController::OnTouchPulse(const FInputActionValue& Value)
{
    UE_LOG(LogTemp, Warning, TEXT("OnTouchPulse"));
    UpdateJumpVisualizer();
}
//void AGameplayPlayerController::OnTouchEnd(const FInputActionValue& Value)
//{
//    UE_LOG(LogTemp, Warning, TEXT("OnTouchEnd"));
//    MouseOrTouchEnd();
//}
void AGameplayPlayerController::OnTouchCanceled(const FInputActionValue& Value)
{
    UE_LOG(LogTemp, Warning, TEXT("OnTouchCanceled"));
    MouseOrTouchEnd();
}

void AGameplayPlayerController::EnableDisableInput(const bool bDisabled)
{
    if (UEnhancedInputLocalPlayerSubsystem* Subsystem = ULocalPlayer::GetSubsystem<UEnhancedInputLocalPlayerSubsystem>(this->GetLocalPlayer()))
    {
        if (!IMC_Default_MappingContext) return;
        if (bDisabled)
        {
            Subsystem->RemoveMappingContext(IMC_Default_MappingContext);
        }
        else
        {
            Subsystem->AddMappingContext(IMC_Default_MappingContext, 0);
        }
        /* if (!IMC_Hands_MappingContext) return;
            Subsystem->AddMappingContext(IMC_Hands_MappingContext, 1);*/
    }

}

//const bool AGameplayPlayerController::IsTeleporterAlreadyMarked(const FVector TeleporterLoc)
//{
//    return false;
//    for (const FVector& MarkedTeleporterLoc : MarkedTeleporters)
//    {
//        if (MarkedTeleporterLoc == TeleporterLoc)
//        {
//            if (TeleporterLoc != MarkedTeleporters[MarkedTeleporters.Num() - 1] && TeleporterLoc != MarkedTeleporters[MarkedTeleporters.Num() - 2])
//            {
//                return false;
//            }
//            return true;
//        }
//    }
//    return false;
//}
const bool AGameplayPlayerController::IsSlotAlreadyMarked(const FVector SlotLoc)
{
    for (const FVector& MarkedSlotLoc : MarkedSlots)
    {
        if (MarkedSlotLoc == SlotLoc)
        {
            if (SlotLoc != MarkedSlots[MarkedSlots.Num() - 1] && SlotLoc != MarkedSlots[MarkedSlots.Num() - 2])
            {
                return false;
            }
            return true;
        }
    }

    return false;
}
//
//bool AGameplayPlayerController::SpawnJumpVisualizer_Implementation()
//{
//    //World->SpawnActor<AActor>(ActorClass, Placeholder->GetActorLocation(), SpawnRotation);
//    //SpawnActor<ABomber>(FVector(1250.0f, 1000.f, 600.f), FRotator(0.0f, 0.f, 0.0f));
//    UWorld* World = GetWorld();
//    if (World)
//    {
//        VRTeleportVisualizer = GetWorld()->SpawnActor<AVRTeleportVisualizer>(FVector(0.0f, 0.0f, 0.0f), FRotator(0.0f, 0.f, 0.0f));
//        if (VRTeleportVisualizer)
//        {
//            return true;
//        }
//    }
//    return false;
//}
