// Copyright(c) 2011-2026 Jurij Gantar. All Rights Reserved.

#pragma once

#include "CoreMinimal.h"
#include "Controllers/JumpyFrogsPlayerController.h"
#include "InputActionValue.h"
#include "SharedData.h"
#include "GameplayPlayerController.generated.h"


/**
 * 
 */


class AJumpVisualizer;
class UInputAction;
class UInputMappingContext;

UCLASS()
class JUMPYFROGS_API AGameplayPlayerController : public AJumpyFrogsPlayerController
{
	GENERATED_BODY()

	AGameplayPlayerController();

public:

	void EnableDisableInput(const bool bDisabled);
	void MouseOrTouchEnd();
	void ResetVizualizer();

protected:

	void SetupInputComponent() override;

	void BeginPlay() override;

	void UpdateTouchOrClick();
	void UpdateJumpVisualizer();


	UPROPERTY(EditAnywhere, Category = "Input")
	UInputAction* IA_MouseClick;
	UPROPERTY(EditAnywhere, Category = "Input")
	UInputAction* IA_MouseRelease;
	UPROPERTY(EditAnywhere, Category = "Input")
	UInputAction* IA_TouchStart;
	UPROPERTY(EditAnywhere, Category = "Input")
	UInputAction* IA_TouchEnd;

	UPROPERTY(EditAnywhere, BlueprintReadOnly, Category = Input, meta = (AllowPrivateAccess = "true"))
	UInputMappingContext* IMC_Default_MappingContext;



	bool CheckIfFrogAlreadyAdded(const FVector InFrogLoc);

	void ResetClickCount();

	void OnMouseClicked();
	void OnMousePulse();
	void OnMouseReleased();



	void OnTouchStart(const FInputActionValue& Value);
	void OnTouchPulse(const FInputActionValue& Value);
	//void OnTouchEnd(const FInputActionValue& Value);

	void OnTouchCanceled(const FInputActionValue& Value);


	//const bool IsTeleporterAlreadyMarked(const FVector TeleporterLoc);
	bool bWasRecentlyClicked = false;
	const bool IsSlotAlreadyMarked(const FVector SlotLoc);

	TArray<FVector> JumpPathLocations;
	//TArray<UObject*> MarkedSlots;

	TArray<FVector> MarkedSlots;
	//TMap<FVector, ESlotType> MappedJumps;

	//TArray<FVector> MarkedTeleporters;
	TArray<FVector> FrogsToRemoveLocations;

	UObject* SelectedFrog;
	AJumpVisualizer* JumpVisualizer = nullptr;
	bool bTeleporterAdded = false;
};
