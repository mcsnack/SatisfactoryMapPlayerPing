#include "MapPlayerPingGameInstanceModule.h"

#include "MapPlayerPingInputProcessor.h"
#include "Framework/Application/SlateApplication.h"
#include "Engine/Engine.h"
#include "Logging/LogMacros.h"

DEFINE_LOG_CATEGORY_STATIC(LogMapPlayerPingModule, Log, All);

UMapPlayerPingGameInstanceModule::UMapPlayerPingGameInstanceModule()
{
	// SML discovers C++ root modules through this flag. Without it, the
	// module class exists but is never bootstrapped automatically.
	bRootModule = true;
}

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
	if (!FSlateApplication::Get().RegisterInputPreProcessor(InputProcessor, 0))
	{
		UE_LOG(LogMapPlayerPingModule, Warning, TEXT("Could not register the map ping input processor."));
		InputProcessor.Reset();
		return;
	}

	UE_LOG(LogMapPlayerPingModule, Log, TEXT("Map ping input observer registered."));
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
