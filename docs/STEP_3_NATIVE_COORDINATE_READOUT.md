# Step 3: Native Map Coordinate Readout and Validation Path

Date: 2026-12-13

## New public behavior confirmed

The Satisfactory map documentation states that the in-game map displays the horizontal X/Y coordinates in meters for the position currently under the mouse cursor. It also documents entering X/Y coordinates in the map UI, which briefly displays a ping on the map.

Source: https://satisfactory.wiki.gg/wiki/Map

This is useful because the game already has a cursor-to-world-map coordinate conversion somewhere in its map UI implementation. We should prefer reusing that conversion over estimating it from the outer `UFGMapWidget` geometry.

## What this does and does not prove

Confirmed:
- The map UI can report map-space X/Y coordinates for the mouse position.
- The map UI can display a short-lived map ping after coordinate entry.
- The map is shared in multiplayer, but that does not prove the coordinate-entry preview itself is a replicated world attention ping.

Not confirmed:
- Which widget or Blueprint function computes the cursor coordinates.
- Whether the coordinate-entry ping is the same actor/effect as `AFGAttentionPingActor`.
- Whether the map coordinate readout is exposed as a native C++ function, Blueprint binding, or widget event.
- The exact relationship between displayed meter coordinates and the normalized `FVector2D` expected by `SpawnAttentionPingFrom2DLoc`.

## Revised implementation strategy

1. Inspect `Widget_Map` and its child widget tree for the coordinate readout and coordinate-entry controls.
2. Identify the binding/function that updates the displayed X/Y values while the pointer moves.
3. Reuse that function or its underlying map-coordinate conversion if accessible.
4. Convert the resulting map-space coordinate to the normalized map coordinate expected by the native attention-ping API, using the game's own map bounds helpers where possible.
5. Keep the Slate input observer diagnostic-only until the conversion is verified against several known map positions, including map edges and different UI scales.
6. Invoke `AFGPlayerController::SpawnAttentionPingFrom2DLoc` only after that validation.

## Validation cases

- Map center and all four map corners.
- At least one known landmark with known in-game X/Y coordinates.
- Different UI scale settings.
- Different map zoom levels and panned map positions.
- Host and remote client, followed by dedicated-server multiplayer.

## Important distinction

The short-lived ping documented for entering coordinates may be only a map visualization. The mod's target remains the native attention ping spawned through the player controller, so other players see the ping in the world with the game's own replication and effects.
