#include "MapPlayerPingGameInstanceModule.h"

#include "MapPlayerPingInputProcessor.h"
#include "Framework/Application/SlateApplication.h"
#include "Engine/Engine.h"

void UMapPlayerPingGameInstanceModule::DispatchLifecycleEvent(const ELifecyclePhase Phase)
{
	Super::DispatchLifecycleEvent(Phase);

	if (Phase == ELifecyclePhase::POST_INITIALIZATION)
	{
		RegisterInputProcessor();
	}
}

void UMapPlayerPingGameInstanceModule::RegisterInputProcessor()
{
	// UI and Slate do not exist on a dedicated server.
	if (IsRunningDedicatedServer() || !FSlateApplication::IsInitialized() || InputProcessor.IsValid())
	{
		return;
	}

	InputProcessor = MakeShared<FMapPlayerPingInputProcessor>();
	FSlateApplication::Get().RegisterInputPreProcessor(InputProcessor, 0);
}

void UMapPlayerPingGameInstanceModule::UnregisterInputProcessor()
{
	if (InputProcessor.IsValid() && FSlateApplication::IsInitialized())
	{
		FSlateApplication::Get().UnregisterInputPreProcessor(InputProcessor);
	}
	InputProcessor.Reset();
}

void UMapPlayerPingGameInstanceModule::BeginDestroy()
{
	UnregisterInputProcessor();
	Super::BeginDestroy();
}
