# Implementation Design

Date: 2026-12-13

## User-visible behavior

- Open the in-game map with `M`.
- Hold `Left Alt`.
- Left-click a point on the map.
- Create the game's native attention ping at that map location.
- Let Satisfactory's native server RPC and replicated attention-ping actor show it to multiplayer participants.
- Do not create a persistent map marker.

## Implementation strategy

### Native ping bridge (source added)

The native game API is confirmed in `AFGPlayerController.h`:

```cpp
void AFGPlayerController::SpawnAttentionPingFrom2DLoc(FVector2D normalizedLocation);
```

This function is documented by Coffee Stain as mapping normalized map coordinates to world bounds, tracing down to the first hit, and sending the ping to other players.

A small Blueprint-callable C++ bridge has been added under `Source/MapPlayerPing`. It validates the local player controller and calls this native method. It intentionally does not invent a coordinate conversion.

### Input capture

The preferred interaction is Alt + left-click while the map is open. Satisfactory's modding documentation confirms Enhanced Input integration for custom mod keybinds, but its 1.2 documentation marks modifier/chord handling as unfinished. Therefore a dedicated Slate input preprocessor may be required to observe the mouse click and Alt state without consuming unrelated map input.

### Coordinate conversion (not implemented yet)

The caller must supply a normalized map coordinate. The exact map-canvas widget geometry and conversion from pointer position to normalized map coordinates are not yet established from public source.

Do not ship guessed scale/offset values. Incorrect values would place pings at the wrong world location.

## Current status

- [x] Native ping function identified in current SML SDK headers.
- [x] Blueprint-callable native ping bridge source added.
- [ ] Build module and SML mod metadata/package.
- [ ] Identify actual map-canvas click receiver or install a safe client-side Slate input observer.
- [ ] Derive correct normalized coordinate from map canvas geometry.
- [ ] Verify on Satisfactory 1.2.5.1 in solo and multiplayer.
- [ ] Verify dedicated server behavior.

This repository contains source scaffolding, not a compiled or installable mod yet.
