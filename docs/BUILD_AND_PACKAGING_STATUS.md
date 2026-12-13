# Build and Packaging Status

Date: 2026-12-13

## Added

- Unreal plugin descriptor `MapPlayerPing.uplugin`, targeting Satisfactory CL520140 / SML 3.12.1.
- Runtime module build rules with FactoryGame, SML, Slate and SlateCore dependencies.
- C++ source for native ping bridge and client-side Alt+left-click diagnostic observer.
- SML Game Instance Module C++ class for registering the observer on clients only.
- The Game Instance Module constructor now sets `bRootModule = true`, so SML can discover and bootstrap the C++ root module without requiring a Blueprint child asset.

## Current implementation state

- The input processor observes Alt + left-click over a visible `UFGMapWidget`.
- It does not consume the click.
- It logs widget-relative normalized coordinates for diagnosis only.
- The widget-relative coordinate is not yet a valid map coordinate: the map widget can include non-map UI and its map image may use padding, clipping, aspect-ratio scaling, or a different axis orientation.
- The native attention-ping bridge calls `AFGPlayerController::SpawnAttentionPingFrom2DLoc` after a valid normalized map coordinate is supplied.

## Not yet a distributable mod

This repository cannot currently produce a ready-to-install package from source alone. The following still require the Satisfactory 1.2.5.1 modding toolchain / editor:

1. Compile the module against the exact SML 3.12.1 headers and stubs.
2. Inspect the cooked `Widget_Map` asset to identify the map image's actual content geometry and coordinate transform.
3. Replace diagnostic-only logging with native ping invocation after coordinates are verified.
4. Package through Alpakit and test on a multiplayer session and dedicated server.

The C++ root-module flag is set in the constructor, following the SML Mod Modules discovery contract. No successful compile or in-game test has been performed yet.
