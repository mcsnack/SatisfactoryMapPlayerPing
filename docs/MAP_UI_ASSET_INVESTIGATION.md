# Map UI Asset Investigation

Date: 2026-12-13

## Confirmed asset references

- The Satisfactory modding documentation identifies the map widget asset at:
  `/Game/FactoryGame/Interface/UI/Minimap/Widget_Map`.
- The same documentation identifies `BPW_MapMenu` as the left-hand-side map menu that lists map markers. This is not established as the map canvas or click target.
- SML's C++ hooking documentation uses `BPW_MapMenu` as an example Blueprint class and demonstrates resolving its class through a `TSoftClassPtr` in a Game Instance Module. It also names `AddActorRepresentationToMenu` as an example function on that widget.
- Community discussion confirms modders have inserted widgets into `BPW_MapMenu`, but also reports Widget Blueprint Hook behavior that may only apply on the first opening of the map. A workaround described there was binding to the widget's Construct function and inserting the widget manually. This is a caution, not a confirmed issue for our intended hook.

## Implications for Map Player Ping

1. `Widget_Map` is the strongest known lead for the actual map UI asset.
2. `BPW_MapMenu` is useful for understanding marker-list UI, but should not be assumed to receive map-canvas mouse clicks.
3. We still do not know the exact widget/class/function that receives the map image click, nor the coordinate transform from the map image's local geometry to normalized world-map coordinates.
4. The intended implementation remains: intercept Alt + left-click on the map canvas, derive the normalized 2D map coordinate, then call the native player-controller function `SpawnAttentionPingFrom2DLoc` so the game handles its native server RPC and replicated attention-ping actor.

## Dedicated Server

UI hooks must not be installed against UI Blueprint classes on a dedicated server because those assets may not exist in the dedicated-server build. Any map-widget hook must be guarded to run only on a client. The authoritative ping creation and replication should remain in the native game path.

## Next required investigation

Inspect the installed game's cooked assets for `Widget_Map` and its referenced widget tree / Blueprint bytecode. In FModel, export the asset as JSON and inspect:
- the widget hierarchy, especially the map image / canvas widget;
- widget bindings and named functions;
- Blueprint event/function bytecode related to mouse input, marker placement, or map interaction;
- the map image's brush/material and any geometry or coordinate helper calls.

Only after identifying the actual click receiver and coordinate conversion should we implement a hook. Do not write a speculative hook against `BPW_MapMenu`.


## Additional finding: native coordinate readout

The in-game map documentation confirms that the UI displays horizontal X/Y meter coordinates under the mouse cursor and can briefly display a map ping when coordinates are entered. This strongly suggests an existing cursor-to-map coordinate conversion worth reusing. It does not yet identify the widget or prove that the coordinate-entry ping is the replicated attention-ping actor. See `docs/STEP_3_NATIVE_COORDINATE_READOUT.md` for the revised investigation path.
