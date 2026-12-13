# Public-Source Investigation: Map Blueprint and Coordinates

Date: 2026-12-13

## Question

Can the exact map-canvas click receiver and coordinate conversion be reconstructed from public online sources, without requiring the user to install tools or export local game assets?

## Findings

### 1. Public community resources do not include the full map Blueprint graph

The public Satisfactory CommunityResources package contains localized JSON class-descriptor dumps (items, buildings, recipes, schematics, etc.). It is not documented as a dump of cooked widget Blueprint graphs or their event bytecode. Therefore it cannot by itself reveal which UMG widget receives the map-canvas click.

### 2. Official modding documentation identifies the map image but explicitly leaves coordinates unresolved

The Custom Levels documentation identifies the map widget asset:
`/Game/FactoryGame/Interface/UI/Minimap/Widget_Map`

It says the map texture can be changed through the `mMap` widget's brush image material. Crucially, the same documentation explicitly says the coordinate system was not known to the documentation authors, and that player/vehicle icons appeared packed into one corner as a result.

This is strong evidence that the asset name and map image alone are not enough to safely derive the world coordinate transform.

### 3. Full asset inspection is normally done locally

The current modding documentation describes inspecting cooked game assets through FModel, using the game's own CommunityResources mapping files. The alternative Asset Toolkit workflow requires dumping game assets from the local game installation. These workflows require tools and local access that the user has said they cannot install or use.

### 4. What can be established from public C++ declarations

The previously documented native API remains the best integration target:
- `AFGPlayerController::SpawnAttentionPingFrom2DLoc(FVector2D normalizedLocation)`
- `UFGMapFunctionLibrary::GetWorldPosition`
- `UFGMapFunctionLibrary::GetNormalizedPosition`
- `UFGMapFunctionLibrary::GetWorldBounds`

The native ping function is documented as taking a normalized 2D map coordinate and dispatching the native ping behavior. The remaining unknown is how the actual map widget transforms a pointer location into that normalized coordinate, and how the click is exposed at runtime.

## Engineering decision

Do not guess a scale, offset, axis orientation, or click widget based on the map texture. A guessed transform could make pings land in the wrong location, especially across map bounds or UI scaling.

Continue by searching public mod source for existing uses of:
- `GetNormalizedPosition`
- `GetWorldPosition`
- `SpawnAttentionPingFrom2DLoc`
- map widget Blueprint hooks and Slate input processors

If no public source exposes the exact transform, the remaining viable route is runtime instrumentation against the user's installed game. Since the user cannot install tools, this is a genuine external blocker; it should be stated plainly rather than disguised as completed research.

## Sources reviewed

- Satisfactory Wiki, Community Resources: describes the shipped JSON class descriptor dumps.
- Satisfactory Modding Documentation, Custom Levels / Minimap Setup: names `Widget_Map` and explicitly notes that the coordinate system was not known.
- Satisfactory Modding Documentation, Extracting Game Files: describes FModel and local mapping requirements.
- SML public headers previously inspected: native ping and map-coordinate helper declarations.
