// Copyright(c) 2011-2026 Jurij Gantar. All Rights Reserved.

#pragma once

#include "CoreMinimal.h"
#include "Controllers/JumpyFrogsPlayerController.h"
#include "MainMenuPlayerController.generated.h"

/**
 * 
 */
UCLASS()
class JUMPYFROGS_API AMainMenuPlayerController : public AJumpyFrogsPlayerController
{
	GENERATED_BODY()
	
	AMainMenuPlayerController();

protected:

	// Called when the game starts or when spawned
	//virtual void BeginPlay() override;
};
