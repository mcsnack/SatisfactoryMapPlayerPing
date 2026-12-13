#include "MapPlayerPingBlueprintLibrary.h"

#include "FGPlayerController.h"

bool UMapPlayerPingBlueprintLibrary::SpawnNativeAttentionPing(
	AFGPlayerController* PlayerController,
	const FVector2D NormalizedMapLocation)
{
	if (!IsValid(PlayerController) || !PlayerController->IsLocalController())
	{
		return false;
	}

	// Reuse the game's native ping path. The game maps this normalized
	// coordinate to world bounds and performs its normal server/replication flow.
	PlayerController->SpawnAttentionPingFrom2DLoc(NormalizedMapLocation);
	return true;
}
