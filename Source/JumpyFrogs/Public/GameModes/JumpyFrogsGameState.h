// Copyright(c) 2011-2026 Jurij Gantar. All Rights Reserved.

#pragma once

#include "CoreMinimal.h"
#include "GameFramework/GameStateBase.h"
#include "JumpyFrogsGameState.generated.h"

/**
 * 
 */
UCLASS()
class JUMPYFROGS_API AJumpyFrogsGameState : public AGameStateBase
{
	GENERATED_BODY()
	
private:

    FVector2D LastDrawCanvasSize = FVector2D::ZeroVector;
public:
    // TODO: Re-enable Canvas-size fallback if GetViewportSize()
    FVector2D GetLastDrawCanvasSize() const
    {
        return LastDrawCanvasSize;
    }
    void SetLastDrawCanvasSize(FVector2D LatestDrawCanvasSize)
    {
        LastDrawCanvasSize = LatestDrawCanvasSize;
    }
};
