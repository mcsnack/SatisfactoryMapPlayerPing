#pragma once

#include "CoreMinimal.h"
#include "Framework/Application/IInputProcessor.h"

/**
 * Client-side observer for Alt + left-click while the map widget is visible.
 *
 * This processor deliberately never consumes the input. The first implementation
 * is diagnostic: UFGMapWidget covers the complete map screen, not necessarily
 * only the map image. Do not feed its normalized coordinates into the native
 * ping API until the actual map-canvas geometry has been identified.
 */
class FMapPlayerPingInputProcessor final : public IInputProcessor
{
public:
	virtual void Tick(const float DeltaTime, FSlateApplication& SlateApp, TSharedRef<ICursor> Cursor) override;
	virtual bool HandleMouseButtonDownEvent(FSlateApplication& SlateApp, const FPointerEvent& MouseEvent) override;

private:
	bool TryGetVisibleMapWidgetLocalPosition(const FVector2D& ScreenPosition, FVector2D& OutLocalPosition, FVector2D& OutWidgetSize) const;
};
