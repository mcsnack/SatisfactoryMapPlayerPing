# Technical implementation notes

## Required flow

1. Detect the map screen being open and obtain the map widget's actual map viewport.
2. Handle Left Alt + left mouse click only while the map is open. Do not steal normal world input.
3. Convert the click position through the map's own projection/coordinate transform into a world-space location. Do not approximate from screen pixels.
4. Send a request to the authoritative server using a registered SML Remote Call Object.
5. Validate sender, world, bounds and request rate on the server.
6. Broadcast the accepted ping to clients and display it using native ping assets/logic if those entry points are accessible in the 1.2 build.
7. Test listen-server, dedicated-server and single-player behaviour.

## Important 1.2 migration constraints

Satisfactory 1.2 introduced Game Features / Modular Gameplay registration. Input-related assets such as FGChildInputMappingContext need to be registered through the Game Feature Data asset scan rules. SML 3.12 also updated the input-context system. The older ActionMappings keybind registry is documented, but it does not by itself provide the map widget's coordinate conversion or network ping behaviour.

## Research gates before implementation

- Inspect the 1.2 map widget class and its click/coordinate conversion functions from the matching game headers/stubs/assets.
- Identify the native player-ping request and replication path, including any server RPC or Remote Call Object already used by the game.
- Confirm whether the native map ping was removed from the widget, gated by an input action, or removed from the map's click handler.
- Only then implement hooks/overrides against verified symbols. Avoid guessed Unreal class/function names.

## Acceptance tests

- Left Alt + left click on map creates a ping at the correct world location.
- Clicking elsewhere on the map without Left Alt does not create a ping.
- Normal map marker mode and ordinary map interaction remain intact.
- Other players see the same ping in multiplayer.
- Dedicated server works without relying on client-only server objects.
- Invalid/out-of-bounds requests are rejected.
