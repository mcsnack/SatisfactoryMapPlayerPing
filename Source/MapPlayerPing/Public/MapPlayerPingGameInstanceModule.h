#pragma once

#include "CoreMinimal.h"
#include "Module/GameInstanceModule.h"
#include "MapPlayerPingGameInstanceModule.generated.h"

class FMapPlayerPingInputProcessor;

/** Registers the local-only Slate input observer. */
UCLASS()
class MAPPLAYERPING_API UMapPlayerPingGameInstanceModule : public UGameInstanceModule
{
	GENERATED_BODY()

public:
	UMapPlayerPingGameInstanceModule();

	virtual void DispatchLifecycleEvent(ELifecyclePhase Phase) override;
	virtual void BeginDestroy() override;

private:
	void RegisterInputProcessor();
	void UnregisterInputProcessor();

	TSharedPtr<FMapPlayerPingInputProcessor> InputProcessor;
};
