# Build and Packaging Status

Date: 2026-12-13

## Added

- Unreal plugin descriptor `MapPlayerPing.uplugin`, targeting Satisfactory CL520140 / SML 3.12.1.
- Runtime module build rules with FactoryGame, SML, Slate and SlateCore dependencies.
- C++ source for native ping bridge and client-side Alt+left-click diagnostic observer.
- SML Game Instance Module C++ class for registering the observer on clients only.

## Not yet a distributable mod

This repository cannot currently produce a ready-to-install package from source alone. The following still require the Satisfactory 1.2.5.1 modding toolchain / editor:

1. Generate project files and compile the module against the exact SML 3.12.1 headers and stubs.
2. Create the root Game Instance Module asset referencing `UMapPlayerPingGameInstanceModule` and set it as a root module.
3. Inspect the cooked `Widget_Map` asset to identify the map image's actual content geometry and coordinate transform.
4. Replace diagnostic-only logging with native ping invocation after coordinates are verified.
5. Package through Alpakit and test on a multiplayer session and dedicated server.

The input observer intentionally does not consume clicks and currently does not spawn pings. This avoids shipping a mod that silently sends incorrect coordinates or interferes with map controls.
