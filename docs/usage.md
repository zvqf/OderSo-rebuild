# Using the client

## Start and stop
1. Start Minecraft Bedrock 26.5x, then load the DLL into it with an injector.
2. A notification appears. Press **K** in a game to open the menu.
3. Press **End** to remove the client. The game gets its original code back.

Both keys can be changed: the menu key in the ClickGui module, the eject key in the Global tab.
If the game version is not supported, the client changes nothing and says so in its log.

## Menu
- **Modules**: click a card to turn a module on or off; open its settings from the card. The search box filters by name.
- **Config Manager**: create, load, rename and delete configurations.
- **HUD Editor**: drag HUD elements. Arrow keys move the selected one pixel by pixel.
- **Global**: settings of the client itself, listed in [global-settings.md](global-settings.md).

Escape closes the menu. The game does not receive keys or clicks while it is open.

## Commands
Type `.` in the chat: the list of commands appears and shrinks as you type, Tab completes. All of them are in [commands.md](commands.md).
Messages starting with the prefix are never sent to the server.

## Files
Everything this version writes goes to `%LOCALAPPDATA%\OderSoClient\reconstruit`. The original client's configurations are copied there the first time and never modified.
A configuration deleted here comes back at the next start if it still exists in the original folder.

| Path | Content |
|---|---|
| `Configs\<name>.conf` | one configuration, JSON |
| `ConfigBackups` | dated copies |

## Log
A `.log` file is written next to the DLL: hooks installed or missing, screens seen, and for each error the step and the address involved.
A module that causes an invalid memory access is turned off instead of crashing the game.
