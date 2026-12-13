#include "MapPlayerPingInputProcessor.h"

#include "FGMapWidget.h"
#include "EngineUtils.h"
#include "Framework/Application/SlateApplication.h"
#include "InputCoreTypes.h"
#include "Logging/LogMacros.h"

DEFINE_LOG_CATEGORY_STATIC(LogMapPlayerPingInput, Log, All);

void FMapPlayerPingInputProcessor::Tick(const float DeltaTime, FSlateApplication& SlateApp, TSharedRef<ICursor> Cursor)
{
}

bool FMapPlayerPingInputProcessor::TryGetVisibleMapWidgetLocalPosition(
	const FVector2D& ScreenPosition,
	FVector2D& OutLocalPosition,
	FVector2D& OutWidgetSize) const
{
	if (!GWorld)
	{
		return false;
	}

	for (TObjectIterator<UFGMapWidget> It; It; ++It)
	{
		UFGMapWidget* MapWidget = *It;
		if (!IsValid(MapWidget) || MapWidget->GetWorld() != GWorld || !MapWidget->IsVisible())
		{
			continue;
		}

		const FGeometry Geometry = MapWidget->GetCachedGeometry();
		if (!Geometry.IsUnderLocation(ScreenPosition))
		{
			continue;
		}

		OutLocalPosition = Geometry.AbsoluteToLocal(ScreenPosition);
		OutWidgetSize = Geometry.GetLocalSize();
		return OutWidgetSize.X > 0.0 && OutWidgetSize.Y > 0.0;
	}

	return false;
}

bool FMapPlayerPingInputProcessor::HandleMouseButtonDownEvent(
	FSlateApplication& SlateApp,
	const FPointerEvent& MouseEvent)
{
	if (!MouseEvent.IsAltDown() || MouseEvent.GetEffectingButton() != EKeys::LeftMouseButton)
	{
		return false;
	}

	FVector2D LocalPosition = FVector2D::ZeroVector;
	FVector2D WidgetSize = FVector2D::ZeroVector;
	if (!TryGetVisibleMapWidgetLocalPosition(MouseEvent.GetScreenSpacePosition(), LocalPosition, WidgetSize))
	{
		return false;
	}

	const FVector2D WidgetNormalized(
		FMath::Clamp(LocalPosition.X / WidgetSize.X, 0.0, 1.0),
		FMath::Clamp(LocalPosition.Y / WidgetSize.Y, 0.0, 1.0));

	UE_LOG(LogMapPlayerPingInput, Log,
		TEXT("Alt+LeftClick on visible map widget. Local=(%.1f, %.1f), WidgetSize=(%.1f, %.1f), WidgetNormalized=(%.4f, %.4f). Diagnostic only; map-canvas transform not verified."),
		LocalPosition.X, LocalPosition.Y, WidgetSize.X, WidgetSize.Y,
		WidgetNormalized.X, WidgetNormalized.Y);

	// Never consume the click: normal map controls keep working.
	// Do not spawn a ping from WidgetNormalized until the map image's actual
	// geometry, aspect-ratio handling, and axis orientation are confirmed.
	return false;
}
