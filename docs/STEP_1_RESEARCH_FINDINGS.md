# Step 1 – Research findings: native map and ping systems

Research date: 2026-12-13  
Target: Satisfactory 1.2.x / current public SatisfactoryModLoader SDK headers

## Confirmed native functionality

The public SatisfactoryModLoader SDK headers expose an existing native map-ping path. This is a much stronger approach than implementing a separate ping actor/UI from scratch.

### Player controller

File: `Source/FactoryGame/Public/FGPlayerController.h`

Confirmed declarations:

- `SpawnAttentionPingFrom2DLoc(FVector2D normalizedLocation)` is BlueprintCallable in category `Map`.
- Its comment explicitly says it sends a ping to other players from a normalized 2D map location, maps that normalized value to world bounds, and line-traces down to the first hit.
- `Server_SpawnAttentionPingActor(FVector pingLocation, FVector pingNormal)` is a reliable server RPC with validation.
- `Input_AttentionPing(...)` is the regular gameplay input handler.
- `Input_MapMarkerPlace(...)` is the map-marker placement input handler.
- The controller has an editable `mAttentionPingActorClass` of type `AFGAttentionPingActor`.

This confirms the game already has a native server-authoritative route for attention pings and a function intended specifically for pings placed from 2D map coordinates.

### Native ping actor

File: `Source/FactoryGame/Public/FGAttentionPingActor.h`

- `AFGAttentionPingActor` is a native actor class.
- It replicates the owning `AFGPlayerState`.
- It has a Blueprint cosmetic event `SpawnAttentionPingEffects()`.
- Default actor lifespan is 10 seconds; actor representation lifespan is 5 seconds.

This is the likely native visual/compass effect path. Exact visual assets/Blueprint implementation are not present in the SDK header.

### Map coordinate conversion

File: `Source/FactoryGame/Public/FGMapFunctionLibrary.h`

Blueprint-callable helpers exist:

- `GetWorldBounds(...)`
- `GetMinimapCaptureActor(...)`
- `GetMapPosition(...)`
- `GetNormalizedPosition(...)`
- `GetWorldPosition(...)`

These should be reused rather than inventing a world/map coordinate transform.

### Map widget surface

File: `Source/FactoryGame/Public/UI/FGMapWidget.h`

- The native widget is `UFGMapWidget`.
- It exposes Blueprint events for map centering and actor-representation add/update/remove.
- The public native header does not expose a mouse-click callback or a public method to translate a pointer position into a normalized map coordinate.

This means the map's actual click handling is likely implemented in the game's Blueprint widget/assets or another UI layer. We have not yet verified the correct hook point.

### Persistent map markers are a separate feature

Files: `FGMapManager.h`, `FGMapMarker.h`

- `AFGMapManager` supports saved map markers via `FMapMarker`.
- `FMapMarker` stores GUID, world location, name, category, representation type, icon, color, scale, compass distance and author.
- The manager has replicated saved marker data and reliable multicast update/remove functions.

These persistent markers are not the same thing as short-lived attention pings. The new feature should call the native attention-ping path instead of creating permanent map markers.

## Important SDK limitation

The public SML repository contains generated SDK headers and generated C++ stubs. For example, `FGPlayerController.cpp` contains empty stub bodies for `SpawnAttentionPingFrom2DLoc` and `Server_SpawnAttentionPingActor`. The real Coffee Stain game implementation and Blueprint asset graphs are not exposed here.

Therefore, the declarations confirm the intended native API and networking design, but they do not prove which SML hook/injection point is best or that a mod can safely call the function in every client/server context.

## Current technical conclusion

**Preferred implementation path:** intercept a map click while the map is open, convert the clicked map position to the normalized 2D coordinate expected by the native API, then invoke `AFGPlayerController::SpawnAttentionPingFrom2DLoc`. Let the existing game code handle line tracing, server RPC, ping actor spawning, replication and native effects.

**Do not implement yet:** a custom replicated ping actor, custom multicast system, or persistent `FMapMarker` entry. Those would duplicate existing native functionality unless later testing proves the native method cannot be called by a mod.

## Remaining questions for Step 2

1. Which actual map widget Blueprint receives mouse input in Satisfactory 1.2?
2. Can SML hook its click event/function or safely add a widget/input preprocessor while the map is open?
3. What is the exact normalized coordinate convention and how do we obtain it from the map widget geometry?
4. Is `SpawnAttentionPingFrom2DLoc` callable from the owning client in the target build, and does the existing server RPC handle dedicated servers as expected?
5. How do we ensure Left Alt + left click does not conflict with existing map marker placement, selection, panning or UI interactions?

## Source files inspected

- `Source/FactoryGame/Public/FGPlayerController.h`
- `Source/FactoryGame/Public/FGAttentionPingActor.h`
- `Source/FactoryGame/Public/FGCompassMaterialSettings.h`
- `Source/FactoryGame/Public/FGMapFunctionLibrary.h`
- `Source/FactoryGame/Public/FGMapManager.h`
- `Source/FactoryGame/Public/FGMapMarker.h`
- `Source/FactoryGame/Public/Representation/FGMapMarkerRepresentation.h`
- `Source/FactoryGame/Public/UI/FGMapWidget.h`
- `Source/FactoryGame/Public/UI/FGMapObjectWidget.h`
- `Source/FactoryGame/Public/FGPlayerInput.h`

