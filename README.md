# Goods In Transit SKSE

Minimal SKSE64 plugin for native helpers used by Goods In Transit.

The plugin is built with CommonLibSSE-NG and XMake, and installs as:

```text
Goods In Transit [DEV]\SKSE\Plugins\GoodsInTransit.dll
```

## Requirements

- Visual Studio with C++ development tools
- XMake
- SKSE64
- Address Library for SKSE Plugins

## Native API

The plugin registers native functions on the Papyrus script class `GIT_Native`:

```papyrus
bool Function TestNativeBridge() Global Native
```

```papyrus
ObjectReference Function CreateReferenceAtLocation(
    Form akBaseObject,
    Cell akCell,
    float afX,
    float afY,
    float afZ,
    float afRotX,
    float afRotY,
    float afRotZ
) Global Native
```

`CreateReferenceAtLocation` is currently a diagnostic primitive only. It supports interior cells, requires `akBaseObject` to be placeable as a `TESBoundObject`, converts Papyrus degree rotation values to engine radians, creates a non-persistent reference through `RE::TESDataHandler::CreateReferenceAtLocation`, and returns the created `ObjectReference` or `None`.

## Build

From the project root:

```powershell
xmake build GoodsInTransit
```

## MO2 Deployment

Set `XSE_TES5_MODS_PATH` to the MO2 `mods` directory, then run:

```powershell
xmake install GoodsInTransit
```

For the current development environment this installs to:

```text
F:\Modding\Skyrim\Ancestries\mods\Goods In Transit [DEV]\SKSE\Plugins\GoodsInTransit.dll
```

## Notes

- Do not modify files under `lib/commonlibsse-ng`.
- Exterior/worldspace placement, movement, cleanup, persistence management, serialization, hooks, and delivery logic are not implemented yet.
- Expected SKSE log file: `Documents\My Games\Skyrim Special Edition\SKSE\GoodsInTransit.log`.

## Credits

Based on CommonLibSSE-NG and its XMake plugin infrastructure.

- CommonLibSSE-NG: https://github.com/alandtse/CommonLibSSE-NG
- XMake: https://xmake.io/
- SKSE: https://skse.silverlock.org/
