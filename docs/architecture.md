# Architecture

## From injection to a frame
1. `dll/dllmain.cpp` starts a thread that calls `game::run` (`src/game/Live.cpp`).
2. `Addresses.cpp` searches the game's code for the 209 signatures of `src/core/Signatures.inc`. If a required one is missing, nothing is modified.
3. `attach` creates the modules, the commands and the configuration, fills `sdk::Backend`, then installs the hooks.
4. Each frame, the HUD hook reads the game state into `sdk::Backend`, runs the modules, then draws the HUD, the menu and the notifications.
5. The eject key removes the hooks and restores the game's bytes. The DLL stays loaded, since a game thread may still be leaving it.

## Layers
| Layer | Role |
|---|---|
| `src/modules`, `src/commands` | only use `sdk::`; they never touch a game address |
| `src/sdk/Game.h` | `Backend`: the state of the game and the functions modules can call |
| `src/game` | fills `Backend` from the real game |
| `tests` | fill the same `Backend` with known values |

## `src/game`
| File | Role |
|---|---|
| `Live.cpp` | setup, main hooks (HUD, tick, keyboard, mouse, world, chat, packets), reading of the player |
| `Extras.cpp` | cursor, command suggestions, and modules that change a value computed by the game |
| `World.cpp` | items, blocks, chunks, light, map |
| `Render.cpp`, `Tessellator.cpp` | drawing through the game's own renderer: materials, meshes, text, textures |
| `Hook.cpp` | function hooks: 5-byte jump and copy of the moved instructions |
| `Entity.h` | entity components, NBT tags, virtual calls |
| `Addresses.cpp` | signature search |
| `Picture.cpp`, `Sound.cpp` | image decoding, custom hit sound |

The client does not use ImGui: everything is drawn with the game's tessellator and fonts, like the original.

## Reading the comments
A number such as `0x52e290` is the address of the matching function in the original DLL (image base removed).
A number after a field is its offset, checked at compile time by `ODERSO_OFFSET`.
The module and `Backend` layouts are the original ones, so the tables of `docs/*.tsv` can be used with the code.

## Protection against errors
Game reads run inside `guarded` and `safely`. An invalid read skips that step, writes it to the log, and turns off the module at fault.

## Adding a module
1. Derive from `Module`, `HudModule` (movable box) or `TextHudModule` (one line of text).
2. Declare the settings in the constructor with `addBool`, `addFloat`, `addEnum`...
3. Override what you need: `onTick`, `onFrame`, `onRenderLevel`, `onSendPacket`, `getText`...
4. Register it in `src/core/ModuleManager.cpp`. The menu, the configuration and `docgen` pick it up.

## Adding a hook
Add a detour and its `original` pointer in `Extras.cpp`, then one `add(name, key, call, detour, original)` line in `install`.
`key` is the signature key; `call` is true when the signature points at a `CALL` to follow. Add a matching case in `tests/fake_game.cpp`.
