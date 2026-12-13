# Step 2 – Map input and coordinate investigation

Research date: 2026-12-13
Target: Satisfactory 1.2.x / SML 3.12.x SDK and documentation

## Findings

### 1. The native map widget does not expose a click event in its public C++ header

File: Source/FactoryGame/Public/UI/FGMapWidget.h

Confirmed class: UFGMapWidget : public UFGBaseWidget

The public header exposes OnMapCentered(FVector2D normalizedWorldLocation) as a BlueprintImplementableEvent, Blueprint events for actor representation add/update/remove, and NativeConstruct/NativeDestruct overrides.

It does not declare a native mouse click/down/up callback or a public normalized cursor-position getter. So directly subscribing to a documented C++ map-click method is not currently an option based on the public SDK.

### 2. Satisfactory has an existing Slate input preprocessor, but its Blueprint bridge is keyboard-only

File: Source/FactoryGame/Public/FGPlayerInput.h

Confirmed:
- UFGPlayerInputPreProcessor implements Slate's IInputProcessor.
- It receives mouse button down/up and keyboard down/up events.
- UFGPlayerInput owns this preprocessor.
- UFGPlayerInput::AddBlueprintInputPreprocessor and Remove counterpart expose a Blueprint interface called UFGBlueprintInputPreprocessor.
- That interface only declares HandleKeyDownEvent and HandleKeyUpEvent, not mouse callbacks.

Conclusion: the stock Blueprint input-preprocessor bridge alone cannot implement Alt + left mouse click. We should not pretend that it can.

### 3. SML supports native C++ hooks and a separate Blueprint Hook system

SML documentation confirms:
- Native C++ hooks can attach to C++ functions. UFUNCTION status does not prevent hooking. Hooks can be registered before/after functions.
- Since SML 3.11, Blueprint-implemented functions must use the Blueprint Hook system; C++ hooks into Blueprint functions are no longer supported.
- Blueprint Hook assets are registered in a Game Instance Module.
- UI Blueprint assets may not exist in dedicated-server builds; hooks targeting UI assets must be skipped when IsRunningDedicatedServer() is true.
- SML provides -DumpBlueprintPatchingResults to dump Blueprint function bytecode to logs; FModel can also inspect Blueprint assets.

This matters because the actual map click graph likely lives in a Blueprint widget, not in the C++ UFGMapWidget header.

### 4. Coordinate API is confirmed, but the widget-to-normalized conversion is not

File: Source/FactoryGame/Public/FGMapFunctionLibrary.h

Confirmed static Blueprint functions:
- GetWorldBounds
- GetMinimapCaptureActor
- GetMapPosition
- GetNormalizedPosition
- GetWorldPosition

Native ping API:
- AFGPlayerController::SpawnAttentionPingFrom2DLoc(FVector2D normalizedLocation)

The normalized coordinate expected by the native ping function is therefore a known target type. However, the public header does not tell us how the map Blueprint converts its actual map-image geometry/cursor position into this normalized coordinate. We must inspect the map Blueprint graph or runtime widget geometry before writing a conversion formula.

## Step 2 technical decision

Preferred investigation order:

1. Inspect/dump the actual map widget Blueprint and identify its map-image widget, click handlers, and coordinate conversion logic.
2. If a usable click function exists, attach a SML Blueprint Hook to that function and pass the calculated normalized position to a mod-owned Blueprint/C++ bridge.
3. If there is no suitable Blueprint click function, evaluate a custom Slate IInputProcessor registered only on the local client, activated only while the map is visible. This would observe mouse position and Alt+left click before normal Slate routing. It must not consume normal clicks unless the click is confirmed to be inside the map and intentionally used for a ping.
4. Use the existing native function SpawnAttentionPingFrom2DLoc for the actual ping and let the game own server replication.

## Open technical blockers

- The exact Blueprint class/asset backing the in-game map and its mouse event graph have not yet been identified.
- The map image's inner geometry (as distinct from the full widget geometry) and normalized coordinate transform are not yet known.
- It is not yet verified whether the native ping function can be safely called from the local owning client in the exact 1.2.5.1 build. The native header and comment indicate the intended flow, but runtime testing remains required.
- A local client-side input listener must be installed/removed safely and must not interfere with ordinary map controls.

## No unverified implementation claims

No C++ source or Blueprint asset has been committed as working code in this step. This document records verified declarations and the next validation steps. The project is still in research/prototype stage.
