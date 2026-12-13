# Satisfactory Map Player Ping

Restore point-and-click player pings on the in-game map in Satisfactory 1.2.

## Intended behaviour

- Open the map with `M`.
- Hold **Left Alt** and click a point on the map with the **left mouse button**.
- Create a player ping at the world position represented by that map coordinate.
- Replicate the ping so other players in the session can see it.
- Prefer the game's native ping presentation (marker, compass indication and sound) where the 1.2 APIs permit it.

## Compatibility target

- Satisfactory 1.2.x
- Satisfactory Mod Loader 3.12.x
- Unreal Engine 5.6.1 (the SML 3.12.1 header baseline)

The exact game build and SML version will be pinned when the implementation is compiled and tested.

## Development status

**Prototype / research stage — not yet a playable mod.**

The key unresolved engineering task is the map-widget interaction and conversion from map-screen coordinates to a world-space location, followed by a server-authoritative replicated ping. A registered keybind alone is not sufficient to restore this feature.

## Multiplayer

The client should submit a validated ping request to the server through an SML Remote Call Object. The server should validate the caller and world position, then replicate/broadcast the ping to relevant clients. No client should be able to arbitrarily spoof another player's identity.

## Build

This repository is the source project, not an installable release yet. Build and packaging instructions will be added after the project is wired into the current SML 3.12 starter project and verified with Alpakit.

## References

- [Satisfactory Mod Loader](https://github.com/satisfactorymodding/SatisfactoryModLoader)
- [SML Registry documentation](https://docs.ficsit.app/satisfactory-modding/latest/Development/ModLoader/Registry.html)
- [SML 3.12 release notes](https://github.com/satisfactorymodding/SatisfactoryModLoader/releases)
- [SML 3.12 migration guide](https://docs.ficsit.app/satisfactory-modding/latest/Development/UpdatingFromSml311.html)
