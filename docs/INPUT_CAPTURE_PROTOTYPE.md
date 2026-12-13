# Input Capture Prototype

Date: 2026-12-13

## Implemented in source

- A client-only SML Game Instance Module registers a Slate `IInputProcessor` after module initialization.
- The processor observes Alt + left mouse button.
- It looks for a visible `UFGMapWidget` whose cached geometry contains the pointer.
- It converts the pointer to the full widget's local and normalized coordinates for diagnostics.
- It returns `false` and never consumes the click, preserving normal map interactions.
- Dedicated servers skip Slate registration.

## Deliberate safety limitation

This prototype does **not** spawn a ping yet. `UFGMapWidget` is the overall map widget and is not proven to be the map image/canvas itself. Its bounds may include side panels, marker lists, padding, or letterboxing. Passing its normalized coordinates directly to `SpawnAttentionPingFrom2DLoc` could create pings in the wrong world location.

The next required change is to resolve the actual map-image widget geometry and its displayed content rectangle (including aspect-ratio/zoom/pan behavior). Then normalize the pointer within that content rectangle and call the native ping bridge.

## Integration still required

The C++ module must be added to the mod's Unreal plugin build, and a root Game Instance Module asset must be configured to use `UMapPlayerPingGameInstanceModule`. This source has not yet been compiled against the Satisfactory 1.2.5.1 toolchain.
