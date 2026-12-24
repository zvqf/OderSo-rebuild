# Status

Version 2.0.12, Minecraft Bedrock 26.5x.

## Checks outside the game
The test programs are not part of this repository.

| Check | Result |
|---|---|
| Game signatures found in the 1.26.51 executable | 209 of 209 |
| Comparison with the original DLL | 11,486 of 11,486 |
| Simulated game | 134 of 134 |

Six menu scenarios and four command cases were taken out of the reference because the bench that runs the original got them wrong. They are not verified.

## Checked in the real game
The menu looks like the original. The rest has not been checked one by one in the game.

## Hooks
The original installs 112 hooks; this version covers part of them. The hooks below were written from the original code.

- **Covered by the simulated game**: HUD, tick, keyboard, mouse, world, attack, chat, focus loss, inventory, damage, sent and received packets, tooltips, cursor, command list, Tab completion, camera (Freelook), view (Freelook, SnapLook), FOV (Zoom), sky color (NightMode, FogColor, WeatherChanger), time (TimeChanger), rain, light (DynamicLighting), fog distance and dropped items (NoRender), clouds (CloudChanger), particles, texture animation, interface scale, glint.
- **Also covered by the simulated game**: ViewModel, Nametag, TNTTimer (without a lit fuse), Nick, StickSensitivity and controller events, Subtitles, EntityCulling, BlockOutline and CustomCrosshair (only that the usual game drawing is kept or hidden), hidden parts of the Scoreboard, AntiSpam, MessageLogger, and the settings No climbing camera offset, Disable chat history keys, No inventory item animations.
- **Written, never exercised**: ItemPhysics tumbling, the drawing of BlockOutline and CustomCrosshair in the world, hidden parts of BossBar, Chat, DaysPlayed and Position, Quick drop, Armor drop fix, No offhand auto place, Shift bypass, Old menu animation, Ignore F1, weather and atmosphere (WeatherChanger), gamma (Fullbright), item and armor color (GlintColor, HurtColor), swing speed (Swing), hotbar tooltips, vanilla coordinates and days played (DebugMenu), PaperDoll, chat scale, chat "Stay", VSync, skybox fix, smooth camera turning (CinematicCamera, Zoom).

## Known differences
- Nametag: "Text shadow" uses the game's shadow for smooth fonts too; the original draws its own. The badge icon is not drawn.
- CustomCrosshair: one blend variant used with some graphics modes is not reproduced.
- ItemPhysics keeps its state in a table of its own instead of a component of the game.
- AntiSpam: removing a repeated line does not free the memory of the removed line.

## Missing
These modules exist in the menu and keep their settings, but the listed part has no effect yet:

| Module | Missing |
|---|---|
| BetterGrass, ColorGrading, MotionBlur | everything (the last two need the original's own shaders) |
| BetterTooltips, ShulkerPreview | parts drawn inside the game's own tooltip |
| BulletHell | the mini-game |
| DebugMenu | parts replacing the game's debug text |
| HungerInfo, LocatorBar | replacing the game's own bars |
| Schematica | reading schematic files and drawing blocks through the game |
| Panorama command | the capture |
| Skin change | not connected |

Global settings without effect: Renderer, Highlight copy text, Shown profile picture.

**Modules blocked by server:** the original downloads [`blocked.json`](https://raw.githubusercontent.com/marioCST/oderso-stuff/refs/heads/main/blocked.json), a list of modules it turns off on some servers. This version does not download it and has no internet access of its own, so those modules stay available. Only the limits written inside the modules apply. Check the rules of the server you play on.
