# OderSo rebuild

C++ rebuild of the OderSo Client DLL, **v2.0.12, for Minecraft Bedrock 26.5x** (built against 1.26.51), made by reading the original DLL without ever running it.
It is not the original source: internal names and code layout are new, behavior follows the DLL wherever it could be compared.

> The original client has no license. This is a personal reverse engineering study; redistribution needs the author's permission.

## Accuracy
**The structure may not be exact, but the features that are done work almost identically to the original.** The parts still missing are listed in [Status](docs/status.md).

This code was reconstructed from a compiled DLL, where most names no longer exist. Do not read it as the original source:
- **Names may not be exact.** Many function, variable, class and file names were chosen during the rebuild; the originals are unknown.
- **The structure may differ**: how the code is split into files, the order of functions, the comments.
- **Offsets, types and behavior can contain mistakes.** Several parts were only tested outside the game.
- Text shown in the client (module names, settings, commands) was read from the original DLL, except the start notification, which is specific to this version.

## Documentation
- [Using the client](docs/usage.md): injecting, menu, HUD editor, configurations, log
- [Modules](docs/modules.md): all 107 modules and their settings
- [Commands](docs/commands.md): all 22 chat commands
- [Global settings](docs/global-settings.md)
- [Architecture](docs/architecture.md): how the code is organized, hooks, how to add a module
- [Status](docs/status.md): what works, what was tested, what is missing

## Build
Windows, Visual Studio with C++ and CMake 3.21 or later. No other dependency.

    cmake -S . -B build
    cmake --build build --config Release

The DLL is `build\Release\OderSo-reconstruit.dll`.

## Test
    build\Release\verify.exe tests\reference.tsv
    build\Release\fake_game.exe <empty folder>

`verify` compares the code with values recorded from the original DLL. `fake_game` runs the hooks, drawing, menu and commands against a simulated game.
`build\Release\docgen.exe docs` regenerates the module, command and setting pages.

## Layout
| Folder | Content |
|---|---|
| `src/core` | modules, settings, configurations, menu window |
| `src/modules`, `src/commands` | the modules and the commands |
| `src/sdk` | what modules see of the game |
| `src/game` | binding with the real game: addresses, hooks, rendering, sounds |
| `dll` | entry point, images, file properties |
| `tests`, `tools` | comparisons, documentation generator |
| `docs` | documentation, tables taken from the original DLL (`*.tsv`) |
