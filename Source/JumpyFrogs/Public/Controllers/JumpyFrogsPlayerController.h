// Copyright(c) 2011-2026 Jurij Gantar. All Rights Reserved.

#pragma once

#include "CoreMinimal.h"
#include "GameFramework/PlayerController.h"
#include "JumpyFrogsPlayerController.generated.h"

/**
 * 
 */

UCLASS(Abstract)
class JUMPYFROGS_API AJumpyFrogsPlayerController : public APlayerController
{
	GENERATED_BODY()

//public:
//	AJumpyFrogsPlayerController();

public:
	virtual void ProcessTouchHitResult(const FInputDeviceId DeviceId, uint32 Handle, ETouchType::Type Type, const FVector2D& TouchLocation, const FHitResult& HitResult, const bool bHit) override;
	
protected:
	void BeginPlay() override;
};
