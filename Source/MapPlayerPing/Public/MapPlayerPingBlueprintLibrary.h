#pragma once

#include "CoreMinimal.h"
#include "Kismet/BlueprintFunctionLibrary.h"
#include "MapPlayerPingBlueprintLibrary.generated.h"

class AFGPlayerController;

/**
 * Small bridge to Satisfactory's native attention-ping implementation.
 *
 * The caller must provide a normalized map coordinate in the same coordinate
 * space expected by AFGPlayerController::SpawnAttentionPingFrom2DLoc.
 */
UCLASS()
class MAPPLAYERPING_API UMapPlayerPingBlueprintLibrary : public UBlueprintFunctionLibrary
{
	GENERATED_BODY()

public:
	UFUNCTION(BlueprintCallable, Category = "Map Player Ping")
	static bool SpawnNativeAttentionPing(AFGPlayerController* PlayerController, FVector2D NormalizedMapLocation);
};
