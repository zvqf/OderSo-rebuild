# Modules

Generated from the code by `tools/docgen.cpp`. 107 modules. See [status.md](status.md) for what works in the game.

Every module also has: `enabled`, `favorite`, `Key` (shortcut), `Visible` (shown in the Arraylist) and `Reset settings`.

| Module | Description |
|---|---|
| [AntiSpam](#antispam) | Prevents chat from getting spammed |
| [ArmorHUD](#armorhud) | Displays your armor |
| [Arraylist](#arraylist) | Display your enabled modules on the HUD! |
| [ArrowsCount](#arrowscount) | Displays the amount of arrows in your inventory |
| [AutoJump](#autojump) | Automatically jumps |
| [BPS](#bps) | Displays the blocks per second you are travelling at |
| [BetterGrass](#bettergrass) | Makes grass and related blocks use the top texture on the sides |
| [BetterTooltips](#bettertooltips) | Shows more information for items when hovering them |
| [Biome](#biome) | Displays the current biome |
| [BlockOutline](#blockoutline) | Replaces the block outline color |
| [BlockOverlay](#blockoverlay) | Displays an image at the block you're looking at |
| [BossBar](#bossbar) | Modifies the boss bar |
| [BulletHell](#bullethell) | Simple bullet hell minigame (CHECK SETTINGS FOR CONTROLS) |
| [CPS](#cps) | Displays CPS |
| [CPSLimiter](#cpslimiter) | Limits CPS |
| [Chat](#chat) | Modifies the chat |
| [ChunkBorders](#chunkborders) | Displays chunk borders |
| [CinematicCamera](#cinematiccamera) | Smooths camera movement |
| [ClickGui](#clickgui) | The clickgui - toggle everything just by clicking on it! |
| [Clock](#clock) | Displays the system's time |
| [CloudChanger](#cloudchanger) | Changes the clouds |
| [ColorGrading](#colorgrading) | Changes the overall color appearance of the game |
| [ComboCounter](#combocounter) | Displays your combo |
| [Compass](#compass) | Compass. |
| [ConDisplay](#condisplay) | Displays controller input |
| [Coordinates](#coordinates) | Displays your coordinates |
| [CustomCrosshair](#customcrosshair) | Renders a custom crosshair in place of the standard one |
| [CustomHitSound](#customhitsound) | Plays a custom sound when an entity gets hit |
| [DCPrevent](#dcprevent) | Prevents double clicks, delay may need adjustment |
| [DayTime](#daytime) | Displays level time |
| [DaysPlayed](#daysplayed) | Modifies the days played text |
| [DeathLogger](#deathlogger) | Logs where you died in chat |
| [DebugMenu](#debugmenu) | Displays information like Minecraft Java's F3 debug menu |
| [DebugUtils](#debugutils) | Miscellaneous debug utilities |
| [DynamicLighting](#dynamiclighting) | Visually adjusts block lighting when holding a block emitting light (e.g. torch) |
| [EffectDisplay](#effectdisplay) | Displays your current effects |
| [EntityCulling](#entityculling) | Stops entities that aren't visible to the player from being rendered (may be inaccurate) |
| [FOVChanger](#fovchanger) | Changes the field of view setting outside of it's normal bounds |
| [FPS](#fps) | Displays FPS |
| [FastInventory](#fastinventory) | Opens the inventory client-side |
| [FogColor](#fogcolor) | Changes the fog color |
| [Freelook](#freelook) | Look around freely without moving your rotation. |
| [Fullbright](#fullbright) | Puts your gamma to max. |
| [GlintColor](#glintcolor) | Allows you to change the color of enchant glint on items and armor. |
| [GuiScaleChanger](#guiscalechanger) | Changes the gui scale |
| [HealthWarning](#healthwarning) | Shows a colored border when your health goes below a certain value |
| [Hitbox](#hitbox) | Renders the hitbox of entities in sight |
| [HiveMapAvoider](#hivemapavoider) | Avoids maps on hive (sends to hub, requeue afterwards is optional) |
| [HiveUtils](#hiveutils) | Different utilities for TheHive |
| [HungerInfo](#hungerinfo) | Shows saturation, exhaustion and the food restored by the held item on the hunger bar |
| [HurtColor](#hurtcolor) | Changes the hit color |
| [Hurtcam](#hurtcam) | Modifies hurt cam rotation behavior |
| [ItemPhysics](#itemphysics) | Changes rotation behavior of dropped items |
| [Keystrokes](#keystrokes) | Displays keystrokes |
| [Level](#level) | Shows you the percentage of the experience bar |
| [LightOverlay](#lightoverlay) | Shows the light level on top of blocks and whether monsters can spawn |
| [LocatorBar](#locatorbar) | Various modifications for the locator bar |
| [LowBob](#lowbob) | Removes the slight camera bobbing when view bobbing is enabled |
| [LowFire](#lowfire) | Lowers the fire overlay |
| [MessageLogger](#messagelogger) | Logs all chat messages and writes them into a file |
| [Minimap](#minimap) | Displays a small map of your surroundings |
| [ModernKeyHandling](#modernkeyhandling) | Continues movement when closing GUIs when their respective keys are pressed |
| [MotionBlur](#motionblur) | Blurs the world when you move or turn |
| [Nametag](#nametag) | Modifies nametags |
| [Nick](#nick) | Changes your name CLIENT SIDE to Nicked or what you input using .nick |
| [NightMode](#nightmode) | Darkens the environment. |
| [NoAnimTextures](#noanimtextures) | Disables animated textures (e.g. fire) |
| [NoFilter](#nofilter) | Disables the built in swearing censorship. |
| [NoRender](#norender) | Prevents certain things from being rendered |
| [Notifications](#notifications) | Displays additional notifications |
| [NullMovement](#nullmovement) | Makes you move in the direction of the latest movement key pressed when holding both |
| [PackDisplay](#packdisplay) | Displays applied texture packs |
| [PaperDoll](#paperdoll) | Modifies the paper doll |
| [ParticleMultiplier](#particlemultiplier) | Multiplies crit particles |
| [PickUp](#pickup) | Notifies you when you picked up an item |
| [Ping](#ping) | Displays ping (local = singleplayer world) |
| [Position](#position) | Modifies the position text |
| [PotionCount](#potioncount) | Displays the amount of potions in your inventory |
| [ReachDisplay](#reachdisplay) | Displays your reach. |
| [RenderDistance](#renderdistance) | Modifies Minecraft's render distance |
| [Requeue](#requeue) | Requeues once, uses settings from HiveUtils |
| [Schematica](#schematica) | Renders a schematic file (beta) |
| [Scoreboard](#scoreboard) | Modifies the scoreboard |
| [Screenshot](#screenshot) | Takes a screenshot |
| [ServerDisplay](#serverdisplay) | Displays the server you're playing on |
| [ShulkerPreview](#shulkerpreview) | Displays contents of a shulker box when hovered |
| [SkinStealer](#skinstealer) | Steal skins or capes from other players or the texture(s) of regular entities |
| [SlimeChunk](#slimechunk) | Displays slime chunks around you |
| [SnapLook](#snaplook) | Sets perspective to third person while the module is active |
| [StickSensitivity](#sticksensitivity) | More precise stick sensitivity options |
| [Stopwatch](#stopwatch) | A simple stopwatch |
| [Subtitles](#subtitles) | Displays subtitles for sounds, like in Minecraft: Java Edition |
| [Swing](#swing) | Custom attack swing animations |
| [TNTTimer](#tnttimer) | Displays the time until a TNT block explodes |
| [Tablist](#tablist) | Displays the name of every user on the server. |
| [TextHotkey](#texthotkey) | Sends messages, commands or client commands in chat! |
| [TimeChanger](#timechanger) | Changes the local time |
| [ToggleSneak](#togglesneak) | Toggles the sneak state when pressing the sneak key |
| [ToggleSprint](#togglesprint) | Toggles the sprint state when pressing the sprint key |
| [TotemCount](#totemcount) | Displays the amount of totems in your inventory |
| [Twerk](#twerk) | Crouch Spam. |
| [ViewModel](#viewmodel) | Custom item view model. |
| [Waila](#waila) | Displays the type of the block or entity you're looking at |
| [Watermark](#watermark) | Displays the watermark |
| [Waypoints](#waypoints) | Shows holograms for user-defined coordinates. |
| [WeatherChanger](#weatherchanger) | Changes the weather |
| [Zoom](#zoom) | Zoom in or out! |

## AntiSpam

Prevents chat from getting spammed

Default key: none.

No settings of its own.

## ArmorHUD

Displays your armor

Default key: none. Draws on the HUD: move it in the HUD editor.

| Setting | Type | Default | Range or choices | Description |
|---|---|---|---|---|
| Anchor | choice | Top left | Top left, Top right, Bottom left, Bottom right |  |
| Centered horizontally | on/off | off |  |  |
| Centered vertically | on/off | off |  |  |
| Font | choice | Noto Sans | Noto Sans, Mojangles |  |
| Size | number | 1 | 0.5 to 2 |  |
| Slot background | on/off | off |  | Displays hotbar slots behind the armor |
| Padding | number | 0 | 0 to 5 |  |
| Ignore empty slots | on/off | off |  | Ignores empty slots when rendering the ArmorHUD |
| Orientation | choice | Horizontal | Horizontal, Vertical |  |
| Armor | on/off | on |  | Displays armor |
| Main hand | on/off | on |  | Displays the main hand |
| Offhand | on/off | on |  | Displays the offhand |
| Durability Display | choice | None | None, Percentage, Durability | Displays the durability of your armor and held item |
| Damage bar | on/off | on |  |  |

## Arraylist

Display your enabled modules on the HUD!

Default key: none.

| Setting | Type | Default | Range or choices | Description |
|---|---|---|---|---|
| Color Speed | number | 2 | 1 to 5 | Rainbow text speed |
| Saturation | number | 0.5 | 0 to 1 | Rainbow text saturation |
| Background | on/off | on |  | Renders a background behind the text |
| ClickToggle | on/off | on |  | Toggle modules in Arraylist by clicking |
| Keybinds | on/off | on |  | Shows module keybinds |
| Color | color | rgba(255, 255, 255, -1) |  | Background color |
| Opacity | number | 0.8 | 0 to 1 | Background opacity |

## ArrowsCount

Displays the amount of arrows in your inventory

Default key: none. Draws on the HUD: move it in the HUD editor.

| Setting | Type | Default | Range or choices | Description |
|---|---|---|---|---|
| Anchor | choice | Top left | Top left, Top right, Bottom left, Bottom right |  |
| Centered horizontally | on/off | off |  |  |
| Centered vertically | on/off | off |  |  |
| Font | choice | Noto Sans | Noto Sans, Mojangles |  |
| Shadow | on/off | on |  | Displays a shadow behind the text |
| Rainbow text | on/off | off |  |  |
| Text color | color | rgba(200, 200, 200, -1) |  |  |
| Mod text type | choice | Prefix | None, Prefix, Suffix | Whether the module should have a prefix, suffix or nothing |
| Background | on/off | off |  |  |
| Background color | color | rgba(0, 0, 0, 0.5) |  |  |
| Outline | on/off | off |  |  |
| Outline size | number | 1 | 1 to 4 |  |
| Outline color | color | rgba(0, 0, 0, 0.8) |  |  |
| Round corners | on/off | on |  |  |
| Roundness | number | 10 | 0.5 to 45 |  |
| Radius | number | 4.2 | 0.1 to 15 |  |
| Size | number | 1 | 0.5 to 2 |  |
| Brackets | on/off | on |  | Adds brackets around text |
| Show item | on/off | on |  | Shows an arrow next to the text |

## AutoJump

Automatically jumps

Default key: none.

No settings of its own.

## BPS

Displays the blocks per second you are travelling at

Default key: none. Draws on the HUD: move it in the HUD editor.

| Setting | Type | Default | Range or choices | Description |
|---|---|---|---|---|
| Anchor | choice | Top left | Top left, Top right, Bottom left, Bottom right |  |
| Centered horizontally | on/off | off |  |  |
| Centered vertically | on/off | off |  |  |
| Font | choice | Noto Sans | Noto Sans, Mojangles |  |
| Shadow | on/off | on |  | Displays a shadow behind the text |
| Rainbow text | on/off | off |  |  |
| Text color | color | rgba(200, 200, 200, -1) |  |  |
| Mod text type | choice | Prefix | None, Prefix, Suffix | Whether the module should have a prefix, suffix or nothing |
| Background | on/off | off |  |  |
| Background color | color | rgba(0, 0, 0, 0.5) |  |  |
| Outline | on/off | off |  |  |
| Outline size | number | 1 | 1 to 4 |  |
| Outline color | color | rgba(0, 0, 0, 0.8) |  |  |
| Round corners | on/off | on |  |  |
| Roundness | number | 10 | 0.5 to 45 |  |
| Radius | number | 4.2 | 0.1 to 15 |  |
| Size | number | 1 | 0.5 to 2 |  |
| Brackets | on/off | on |  | Adds brackets around text |

## BetterGrass

Makes grass and related blocks use the top texture on the sides

Default key: none.

| Setting | Type | Default | Range or choices | Description |
|---|---|---|---|---|
| Mode | choice | Fancy | Fancy, Fast | Render mode (fancy = checks diagonal blocks; fast = always changes side textures to top texture) |

## BetterTooltips

Shows more information for items when hovering them

Default key: none.

| Setting | Type | Default | Range or choices | Description |
|---|---|---|---|---|
| Hotbar tooltips | choice | Full | Full, Name only, Disabled | How hotbar item tooltips are displayed |
| Map scale | on/off | on |  | Shows the map scale of filled maps |
| Map preview | on/off | on |  | Shows a preview of filled maps |
| Damage | on/off | on |  | Shows item damage |
| Hunger bars | on/off | on |  | Shows how much hunger and saturation is restored |
| Food effects | on/off | on |  | Shows the effects food gives or removes |
| Beehive info | on/off | on |  | Shows the bees and honey level of beehives and bee nests |
| Rarity | on/off | on |  | Shows the rarity of items |
| Item name | on/off | on |  | Shows the item name |
| Item ID | on/off | on |  | Shows the item's ID |
| Item tag count | on/off | on |  | Shows the amount of tags the item has |
| Disable enchantments | on/off | off |  | Disables enchantments |
| Replace enchantments | on/off | off |  | Replaces enchantments with enchanted books |

## Biome

Displays the current biome

Default key: none. Draws on the HUD: move it in the HUD editor.

| Setting | Type | Default | Range or choices | Description |
|---|---|---|---|---|
| Anchor | choice | Top left | Top left, Top right, Bottom left, Bottom right |  |
| Centered horizontally | on/off | off |  |  |
| Centered vertically | on/off | off |  |  |
| Font | choice | Noto Sans | Noto Sans, Mojangles |  |
| Shadow | on/off | on |  | Displays a shadow behind the text |
| Rainbow text | on/off | off |  |  |
| Text color | color | rgba(200, 200, 200, -1) |  |  |
| Mod text type | choice | Prefix | None, Prefix | Whether the module should have a prefix or nothing |
| Background | on/off | off |  |  |
| Background color | color | rgba(0, 0, 0, 0.5) |  |  |
| Outline | on/off | off |  |  |
| Outline size | number | 1 | 1 to 4 |  |
| Outline color | color | rgba(0, 0, 0, 0.8) |  |  |
| Round corners | on/off | on |  |  |
| Roundness | number | 10 | 0.5 to 45 |  |
| Radius | number | 4.2 | 0.1 to 15 |  |
| Size | number | 1 | 0.5 to 2 |  |
| Brackets | on/off | on |  | Adds brackets around text |
| Biome color | on/off | on |  | Uses the biome's color as text color |

## BlockOutline

Replaces the block outline color

Default key: none.

| Setting | Type | Default | Range or choices | Description |
|---|---|---|---|---|
| Show through blocks | on/off | off |  |  |
| Rainbow | on/off | off |  | Rainbow colors |
| Outline | on/off | on |  |  |
| Outline color | color | rgba(255, 255, 255, -1) |  |  |
| Outline opacity | number | 1 | 0 to 1 |  |
| Outline size | number | 0 | 0 to 0.25 |  |
| Overlay | on/off | on |  |  |
| Overlay color | color | rgba(255, 255, 255, -1) |  |  |
| Overlay opacity | number | 0.75 | 0 to 1 |  |

## BlockOverlay

Displays an image at the block you're looking at

Default key: none.

| Setting | Type | Default | Range or choices | Description |
|---|---|---|---|---|
| Show through blocks | on/off | off |  |  |
| Color | color | rgba(255, 255, 255, 1) |  |  |
| Full block | on/off | off |  | Covers the full block instead of just the side you're looking at |

## BossBar

Modifies the boss bar

Default key: none. Draws on the HUD: move it in the HUD editor.

| Setting | Type | Default | Range or choices | Description |
|---|---|---|---|---|
| Anchor | choice | Top left | Top left, Top right, Bottom left, Bottom right |  |
| Centered horizontally | on/off | off |  |  |
| Centered vertically | on/off | off |  |  |
| Disable | on/off | off |  | Disables the boss bar |
| Move | on/off | on |  | Makes the boss bar movable |

## BulletHell

Simple bullet hell minigame (CHECK SETTINGS FOR CONTROLS)

Default key: none. Draws on the HUD: move it in the HUD editor.

| Setting | Type | Default | Range or choices | Description |
|---|---|---|---|---|
| Anchor | choice | Top left | Top left, Top right, Bottom left, Bottom right |  |
| Centered horizontally | on/off | off |  |  |
| Centered vertically | on/off | off |  |  |
| Scale | number | 1 | 0.1 to 5 | Game's scale, multiplied with 640x480 |
| Shoot | key | Z |  | The key to shoot with |
| Bomb | key | X |  | The key to use bombs with |
| Focus | key | Shift |  | The key to focus with |
| Left | key | LEFT |  | The key to move left with |
| Right | key | RIGHT |  | The key to move right with |
| Up | key | UP |  | The key to move up with (+ menu navigation) |
| Down | key | DOWN |  | The key to move down with (+ menu navigation) |
| Pause/Back | key | ESCAPE |  | The key to pause with (or go back in the difficult and mode selection menu) |
| Select | key | RETURN |  | The key to select an option in a menu with |

## CPS

Displays CPS

Default key: none. Draws on the HUD: move it in the HUD editor.

| Setting | Type | Default | Range or choices | Description |
|---|---|---|---|---|
| Anchor | choice | Top left | Top left, Top right, Bottom left, Bottom right |  |
| Centered horizontally | on/off | off |  |  |
| Centered vertically | on/off | off |  |  |
| Font | choice | Noto Sans | Noto Sans, Mojangles |  |
| Shadow | on/off | on |  | Displays a shadow behind the text |
| Rainbow text | on/off | off |  |  |
| Text color | color | rgba(200, 200, 200, -1) |  |  |
| Mod text type | choice | Prefix | None, Prefix, Suffix | Whether the module should have a prefix, suffix or nothing |
| Background | on/off | off |  |  |
| Background color | color | rgba(0, 0, 0, 0.5) |  |  |
| Outline | on/off | off |  |  |
| Outline size | number | 1 | 1 to 4 |  |
| Outline color | color | rgba(0, 0, 0, 0.8) |  |  |
| Round corners | on/off | on |  |  |
| Roundness | number | 10 | 0.5 to 45 |  |
| Radius | number | 4.2 | 0.1 to 15 |  |
| Size | number | 1 | 0.5 to 2 |  |
| Brackets | on/off | on |  | Adds brackets around text |
| Right CPS | on/off | on |  | Shows CPS of the right button |
| Separator | choice | - | -, \| |  |

## CPSLimiter

Limits CPS

Default key: none.

| Setting | Type | Default | Range or choices | Description |
|---|---|---|---|---|
| Limit left | on/off | on |  |  |
| Delay left | integer | 18 | 1 to 1000 | Delay in milliseconds for the left mouse button |
| Limit right | on/off | on |  |  |
| Delay right | integer | 18 | 1 to 1000 | Delay in milliseconds for the right mouse button |

## Chat

Modifies the chat

Default key: none. Draws on the HUD: move it in the HUD editor.

| Setting | Type | Default | Range or choices | Description |
|---|---|---|---|---|
| Anchor | choice | Top left | Top left, Top right, Bottom left, Bottom right |  |
| Centered horizontally | on/off | off |  |  |
| Centered vertically | on/off | off |  |  |
| Disable | on/off | off |  | Disables the chat from being rendered |
| No background | on/off | off |  | Removes the background from chat messages |
| Move | on/off | on |  | Makes the chat movable |
| Chat heads | on/off | off |  | Shows the head of the player in front of their messages |
| Isometric heads | on/off | off |  | Displays the heads in an isometric view |
| Scale | number | 1 | 0.5 to 2 | Size of the chat |
| Max width | integer | 40 | 10 to 100 | Maximum width of the chat |
| Max height | integer | 50 | 10 to 100 | Maximum height of the chat |

## ChunkBorders

Displays chunk borders

Default key: none.

| Setting | Type | Default | Range or choices | Description |
|---|---|---|---|---|
| Show grid | on/off | on |  |  |
| Grid color | color | rgba(255, 255, 0, 1) |  |  |
| Show cell borders | on/off | off |  | Displays the cell borders (every 4th block) |
| Cell border color | color | rgba(255, 0, 155, 0.61) |  |  |
| Cell side color | color | rgba(255, 0, 0, 0.5) |  |  |
| Cube outline color | color | rgba(64, 64, 255, 1) |  |  |

## CinematicCamera

Smooths camera movement

Default key: none.

| Setting | Type | Default | Range or choices | Description |
|---|---|---|---|---|
| Sensitivity multiplier | number | 1 | 0.1 to 5 |  |

## ClickGui

The clickgui - toggle everything just by clicking on it!

Default key: L.

| Setting | Type | Default | Range or choices | Description |
|---|---|---|---|---|
| Show Tooltips | on/off | on |  | Shows this |
| Category | choice |   | General GUI, Background, Modules, Configs, Settings, Buttons, ClickGUI,   | What category of settings to change |
| Accent color | color | rgba(255, 255, 255, 0.15) |  |  |
| Accent outline color | color | rgba(255, 255, 255, 0.45) |  |  |
| Accent hover opacity | number | 0.35 | 0 to 1 |  |
| GUI width | number | 0.75 | 0.55 to 1 | Width of the ClickGui relative to the game window |
| GUI height | number | 0.75 | 0.55 to 1 | Height of the ClickGui relative to the game window |
| Module sect. top | number | 0.1 | 0.05 to 0.35 | How far down the module section starts |
| Module sect. left | number | 0.2 | 0.05 to 0.5 | How far right the module section starts |
| Rounding radius | number | 8.4 | 0 to 15 | Roundness of GUI corners |
| Rounding smoothness | number | 10 | 0.5 to 20 | Smoothness of GUI corners (lower = smoother) |
| Rounding outline size | number | 1 | 0 to 2 | Outline size of GUI corners |
| Custom background | on/off | off |  | Renders a custom background image. The background will get resized to the GUI size |
| Use GIF | on/off | off |  | Uses an animated GIF instead of a static image |
| Background opacity | number | 0.5 | 0 to 1 |  |
| BG color | color | rgba(0, 0, 0, 0.65) |  |  |
| BG outline color | color | rgba(0, 0, 0, 0.85) |  |  |
| Light backdrop color | color | rgba(191, 191, 191, 0.25) |  |  |
| Dark backdrop color | color | rgba(64, 64, 64, 0.75) |  |  |
| Enabled modules on top | on/off | off |  | Shows enabled modules first |
| Keep search text | on/off | on |  | Keeps the text in the searchbar when switch mod menu sections |
| Override accent  | on/off | off |  | Set a different color for modules |
| Module color | color | rgba(255, 255, 255, 0.15) |  |  |
| Module outline color | color | rgba(255, 255, 255, 0.45) |  |  |
| Module hover opacity | number | 0.35 | 0 to 1 |  |
| Modules per row | integer | 4 | 2 to 10 | Number of modules shown in one row |
| Modules per col | integer | 3 | 2 to 10 | Number of modules shown in one column |
| Padding | number | 10 | 0 to 20 | Space between each module |
| Corner radius | number | 4.2 | 0 to 10 | Roundness of module corners |
| Override accent   | on/off | off |  | Set a different color for configs |
| Config color | color | rgba(255, 255, 255, 0.15) |  |  |
| Config outline color | color | rgba(255, 255, 255, 0.45) |  |  |
| Config hover opacity | number | 0.35 | 0 to 1 |  |
| Configs per row | integer | 5 | 2 to 10 | Number of configs shown in one row |
| Configs per col | integer | 4 | 2 to 10 | Number of configs shown in one column |
| Padding  | number | 10 | 0 to 20 | Space between each config |
| Corner roundness | number | 4.2 | 0 to 10 | Roundness of config corners |
| Override accent    | on/off | off |  | Set a different color for the settings background |
| Settings BG color | color | rgba(255, 255, 255, 0.15) |  |  |
| Settings BG outline color | color | rgba(255, 255, 255, 0.45) |  |  |
| Corner rounding | number | 3.4 | 0 to 15 | Roundness of settings background corners |
| Override accent | on/off | off |  | Set a different color for buttons (tabs on left, back, exit, etc) |
| Button color | color | rgba(255, 255, 255, 0.15) |  |  |
| Button outline color | color | rgba(255, 255, 255, 0.45) |  |  |
| Button hover opacity | number | 0.35 | 0 to 1 |  |
| Enabled button col | color | rgba(64, 230, 64, 1) |  |  |
| Disabled button col | color | rgba(230, 64, 64, 1) |  |  |
| Blocked button col | color | rgba(128, 128, 128, 1) |  |  |
| Hover brightness | number | 1.1 | 0 to 2 | How bright the toggle buttons get when you hover over them (&lt;1 darker, >1 brighter) |
| Roundness radius | number | 4.2 | 0 to 10 | Roundness of buttons corners |
| Disable on move | on/off | off |  | Disables the clickgui when moving |
| Disable on damage | on/off | off |  | Disables the clickgui when taking damage |
| Display new | on/off | on |  | Displays NEW for recently added modules/settings |
| Open animation | on/off | on |  | Plays a slight animation when opening the clickgui |
| Module move speed | integer | 1 | 1 to 10 | How many pixels a module should move in HUD Editor when pressing an error key |

## Clock

Displays the system's time

Default key: none. Draws on the HUD: move it in the HUD editor.

| Setting | Type | Default | Range or choices | Description |
|---|---|---|---|---|
| Anchor | choice | Top left | Top left, Top right, Bottom left, Bottom right |  |
| Centered horizontally | on/off | off |  |  |
| Centered vertically | on/off | off |  |  |
| Font | choice | Noto Sans | Noto Sans, Mojangles |  |
| Shadow | on/off | on |  | Displays a shadow behind the text |
| Rainbow text | on/off | off |  |  |
| Text color | color | rgba(200, 200, 200, -1) |  |  |
| Mod text type | choice | Prefix | None, Prefix | Whether the module should have a prefix or nothing |
| Background | on/off | off |  |  |
| Background color | color | rgba(0, 0, 0, 0.5) |  |  |
| Outline | on/off | off |  |  |
| Outline size | number | 1 | 1 to 4 |  |
| Outline color | color | rgba(0, 0, 0, 0.8) |  |  |
| Round corners | on/off | on |  |  |
| Roundness | number | 10 | 0.5 to 45 |  |
| Radius | number | 4.2 | 0.1 to 15 |  |
| Size | number | 1 | 0.5 to 2 |  |
| Brackets | on/off | on |  | Adds brackets around text |
| Time format | choice | 24 hours | 24 hours, 12 hours |  |
| Time separator | choice | : | :, . |  |
| Seconds | on/off | off |  |  |
| Date | on/off | on |  |  |
| Full year | on/off | on |  |  |
| Date format | choice | DDMMYY | DDMMYY, MMDDYY, YYMMDD |  |
| Date separator | choice | . | ., -, / |  |

## CloudChanger

Changes the clouds

Default key: none.

| Setting | Type | Default | Range or choices | Description |
|---|---|---|---|---|
| Disable | on/off | off |  | Disables the clouds |
| Change colors | on/off | on |  | Whether to change the clouds' colors |
| Rainbow | on/off | off |  | Rainbow colored clouds |
| Color | color | rgba(255, 255, 255, -1) |  | Cloud color |
| Opacity | number | 0.7 | 0 to 1 | Opacity of the clouds ("Fancy" graphics mode only) |
| Change height | on/off | on |  | Whether to change the clouds' height |
| Height modifier | number | 0 | -200 to 200 |  |

## ColorGrading

Changes the overall color appearance of the game

Default key: none.

| Setting | Type | Default | Range or choices | Description |
|---|---|---|---|---|
| Saturation | number | 1 | 0 to 5 | Color strength, 0 is grayscale |
| Contrast | number | 1 | 0 to 2 | Difference between dark and bright colors |
| Brightness | number | 1 | 0 to 2 | Adjusts the overall brightness |
| Hue | number | 0 | -180 to 180 | Rotates all colors around the color wheel |

## ComboCounter

Displays your combo

Default key: none. Draws on the HUD: move it in the HUD editor.

| Setting | Type | Default | Range or choices | Description |
|---|---|---|---|---|
| Anchor | choice | Top left | Top left, Top right, Bottom left, Bottom right |  |
| Centered horizontally | on/off | off |  |  |
| Centered vertically | on/off | off |  |  |
| Font | choice | Noto Sans | Noto Sans, Mojangles |  |
| Shadow | on/off | on |  | Displays a shadow behind the text |
| Rainbow text | on/off | off |  |  |
| Text color | color | rgba(200, 200, 200, -1) |  |  |
| Mod text type | choice | Prefix | None, Prefix, Suffix | Whether the module should have a prefix, suffix or nothing |
| Background | on/off | off |  |  |
| Background color | color | rgba(0, 0, 0, 0.5) |  |  |
| Outline | on/off | off |  |  |
| Outline size | number | 1 | 1 to 4 |  |
| Outline color | color | rgba(0, 0, 0, 0.8) |  |  |
| Round corners | on/off | on |  |  |
| Roundness | number | 10 | 0.5 to 45 |  |
| Radius | number | 4.2 | 0.1 to 15 |  |
| Size | number | 1 | 0.5 to 2 |  |
| Brackets | on/off | on |  | Adds brackets around text |

## Compass

Compass.

Default key: none. Draws on the HUD: move it in the HUD editor.

| Setting | Type | Default | Range or choices | Description |
|---|---|---|---|---|
| Anchor | choice | Top left | Top left, Top right, Bottom left, Bottom right |  |
| Centered horizontally | on/off | off |  |  |
| Centered vertically | on/off | off |  |  |
| Size | number | 1 | 0.5 to 2 |  |
| Color | color | rgba(255, 255, 255, 0.5) |  |  |
| Range | integer | 90 | 45 to 180 | Horizontal range |
| Show Waypoints | on/off | on |  | Shows waypoints set with .waypoints |

## ConDisplay

Displays controller input

Default key: none. Draws on the HUD: move it in the HUD editor.

| Setting | Type | Default | Range or choices | Description |
|---|---|---|---|---|
| Anchor | choice | Top left | Top left, Top right, Bottom left, Bottom right |  |
| Centered horizontally | on/off | off |  |  |
| Centered vertically | on/off | off |  |  |
| Font | choice | Noto Sans | Noto Sans, Mojangles |  |
| Shadow | on/off | off |  | Displays a shadow behind the text |
| Rainbow text | on/off | off |  | Rainbow colored text |
| Text color | color | rgba(255, 255, 255, -1) |  | Custom text color |
| Size | number | 1 | 0.5 to 2 | Size of the mod |
| Smoothness | number | 10 | 1 to 45 | Smoothness of rounded corners |
| Radius | number | 4.2 | 0.1 to 15 | Radius of the background of trigger and shoulder buttons |
| Animation | on/off | on |  | Fades the color when pressing or unpressing |
| Animation speed | number | 6 | 2 to 12 | The speed of the fading |
| Button layout | choice | Generic | Generic, Xbox, PlayStation, Nintendo Switch | Different button layout modes |
| Background | color | rgba(51, 51, 51, 1) |  | Background/Unpressed button color |
| Pressed | color | rgba(255, 0, 0, 1) |  | Pressed button color |
| Stick unpressed | color | rgba(153, 153, 153, 1) |  | Stick color if not pressed |
| Stick pressed | color | rgba(204, 204, 204, 1) |  | Stick color if pressed |

## Coordinates

Displays your coordinates

Default key: none. Draws on the HUD: move it in the HUD editor.

| Setting | Type | Default | Range or choices | Description |
|---|---|---|---|---|
| Anchor | choice | Top left | Top left, Top right, Bottom left, Bottom right |  |
| Centered horizontally | on/off | off |  |  |
| Centered vertically | on/off | off |  |  |
| Font | choice | Noto Sans | Noto Sans, Mojangles |  |
| Shadow | on/off | on |  | Displays a shadow behind the text |
| Rainbow text | on/off | off |  |  |
| Text color | color | rgba(200, 200, 200, -1) |  |  |
| Mod text type | choice | Prefix | None, Prefix | Whether the module should have a prefix or nothing |
| Background | on/off | off |  |  |
| Background color | color | rgba(0, 0, 0, 0.5) |  |  |
| Outline | on/off | off |  |  |
| Outline size | number | 1 | 1 to 4 |  |
| Outline color | color | rgba(0, 0, 0, 0.8) |  |  |
| Round corners | on/off | on |  |  |
| Roundness | number | 10 | 0.5 to 45 |  |
| Radius | number | 4.2 | 0.1 to 15 |  |
| Size | number | 1 | 0.5 to 2 |  |
| Brackets | on/off | on |  | Adds brackets around text |
| Show X | on/off | on |  | Shows your X coordinate |
| Show Y | on/off | on |  | Shows your Y coordinate |
| Show Z | on/off | on |  | Shows your Z coordinate |
| Separator | choice | , | ,,  -,  \| |  |
| Copy coords | key | none |  |  |
| Decimal | on/off | on |  | Shows decimals |
| Show in chat | on/off | off |  | Shows coordinates in chat |

## CustomCrosshair

Renders a custom crosshair in place of the standard one

Default key: none.

| Setting | Type | Default | Range or choices | Description |
|---|---|---|---|---|
| Third person crosshair | on/off | off |  | Makes the crosshair visible in third person |
| Custom crosshair | on/off | on |  | Use a custom image for the crosshair |
| Custom crosshair size | on/off | off |  |  |
| Crosshair size | number | 16 | 1 to 128 | Size of the crosshair |
| Crosshair editor | button |  |  | Create a custom crosshair (saved crosshairs aren't affected directly, unless the current crosshair is loaded) |
| Custom color | on/off | off |  |  |
| Color | color | rgba(255, 255, 255, 0.5) |  |  |
| Hit helper | on/off | off |  | Helps targeting entities |
| Hit helper color | color | rgba(255, 0, 0, 0.5) |  |  |

## CustomHitSound

Plays a custom sound when an entity gets hit

Default key: none.

| Setting | Type | Default | Range or choices | Description |
|---|---|---|---|---|
| Volume | number | 0.75 | 0 to 1 |  |

## DCPrevent

Prevents double clicks, delay may need adjustment

Default key: none.

| Setting | Type | Default | Range or choices | Description |
|---|---|---|---|---|
| Delay | integer | 10 | 5 to 20 | Delay in milliseconds between clicks |

## DayTime

Displays level time

Default key: none. Draws on the HUD: move it in the HUD editor.

| Setting | Type | Default | Range or choices | Description |
|---|---|---|---|---|
| Anchor | choice | Top left | Top left, Top right, Bottom left, Bottom right |  |
| Centered horizontally | on/off | off |  |  |
| Centered vertically | on/off | off |  |  |
| Font | choice | Noto Sans | Noto Sans, Mojangles |  |
| Shadow | on/off | on |  | Displays a shadow behind the text |
| Rainbow text | on/off | off |  |  |
| Text color | color | rgba(200, 200, 200, -1) |  |  |
| Mod text type | choice | Prefix | None, Prefix | Whether the module should have a prefix or nothing |
| Background | on/off | off |  |  |
| Background color | color | rgba(0, 0, 0, 0.5) |  |  |
| Outline | on/off | off |  |  |
| Outline size | number | 1 | 1 to 4 |  |
| Outline color | color | rgba(0, 0, 0, 0.8) |  |  |
| Round corners | on/off | on |  |  |
| Roundness | number | 10 | 0.5 to 45 |  |
| Radius | number | 4.2 | 0.1 to 15 |  |
| Size | number | 1 | 0.5 to 2 |  |
| Brackets | on/off | on |  | Adds brackets around text |
| DayTime format | choice | Ticks | Ticks, 24 hours, 12 hours | Day time format |

## DaysPlayed

Modifies the days played text

Default key: none. Draws on the HUD: move it in the HUD editor.

| Setting | Type | Default | Range or choices | Description |
|---|---|---|---|---|
| Anchor | choice | Top left | Top left, Top right, Bottom left, Bottom right |  |
| Centered horizontally | on/off | off |  |  |
| Centered vertically | on/off | off |  |  |
| Disable | on/off | off |  | Disables the position text from being rendered |
| No background | on/off | off |  | Removes the background from the position text |
| Move | on/off | on |  | Makes the days played text movable |

## DeathLogger

Logs where you died in chat

Default key: none.

| Setting | Type | Default | Range or choices | Description |
|---|---|---|---|---|
| Create Waypoint | on/off | off |  | Creates a Waypoint after dying |

## DebugMenu

Displays information like Minecraft Java's F3 debug menu

Default key: F3.

| Setting | Type | Default | Range or choices | Description |
|---|---|---|---|---|
| World information | on/off | on |  | Displays various information about the world |
| Device information | on/off | on |  | Displays some information about your device and the hit target |
| Crosshair | on/off | on |  | Displays a custom crosshair showing the three axis |
| Ignore paper doll | on/off | off |  | Ignores whether the paper doll is rendered or not |
| Block light format | choice | Sky, Block | Sky, Block | The light format to use for block light level |
| Background | on/off | on |  | Renders a background behind the text |
| Background color | color | rgba(80, 80, 80, 0.56) |  |  |
| Font | choice | Noto Sans | Noto Sans, Mojangles |  |
| Shadow | on/off | on |  | Displays a shadow behind the text |
| Rainbow text | on/off | off |  |  |
| Text color | color | rgba(255, 255, 255, -1) |  |  |
| Version | on/off | on |  | Shows your Minecraft version |
| FPS | on/off | on |  | Shows your FPS |
| World | on/off | on |  | Shows information about the current world |
| Server | on/off | on |  | Shows the server IP |
| Ping | on/off | on |  | Shows your ping |
| Player | on/off | on |  | Shows information about the player |
| Item | on/off | on |  | Shows information about the held item |
| Hardware | on/off | on |  | Shows information about your hardware |
| Hit target | on/off | on |  | Shows information about the block or entity you're looking at |

## DebugUtils

Miscellaneous debug utilities

Default key: none.

| Setting | Type | Default | Range or choices | Description |
|---|---|---|---|---|
| Block radius | integer | 10 | 1 to 20 | Radius of scanned blocks used by some debug utils |
| Refresh rate | integer | 10 | 1 to 40 | Interval of util refreshing |
| BlockStandingOn | on/off | on |  | Shows the block entities are standing on |
| [BlockStandingOn] Radius | number | 16 | 2 to 30 | The radius to check entities |
| [BlockStandingOn] Player color | color | rgba(255, 0, 0, 1) |  | Color of the block you're standing on |
| [BlockStandingOn] Entity color | color | rgba(0, 255, 0, 1) |  | Color of the block other entities are standing on |
| Collisions | on/off | on |  | Shows block collisions |
| [Collisions] Outline color | color | rgba(255, 255, 255, 1) |  | Color of the collision boxes |
| [Collisions] Radius | integer | 6 | 1 to 10 | Radius to check for collisions |
| HeightMap | on/off | on |  | Shows the highest blocks and highest blocks it can rain on |
| [HeightMap] Block color | color | rgba(0, 179, 0, 1) |  | Color of the highest blocks |
| [HeightMap] Rain color | color | rgba(0, 0, 128, 1) |  | Color of the highest block it can rain on |
| MobPath | on/off | off |  | Renders the path mobs take (local worlds only) |
| [MobPath] Box color | color | rgba(0, 0, 255, 0.5) |  | Color of path boxes |
| [MobPath] Current color | color | rgba(255, 0, 0, 0.5) |  | Color of the current box |
| [MobPath] Show goal | on/off | on |  | Displays the goal |
| [MobPath] Goal color | color | rgba(0, 255, 0, 0.5) |  | Color of the goal box |
| [MobPath] Show box type | on/off | on |  | Displays the box type |
| [MobPath] Text color | color | rgba(255, 255, 255, 1) |  | Color of the box type text |
| [MobPath] Show path | on/off | on |  | Shows the path as a line |
| NeighborsUpdate | on/off | off |  | Shows block updates (local worlds only) |
| [NeighborsUpdate] Box color | color | rgba(255, 255, 255, 1) |  | Color of the boxes |
| [NeighborsUpdate] Show update count | on/off | on |  | Show how often a block has been updated in a tick |
| [NeighborsUpdate] Text color | color | rgba(255, 255, 255, 1) |  | Color of the update count text |
| Note | on/off | on |  | Shows notes and instruments of note blocks |
| [Note] Show server warning | on/off | on |  | Shows a warning when used on a server |
| [Note] Use note color | on/off | on |  | Uses the note's color for the text |
| [Note] Text color | color | rgba(255, 255, 255, 1) |  |  |
| [Note] Displayed text | choice | Both | Note, Instrument, Both | If the note, the instrument or both should be shown |
| [Note] Displayed note | choice | Both | Note level, Note, Both | If the note level, the note itself or both should be shown |
| [Note] Displayed accidental | choice | Sharp | Sharp, Flat | Which accidental type should be shown for notes |
| PowerLevel | on/off | on |  | Shows the power level of redstone wires and repeater delay |
| [PowerLevel] Show power level | on/off | on |  | Shows the power level of redstone dust |
| [PowerLevel] Show repeater delay | on/off | on |  | Shows the delay of repeaters |
| [PowerLevel] Text color | color | rgba(255, 0, 0, 1) |  |  |
| Structures | on/off | off |  | Renders boxes of structures (local worlds only) |
| [Structures] Box color | color | rgba(255, 255, 255, 1) |  | Color of the structure's box |
| [Structures] Start color | color | rgba(0, 255, 0, 1) |  | Color of the start structure piece |
| [Structures] Piece color | color | rgba(0, 0, 255, 1) |  | Color of the structure pieces |
| WaterLevel | on/off | on |  | Shows the water level of water blocks |
| [WaterLevel] Box color | color | rgba(0, 255, 0, 0.15) |  | Color of boxes shown in water blocks |
| [WaterLevel] Show level text | on/off | on |  | Shows the water level text |
| [WaterLevel] Level text color | color | rgba(0, 0, 0, 1) |  | Color of the water level text |

## DynamicLighting

Visually adjusts block lighting when holding a block emitting light (e.g. torch)

Default key: none.

No settings of its own.

## EffectDisplay

Displays your current effects

Default key: none. Draws on the HUD: move it in the HUD editor.

| Setting | Type | Default | Range or choices | Description |
|---|---|---|---|---|
| Anchor | choice | Top left | Top left, Top right, Bottom left, Bottom right |  |
| Centered horizontally | on/off | off |  |  |
| Centered vertically | on/off | off |  |  |
| Font | choice | Noto Sans | Noto Sans, Mojangles |  |
| Size | number | 1 | 0.5 to 2 |  |
| Text displayed | choice | Both | Name & Level, Duration, Both | What text should be shown next to the effect's icon |

## EntityCulling

Stops entities that aren't visible to the player from being rendered (may be inaccurate)

Default key: none.

| Setting | Type | Default | Range or choices | Description |
|---|---|---|---|---|
| Ignore players | on/off | on |  | Ignores players |
| Check feet | on/off | on |  | Checks the feet position of an entity |
| Check head | on/off | on |  | Checks the head position of an entity |
| Minimum distance | number | 10 | 0 to 25 | Minimum distance to an entity to check if it should be culled |
| Max hitbox width | number | 5 | 0.1 to 20 | If a hitbox is wider than this value, the entity won't get culled |
| Max hitbox height | number | 5 | 0.1 to 20 | If a hitbox is higher than this value, the entity won't get culled |
| Max hitbox length | number | 5 | 0.1 to 20 | If a hitbox is longer than this value, the entity won't get culled |

## FOVChanger

Changes the field of view setting outside of it's normal bounds

Default key: none.

| Setting | Type | Default | Range or choices | Description |
|---|---|---|---|---|
| FOV | number | 60 | 0.01 to 160 |  |

## FPS

Displays FPS

Default key: none. Draws on the HUD: move it in the HUD editor.

| Setting | Type | Default | Range or choices | Description |
|---|---|---|---|---|
| Anchor | choice | Top left | Top left, Top right, Bottom left, Bottom right |  |
| Centered horizontally | on/off | off |  |  |
| Centered vertically | on/off | off |  |  |
| Font | choice | Noto Sans | Noto Sans, Mojangles |  |
| Shadow | on/off | on |  | Displays a shadow behind the text |
| Rainbow text | on/off | off |  |  |
| Text color | color | rgba(200, 200, 200, -1) |  |  |
| Mod text type | choice | Prefix | None, Prefix, Suffix | Whether the module should have a prefix, suffix or nothing |
| Background | on/off | off |  |  |
| Background color | color | rgba(0, 0, 0, 0.5) |  |  |
| Outline | on/off | off |  |  |
| Outline size | number | 1 | 1 to 4 |  |
| Outline color | color | rgba(0, 0, 0, 0.8) |  |  |
| Round corners | on/off | on |  |  |
| Roundness | number | 10 | 0.5 to 45 |  |
| Radius | number | 4.2 | 0.1 to 15 |  |
| Size | number | 1 | 0.5 to 2 |  |
| Brackets | on/off | on |  | Adds brackets around text |

## FastInventory

Opens the inventory client-side

Default key: none.

No settings of its own.

## FogColor

Changes the fog color

Default key: none.

| Setting | Type | Default | Range or choices | Description |
|---|---|---|---|---|
| Rainbow | on/off | on |  | Rainbow fog |
| Color | color | rgba(255, 0, 255, 1) |  | Custom fog color |

## Freelook

Look around freely without moving your rotation.

Default key: none.

| Setting | Type | Default | Range or choices | Description |
|---|---|---|---|---|
| Hold | on/off | on |  | Only active when holding keybind |
| Perspective | choice | Back | Back, Front |  |

## Fullbright

Puts your gamma to max.

Default key: none.

| Setting | Type | Default | Range or choices | Description |
|---|---|---|---|---|
| Gamma | number | 25 | -25 to 25 | Brightness |

## GlintColor

Allows you to change the color of enchant glint on items and armor.

Default key: none.

| Setting | Type | Default | Range or choices | Description |
|---|---|---|---|---|
| Rainbow | on/off | on |  | Will change the color to a constantly changing rainbow |
| Color | color | rgba(97, 48, 155, -1) |  | The glint color |
| Opacity | number | 1 | 0 to 1 | How strong the glint is |

## GuiScaleChanger

Changes the gui scale

Default key: none.

| Setting | Type | Default | Range or choices | Description |
|---|---|---|---|---|
| Scale | number | 3 | 1 to 10 |  |
| Round | on/off | off |  | Rounds the scale to the nearest full number |

## HealthWarning

Shows a colored border when your health goes below a certain value

Default key: none.

| Setting | Type | Default | Range or choices | Description |
|---|---|---|---|---|
| Health | integer | 10 | 1 to 20 | Health value at which the border will show |
| Fade color | on/off | on |  | Fades the border relative to your health |
| Color | color | rgba(255, 0, 0, 0.5) |  | Color of the border |
| Show in UI | on/off | off |  | Shows the border in Minecraft's UIs (ingame menu, chat, ...) |

## Hitbox

Renders the hitbox of entities in sight

Default key: none.

| Setting | Type | Default | Range or choices | Description |
|---|---|---|---|---|
| Mobs | on/off | on |  | Renders the hitboxes on mobs |
| Projectiles | on/off | off |  | Renders the hitboxes on projectiles |
| Items | on/off | off |  | Renders the hitboxes on item |
| View dir | on/off | on |  | Renders a blue line to display an entity's view direction |
| View length | number | 2 | 0.1 to 5 | Length if the view direction line |
| Eye | on/off | on |  | Renders red lines at the eye heigh of an entity |
| Rainbow | on/off | on |  | Rainbow hitboxes |
| Color | color | rgba(255, 255, 255, -1) |  | Custom hitbox color |
| Hit helper | on/off | off |  | Changes the color of the hitbox of the targeted entity |
| Hit helper color | color | rgba(255, 0, 0, -1) |  | Color of the targeted entity's hitbox |
| Opacity | number | 1 | 0 to 1 |  |

## HiveMapAvoider

Avoids maps on hive (sends to hub, requeue afterwards is optional)

Default key: none.

| Setting | Type | Default | Range or choices | Description |
|---|---|---|---|---|
| Requeue | on/off | off |  | Requeues after going to the hub |
| Requeue delay | integer | 30 | 20 to 100 | Delay in ticks before requeueing |
| Game | choice | SkyWars | SkyWars, Sky-Kits, BedWars, SurvivalGames, MurderMystery, Deathrun, Block-Drop, CTF, Bridge, Ground, Gravity, Hide | The game to play |
| TeamSize | choice | Solo | Solo, Duo, Squad, Mega, Royale | The size of the team |
| Snowballance | on/off | off |  |  |
| Balance | on/off | off |  |  |
| Baroque | on/off | off |  |  |
| Crypt | on/off | off |  |  |
| Europa | on/off | off |  |  |
| Gingerbread Town | on/off | off |  |  |
| Grove | on/off | off |  |  |
| Ivory | on/off | off |  |  |
| Monastery | on/off | off |  |  |
| Ice Pillars | on/off | off |  |  |
| Pillars | on/off | off |  |  |
| Turmoil | on/off | off |  |  |
| Village | on/off | off |  |  |
| Violet Keep | on/off | off |  |  |
| Volcano | on/off | off |  |  |
| Wild Wood | on/off | off |  |  |
| Woodpine | on/off | off |  |  |
| Anora | on/off | off |  |  |
| Burgundy | on/off | off |  |  |
| Cabin | on/off | off |  |  |
| Frio | on/off | off |  |  |
| Calor | on/off | off |  |  |
| Capacity | on/off | off |  |  |
| Dynasty | on/off | off |  |  |
| Elf Town | on/off | off |  |  |
| Galactic | on/off | off |  |  |
| Meadow | on/off | off |  |  |
| Ruby | on/off | off |  |  |
| Sanctuary | on/off | off |  |  |
| Stranded | on/off | off |  |  |
| Spooktopia | on/off | off |  |  |
| Utopia | on/off | off |  |  |
| Alpine | on/off | off |  |  |
| Amsterdam | on/off | off |  |  |
| Armada | on/off | off |  |  |
| Bazaar | on/off | off |  |  |
| Harvest | on/off | off |  |  |
| Beyond | on/off | off |  |  |
| Campsite | on/off | off |  |  |
| Snow Castle | on/off | off |  |  |
| Castle | on/off | off |  |  |
| Festive Forest | on/off | off |  |  |
| Flourish | on/off | off |  |  |
| Flower Pots | on/off | off |  |  |
| Spellbrook | on/off | off |  |  |
| Snowfall City | on/off | off |  |  |
| Sunset City | on/off | off |  |  |
| Temple | on/off | off |  |  |
| Gardens | on/off | off |  |  |
| Monument | on/off | off |  |  |
| Rocky Heights | on/off | off |  |  |
| Shrine | on/off | off |  |  |
| Sky Kingdom | on/off | off |  |  |
| Timber | on/off | off |  |  |
| Jungle | on/off | off |  |  |
| Wintergrove | on/off | off |  |  |
| Aero | on/off | off |  |  |
| Beehive | on/off | off |  |  |
| Brutaxis | on/off | off |  |  |
| Castle  | on/off | off |  |  |
| Facility | on/off | off |  |  |
| Festive | on/off | off |  |  |
| Haunted | on/off | off |  |  |
| Igloo | on/off | off |  |  |
| Library | on/off | off |  |  |
| Lighthouse | on/off | off |  |  |
| Mushroom | on/off | off |  |  |
| Trick or Treat | on/off | off |  |  |
| Neighborhood | on/off | off |  |  |
| Oceanic | on/off | off |  |  |
| Sandstorm | on/off | off |  |  |
| Sprout | on/off | off |  |  |
| Sway Bells | on/off | off |  |  |
| Sway | on/off | off |  |  |
| Tree Stump | on/off | off |  |  |
| Turris | on/off | off |  |  |
| Warped | on/off | off |  |  |
| Ablaze | on/off | off |  |  |
| Amulet | on/off | off |  |  |
| Atlantis | on/off | off |  |  |
| Belfry | on/off | off |  |  |
| Cityscape | on/off | off |  |  |
| Eggs | on/off | off |  |  |
| Enigma | on/off | off |  |  |
| Fairy Garden | on/off | off |  |  |
| Fairytale Forest | on/off | off |  |  |
| Farmhouse | on/off | off |  |  |
| Gates | on/off | off |  |  |
| Mithriller | on/off | off |  |  |
| Mithril | on/off | off |  |  |
| North Pole | on/off | off |  |  |
| Oasis | on/off | off |  |  |
| Orangewood | on/off | off |  |  |
| Present Factory | on/off | off |  |  |
| Resurrected | on/off | off |  |  |
| Stranded  | on/off | off |  |  |
| Vineyard | on/off | off |  |  |
| Whirlwood | on/off | off |  |  |
| Spring | on/off | off |  |  |
| Summer | on/off | off |  |  |
| Winter | on/off | off |  |  |
| Autumn | on/off | off |  |  |
| Cobalt | on/off | off |  |  |
| Coven | on/off | off |  |  |
| Cyberspace | on/off | off |  |  |
| Gingerbread | on/off | off |  |  |
| Grove  | on/off | off |  |  |
| Hanging Gardens | on/off | off |  |  |
| O2 | on/off | off |  |  |
| Pirates | on/off | off |  |  |
| Prisma | on/off | off |  |  |
| Quantum | on/off | off |  |  |
| Rome | on/off | off |  |  |
| Ruins | on/off | off |  |  |
| Serrano | on/off | off |  |  |
| Summer Coast | on/off | off |  |  |
| Temple  | on/off | off |  |  |
| Monster Labs | on/off | off |  |  |
| Tesla Labs | on/off | off |  |  |
| Tropical | on/off | off |  |  |
| SG4 | on/off | off |  |  |
| Flurry | on/off | off |  |  |
| Blossom | on/off | off |  |  |
| Cursed Kingdom | on/off | off |  |  |
| Fallen Kingdom | on/off | off |  |  |
| Flashpoint | on/off | off |  |  |
| Mobius | on/off | off |  |  |
| Winterwood | on/off | off |  |  |
| Northwood | on/off | off |  |  |
| Vista | on/off | off |  |  |
| Backrooms | on/off | off |  |  |
| Castle Town | on/off | off |  |  |
| Chroma | on/off | off |  |  |
| Eso Hotel | on/off | off |  |  |
| Fairy Garden  | on/off | off |  |  |
| Manor | on/off | off |  |  |
| Museum | on/off | off |  |  |
| Nectar Lake | on/off | off |  |  |
| Office Party | on/off | off |  |  |
| Office | on/off | off |  |  |
| Pigment | on/off | off |  |  |
| Remnants | on/off | off |  |  |
| Spaceship | on/off | off |  |  |
| Ghost House | on/off | off |  |  |
| Toy House | on/off | off |  |  |
| Village  | on/off | off |  |  |
| Warehouse | on/off | off |  |  |
| Witch School | on/off | off |  |  |
| Cave | on/off | off |  |  |
| Flora | on/off | off |  |  |
| Gardens  | on/off | off |  |  |
| Snow City | on/off | off |  |  |
| Metropolis | on/off | off |  |  |
| Primus | on/off | off |  |  |
| Prison | on/off | off |  |  |
| Relic | on/off | off |  |  |
| School | on/off | off |  |  |
| Seaside | on/off | off |  |  |
| Steampunk | on/off | off |  |  |
| Snowfall | on/off | off |  |  |
| Subzero | on/off | off |  |  |
| Survival | on/off | off |  |  |
| Synthwave | on/off | off |  |  |
| Temple   | on/off | off |  |  |
| Terminal | on/off | off |  |  |
| Tokai | on/off | off |  |  |
| Presents | on/off | off |  |  |
| Toys | on/off | off |  |  |
| Venice | on/off | off |  |  |
| Viaduct | on/off | off |  |  |
| Village   | on/off | off |  |  |
| Western | on/off | off |  |  |
| Zoo | on/off | off |  |  |
| Abyss | on/off | off |  |  |
| Evergreen | on/off | off |  |  |
| Flowers | on/off | off |  |  |
| Forgotten Valley | on/off | off |  |  |
| Room | on/off | off |  |  |
| Snowy Peaks | on/off | off |  |  |
| Underwater | on/off | off |  |  |
| Verdant | on/off | off |  |  |
| Altara | on/off | off |  |  |
| Ashram | on/off | off |  |  |
| Campsite  | on/off | off |  |  |
| Empire | on/off | off |  |  |
| Lago | on/off | off |  |  |
| Lunala | on/off | off |  |  |
| Mall | on/off | off |  |  |
| Oryx | on/off | off |  |  |
| Pirate's Paradise | on/off | off |  |  |
| Prismaris | on/off | off |  |  |
| Prosperity | on/off | off |  |  |
| Solarscape | on/off | off |  |  |
| Unearth | on/off | off |  |  |
| Valley | on/off | off |  |  |
| City: Classic | on/off | off |  |  |
| City: Overhead | on/off | off |  |  |
| City: Tunnel | on/off | off |  |  |
| Colosseum: Column | on/off | off |  |  |
| Colosseum: Pergola | on/off | off |  |  |
| Colosseum: Temple | on/off | off |  |  |
| Cubic: Arches | on/off | off |  |  |
| Cubic: Gap | on/off | off |  |  |
| Cubic: Platforms | on/off | off |  |  |
| Techno: Diverge | on/off | off |  |  |
| Techno: Tiered | on/off | off |  |  |
| Techno: Zoid | on/off | off |  |  |
| Azure | on/off | off |  |  |
| Cave  | on/off | off |  |  |
| Downtown | on/off | off |  |  |
| Gingerbread  | on/off | off |  |  |
| Icy Outpost | on/off | off |  |  |
| The Inferna | on/off | off |  |  |
| North Pole  | on/off | off |  |  |
| Palace | on/off | off |  |  |
| Town | on/off | off |  |  |
| Western  | on/off | off |  |  |
| Workshop | on/off | off |  |  |
| Apartments | on/off | off |  |  |
| Beanstalk | on/off | off |  |  |
| Beehive  | on/off | off |  |  |
| Circuit Board | on/off | off |  |  |
| Clockwork | on/off | off |  |  |
| Concrete | on/off | off |  |  |
| Cyberpunk | on/off | off |  |  |
| Daisies | on/off | off |  |  |
| Data | on/off | off |  |  |
| Depths | on/off | off |  |  |
| Dimensions | on/off | off |  |  |
| Dungeon | on/off | off |  |  |
| Geometric | on/off | off |  |  |
| Glitched | on/off | off |  |  |
| Groovy | on/off | off |  |  |
| Jungle  | on/off | off |  |  |
| Labyrinth | on/off | off |  |  |
| Lava | on/off | off |  |  |
| Lilypads | on/off | off |  |  |
| New Orleans | on/off | off |  |  |
| Pixels | on/off | off |  |  |
| Post Office | on/off | off |  |  |
| Road Trip | on/off | off |  |  |
| Shanty Town | on/off | off |  |  |
| Shapes | on/off | off |  |  |
| Shelves | on/off | off |  |  |
| Shrine  | on/off | off |  |  |
| Space | on/off | off |  |  |
| Stained Glass | on/off | off |  |  |
| Stairs | on/off | off |  |  |
| Tomes | on/off | off |  |  |
| Toxic | on/off | off |  |  |
| Triangles | on/off | off |  |  |
| Twisted | on/off | off |  |  |
| Under The Sea | on/off | off |  |  |
| Boardwalk | on/off | off |  |  |
| Office  | on/off | off |  |  |
| Chime | on/off | off |  |  |
| China Town | on/off | off |  |  |
| Construction | on/off | off |  |  |
| Facility  | on/off | off |  |  |
| Goldrush | on/off | off |  |  |
| Hacienda | on/off | off |  |  |
| Harborstead | on/off | off |  |  |
| Harvest  | on/off | off |  |  |
| Hospital | on/off | off |  |  |
| Humbug Street | on/off | off |  |  |
| Kingston | on/off | off |  |  |
| Madhouse | on/off | off |  |  |
| Nexus City | on/off | off |  |  |
| Plasma | on/off | off |  |  |
| Pripyat | on/off | off |  |  |
| Sunset Terrace | on/off | off |  |  |
| Spookavera | on/off | off |  |  |
| Talavera | on/off | off |  |  |
| Town Square | on/off | off |  |  |
| Tropica | on/off | off |  |  |
| Tuscany | on/off | off |  |  |
| Winter Fair | on/off | off |  |  |

## HiveUtils

Different utilities for TheHive

Default key: none. Draws on the HUD: move it in the HUD editor.

| Setting | Type | Default | Range or choices | Description |
|---|---|---|---|---|
| Anchor | choice | Top left | Top left, Top right, Bottom left, Bottom right |  |
| Centered horizontally | on/off | off |  |  |
| Centered vertically | on/off | off |  |  |
| AutoGG | on/off | off |  | Automatically sends GG in chat when a match ended |
| Hide info | on/off | off |  | Hides Hive's information texts |
| Clickable invites | on/off | off |  | Click party, friend and custom server invites in the opened chat to accept them |
| Party overlay | on/off | off |  | Shows the members of your party |
| Party overlay size | number | 0.8 | 0.5 to 2 |  |
| Party overlay font | choice | Mojangles | Noto Sans, Mojangles |  |
| Party overlay isometric heads | on/off | off |  | Displays the heads in an isometric view |
| Party overlay background | on/off | on |  |  |
| Party overlay background color | color | rgba(0, 0, 0, 0.5) |  |  |
| Party overlay roundness | number | 0 | 0 to 10 |  |
| Party overlay outline | on/off | off |  |  |
| Party overlay outline color | color | rgba(0, 0, 0, 0.8) |  |  |
| AutoRQ | on/off | off |  | Automatically requeues when a match ended |
| AutoDodge | on/off | off |  | Requeues when a specific player is in the lobby |
| AutoGG message | choice | gg | gg, GG, Bingo!, Good game!, Good match! | The message sent when AutoGG is enabled |
| Warn | on/off | off |  | Only displays a warning if a dodged player is in the lobby instead of requeueing |
| Support | on/off | off |  | Requeues/Warns when nobody in the dodge list is in the lobby |
| Must contain all | on/off | off |  | Only dodges if the full dodged list is in the lobby |
| DodgeMode | choice | Delay | Delay, ActionBar, Both |  |
| DodgeDelay | integer | 5 | 1 to 120 | The delay between searching for people to dodge |
| Detect game | on/off | on |  | Detects the current game |
| Game | choice | SkyWars | SkyWars, Sky-Kits, BedWars, SurvivalGames, MurderMystery, Deathrun, Block-Drop, CTF, Bridge, Party, Ground, Gravity, Hide, Sky-Classic | The game to play |
| TeamSize | choice | Solo | Solo, Duo, Squad, Mega | The size of the team |

## HungerInfo

Shows saturation, exhaustion and the food restored by the held item on the hunger bar

Default key: none.

| Setting | Type | Default | Range or choices | Description |
|---|---|---|---|---|
| Saturation | on/off | on |  | Shows your saturation as an outline on the hunger bar |
| Saturation color | color | rgba(255, 217, 38, -1) |  | Color of the saturation outline |
| Food preview | on/off | on |  | Flashes what the held food or the cake you are looking at would restore, and milk clearing the hunger effect |
| Exhaustion | on/off | off |  | Shows your exhaustion on the hunger bar |

## HurtColor

Changes the hit color

Default key: none.

| Setting | Type | Default | Range or choices | Description |
|---|---|---|---|---|
| Rainbow | on/off | off |  |  |
| Color | color | rgba(255, 0, 0, -1) |  |  |
| Opacity | number | 0.6 | 0 to 1 |  |
| Armor | on/off | off |  | Also applies the hurt color to armor |

## Hurtcam

Modifies hurt cam rotation behavior

Default key: none.

| Setting | Type | Default | Range or choices | Description |
|---|---|---|---|---|
| Disable | on/off | on |  | Disables the hurt cam entirely |
| Multiplier | number | 1 | 0 to 10 | Rotation multiplier |
| Invert | on/off | off |  | Inverts rotation |

## ItemPhysics

Changes rotation behavior of dropped items

Default key: none.

| Setting | Type | Default | Range or choices | Description |
|---|---|---|---|---|
| Speed | number | 8 | 3 to 15 | Rotation speed |
| X mul | number | 18 | 7 to 30 | Rotation multiplier for the X axis |
| Y mul | number | 16 | 7 to 30 | Rotation multiplier for the Y axis |
| Z mul | number | 18 | 7 to 30 | Rotation multiplier for the Z axis |
| Preserve rotation | on/off | off |  | Preserves the rotation after the item hits the ground |
| Smooth rotations | on/off | on |  | Smooth rotations when items land on ground and flatten |

## Keystrokes

Displays keystrokes

Default key: none. Draws on the HUD: move it in the HUD editor.

| Setting | Type | Default | Range or choices | Description |
|---|---|---|---|---|
| Anchor | choice | Top left | Top left, Top right, Bottom left, Bottom right |  |
| Centered horizontally | on/off | off |  |  |
| Centered vertically | on/off | off |  |  |
| Font | choice | Noto Sans | Noto Sans, Mojangles |  |
| Shadow | on/off | off |  | Displays a shadow behind the text |
| Rainbow text | on/off | off |  | Rainbow colored text |
| Text color | color | rgba(255, 255, 255, -1) |  | Custom text color |
| Size | number | 1 | 0.5 to 2 | Size of the mod |
| Horizontal padding | number | 2 | 0 to 5 | Horizontal padding between boxes |
| Vertical padding | number | 2 | 0 to 5 | Vertical padding between boxes |
| Smoothness | number | 10 | 1 to 45 | Smoothness of rounded corners |
| Radius | number | 4.2 | 0.1 to 15 |  |
| Animation | on/off | on |  | Fades the color when pressing or unpressing |
| Animation speed | number | 6 | 2 to 12 | The speed of the fading |
| Pressed | color | rgba(0, 0, 0, 1) |  | Color when a key is pressed |
| Unpressed | color | rgba(0, 0, 0, 0.5) |  | Color when a key is not pressed |
| Jump | on/off | on |  | Shows the jump key |
| Jump width | number | 20 | 2 to 50 | Width of the jump bar |
| Jump height | number | 1 | 0.5 to 10 | Height of the jump bar |
| Sneak | on/off | off |  | Shows the sneak key |
| Mouse | on/off | on |  | Shows the mouse buttons |
| Left CPS | on/off | on |  | Shows CPS for the left mouse button |
| Right CPS | on/off | on |  | Shows CPS for the right mouse button |

## Level

Shows you the percentage of the experience bar

Default key: none. Draws on the HUD: move it in the HUD editor.

| Setting | Type | Default | Range or choices | Description |
|---|---|---|---|---|
| Anchor | choice | Top left | Top left, Top right, Bottom left, Bottom right |  |
| Centered horizontally | on/off | off |  |  |
| Centered vertically | on/off | off |  |  |
| Font | choice | Noto Sans | Noto Sans, Mojangles |  |
| Shadow | on/off | on |  | Displays a shadow behind the text |
| Rainbow text | on/off | off |  |  |
| Text color | color | rgba(200, 200, 200, -1) |  |  |
| Mod text type | choice | Prefix | None, Prefix | Whether the module should have a prefix or nothing |
| Background | on/off | off |  |  |
| Background color | color | rgba(0, 0, 0, 0.5) |  |  |
| Outline | on/off | off |  |  |
| Outline size | number | 1 | 1 to 4 |  |
| Outline color | color | rgba(0, 0, 0, 0.8) |  |  |
| Round corners | on/off | on |  |  |
| Roundness | number | 10 | 0.5 to 45 |  |
| Radius | number | 4.2 | 0.1 to 15 |  |
| Size | number | 1 | 0.5 to 2 |  |
| Brackets | on/off | on |  | Adds brackets around text |

## LightOverlay

Shows the light level on top of blocks and whether monsters can spawn

Default key: none.

| Setting | Type | Default | Range or choices | Description |
|---|---|---|---|---|
| Radius | integer | 15 | 2 to 20 | Radius of rendering light levels |
| Spawn color | color | rgba(191, 0, 0, -1) |  | The color to use when mobs can spawn on a block |
| Night color | color | rgba(191, 191, 0, -1) |  | The color to use when mobs can only spawn on a block during night time |
| Lit color | color | rgba(0, 191, 0, -1) |  | The color to use when mobs cannot spawn on a block |
| Show monster spawn | on/off | on |  | Shows a square on top of blocks whether monsters can spawn on top of it |
| Show light level | on/off | on |  | Shows the light level of a given block |
| Ignore sky light | on/off | off |  | Ignores sky light when displaying the light level |

## LocatorBar

Various modifications for the locator bar

Default key: none.

| Setting | Type | Default | Range or choices | Description |
|---|---|---|---|---|
| Render heads | on/off | on |  | Shows player heads instead of dots |
| Head size | number | 1 | 0.5 to 1.5 |  |
| Distance scaling | on/off | on |  | Makes heads of far away players smaller |
| Border | choice | None | None, Player color, Static color | Draws a border around the heads and colors the names |
| Border thickness | integer | 2 | 2 to 4 |  |
| Border color | color | rgba(255, 255, 255, -1) |  |  |
| Player names | choice | Looking at | Never, Always, Looking at, Player list | When names are shown above players on the locator bar |
| Player filter | choice | All players | All players, Include only, Exclude only | Which players are shown on the locator bar, edit the list with .locatorbar |
| Only nearby players | on/off | off |  | Hides players that are not loaded around you |
| Show waypoints | on/off | on |  | Shows the first letter of your waypoints on the locator bar |
| Waypoint names | choice | Looking at | Never, Always, Looking at | When names are shown above waypoints on the locator bar |
| Compass | on/off | on |  | Shows the cardinal directions on the locator bar |
| Compass color | color | rgba(255, 255, 255, -1) |  |  |
| Compass outline | on/off | on |  | Draws an outline around the compass letters |
| Outline color | color | rgba(0, 0, 0, -1) |  |  |
| Coordinates notation | on/off | off |  | Shows +Z, -X, -Z and +X instead of S, W, N and E |
| Show XP bar | on/off | off |  | Shows the XP bar behind the locator bar |

## LowBob

Removes the slight camera bobbing when view bobbing is enabled

Default key: none.

No settings of its own.

## LowFire

Lowers the fire overlay

Default key: none.

| Setting | Type | Default | Range or choices | Description |
|---|---|---|---|---|
| NoFire | on/off | off |  | Disables the overlay entirely |
| Height | number | 0.8 | 0 to 1.5 | Height modifier for the overlay |

## MessageLogger

Logs all chat messages and writes them into a file

Default key: none.

No settings of its own.

## Minimap

Displays a small map of your surroundings

Default key: none. Draws on the HUD: move it in the HUD editor.

| Setting | Type | Default | Range or choices | Description |
|---|---|---|---|---|
| Anchor | choice | Top left | Top left, Top right, Bottom left, Bottom right |  |
| Centered horizontally | on/off | off |  |  |
| Centered vertically | on/off | off |  |  |
| Clear chunks | button |  |  | Clears the cached chunks |
| Update | on/off | on |  | Updates Minimap chunks when a block is placed/destroyed |
| Check generated | on/off | off |  | Checks whether chunks are generated for world rendering before trying to generate map data |
| Update on delay | on/off | on |  | Updates chunks after a specific delay |
| Update delay | integer | 4 | 1 to 10 | Update delay in seconds |
| Radius | integer | 2 | 1 to 5 | Chunk radius to use |
| Size | number | 128 | 32 to 196 | Size of the minimap |
| Chunk borders | on/off | off |  | Displays chunk borders |
| Chunk border color | color | rgba(255, 255, 0, 1) |  |  |
| Slime chunks | on/off | off |  | Shows whether a chunk is a slime chunk or not |
| Slime chunk color | color | rgba(0, 255, 0, 0.5) |  |  |
| Map background | on/off | on |  | Uses the map background as a background for the minimap |
| Player icon | on/off | on |  | Draws a player icon at the player's position on the minimap |
| Icon size | number | 8 | 4 to 32 | Size of the player position indicator |

## ModernKeyHandling

Continues movement when closing GUIs when their respective keys are pressed

Default key: none.

No settings of its own.

## MotionBlur

Blurs the world when you move or turn

Default key: none.

| Setting | Type | Default | Range or choices | Description |
|---|---|---|---|---|
| Mode | choice | Camera | Frame blending, Camera | Frame blending mixes previous frames in, Camera blurs along the camera movement |
| Amount | number | 0.15 | 0.05 to 1 | How long previous frames stay visible |
| Intensity | number | 1.5 | 0.1 to 3 | Length of the blur compared to the camera movement |

## Nametag

Modifies nametags

Default key: none.

| Setting | Type | Default | Range or choices | Description |
|---|---|---|---|---|
| Third person | on/off | on |  | Displays your own nametag in third person |
| Ignore F1 | on/off | off |  | Ignores the hide HUD option |
| Always show entity tag | on/off | off |  | Always displays nametags of entities, even if they aren't looked at |
| Adjust Y offset | on/off | off |  | Whether the Y position of nametags should have an offset or not |
| Y offset | number | 0 | -0.5 to 0.5 | Y offset of Y position of nametags |
| Custom text color | on/off | off |  | Modifies the nametag text color |
| Text color | color | rgba(255, 255, 255, 1) |  |  |
| Text shadow | on/off | off |  | Renders a shadow behind the nametag text |
| No background | on/off | off |  | Disables the nametag background |
| Custom background color | on/off | off |  | Modifies the nametag background color |
| Background color | color | rgba(255, 255, 255, 1) |  |  |

## Nick

Changes your name CLIENT SIDE to Nicked or what you input using .nick

Default key: none.

No settings of its own.

## NightMode

Darkens the environment.

Default key: none.

No settings of its own.

## NoAnimTextures

Disables animated textures (e.g. fire)

Default key: none.

| Setting | Type | Default | Range or choices | Description |
|---|---|---|---|---|
| Throttle updates | on/off | off |  | Throttles the updates per second of the texture |
| Updates per second | integer | 20 | 1 to 20 |  |

## NoFilter

Disables the built in swearing censorship.

Default key: none.

No settings of its own.

## NoRender

Prevents certain things from being rendered

Default key: none.

| Setting | Type | Default | Range or choices | Description |
|---|---|---|---|---|
| Entities | on/off | off |  | Disables rendering entities |
| Items | on/off | off |  | Disables rendering items |
| Block Entities | on/off | off |  | Disables rendering block entities |
| HUD | on/off | off |  | Disables rendering HUD |
| Particles | on/off | off |  | Disables rendering particles |
| Sky | on/off | off |  | Disables rendering sky |
| Weather | on/off | off |  | Disables rendering weather |
| PortalOverlay | on/off | off |  | Disables rendering portal overlay |
| Fire | on/off | off |  | Disables rendering fire overlay |
| Lightning | on/off | off |  | Disables rendering lightning by blocking packets adding them |
| Fog | on/off | off |  | Disables rendering fog |

## Notifications

Displays additional notifications

Default key: none.

| Setting | Type | Default | Range or choices | Description |
|---|---|---|---|---|
| Shadow | on/off | on |  | Displays a shadow behind the text |
| Rainbow text | on/off | off |  |  |
| Text color | color | rgba(255, 255, 255, -1) |  |  |
| Background color | color | rgba(0, 0, 0, 0.6) |  |  |
| Outline | on/off | off |  |  |
| Outline size | number | 2 | 1 to 4 |  |
| Outline color | color | rgba(127, 4, 180, 1) |  |  |
| Progress color | color | rgba(255, 255, 255, 1) |  |  |

## NullMovement

Makes you move in the direction of the latest movement key pressed when holding both

Default key: none.

| Setting | Type | Default | Range or choices | Description |
|---|---|---|---|---|
| Ignore second | on/off | off |  | Ignores inputs from the latest pressed key |
| Forward/Backward | on/off | off |  | Movement nullifier for forward and backward movement |
| Left/Right | on/off | on |  | Movement nullifier for left and right movement |

## PackDisplay

Displays applied texture packs

Default key: none. Draws on the HUD: move it in the HUD editor.

| Setting | Type | Default | Range or choices | Description |
|---|---|---|---|---|
| Anchor | choice | Top left | Top left, Top right, Bottom left, Bottom right |  |
| Centered horizontally | on/off | off |  |  |
| Centered vertically | on/off | off |  |  |
| Font | choice | Noto Sans | Noto Sans, Mojangles |  |
| No background | on/off | off |  | Disables the background |
| Size | number | 1 | 0.5 to 2 |  |
| Switch pack | on/off | on |  | Switches packs inside of the pack display |
| Switch delay | integer | 100 | 40 to 20 | Delay between switching the currently displayed pack (only works if multiple packs are enabled) |

## PaperDoll

Modifies the paper doll

Default key: none. Draws on the HUD: move it in the HUD editor.

| Setting | Type | Default | Range or choices | Description |
|---|---|---|---|---|
| Anchor | choice | Top left | Top left, Top right, Bottom left, Bottom right |  |
| Centered horizontally | on/off | off |  |  |
| Centered vertically | on/off | off |  |  |
| Disable | on/off | off |  | Disables the paper doll |
| Always show | on/off | off |  | Always shows the paper doll |
| Scale | number | 1 | 0.1 to 5 | Scales the paper doll |
| Move | on/off | on |  | Makes the paper doll movable |

## ParticleMultiplier

Multiplies crit particles

Default key: none.

| Setting | Type | Default | Range or choices | Description |
|---|---|---|---|---|
| Multiplier | integer | 5 | 0 to 50 |  |

## PickUp

Notifies you when you picked up an item

Default key: none. Draws on the HUD: move it in the HUD editor.

| Setting | Type | Default | Range or choices | Description |
|---|---|---|---|---|
| Anchor | choice | Top left | Top left, Top right, Bottom left, Bottom right |  |
| Centered horizontally | on/off | off |  |  |
| Centered vertically | on/off | off |  |  |
| Font | choice | Noto Sans | Noto Sans, Mojangles |  |
| Size | number | 1 | 0.5 to 2 |  |
| Background | on/off | on |  | Renders a background behind the text |
| Background color | color | rgba(80, 80, 80, 0.56) |  |  |
| Shadow | on/off | on |  | Displays a shadow behind the text |
| Rainbow text | on/off | off |  |  |
| Text color | color | rgba(200, 200, 200, -1) |  |  |
| Simple names | on/off | off |  |  |
| Show item | on/off | on |  |  |
| Use rarity color | on/off | off |  | Uses the rarity color for the item text |

## Ping

Displays ping (local = singleplayer world)

Default key: none. Draws on the HUD: move it in the HUD editor.

| Setting | Type | Default | Range or choices | Description |
|---|---|---|---|---|
| Anchor | choice | Top left | Top left, Top right, Bottom left, Bottom right |  |
| Centered horizontally | on/off | off |  |  |
| Centered vertically | on/off | off |  |  |
| Font | choice | Noto Sans | Noto Sans, Mojangles |  |
| Shadow | on/off | on |  | Displays a shadow behind the text |
| Rainbow text | on/off | off |  |  |
| Text color | color | rgba(200, 200, 200, -1) |  |  |
| Mod text type | choice | Prefix | None, Prefix, Suffix | Whether the module should have a prefix, suffix or nothing |
| Background | on/off | off |  |  |
| Background color | color | rgba(0, 0, 0, 0.5) |  |  |
| Outline | on/off | off |  |  |
| Outline size | number | 1 | 1 to 4 |  |
| Outline color | color | rgba(0, 0, 0, 0.8) |  |  |
| Round corners | on/off | on |  |  |
| Roundness | number | 10 | 0.5 to 45 |  |
| Radius | number | 4.2 | 0.1 to 15 |  |
| Size | number | 1 | 0.5 to 2 |  |
| Brackets | on/off | on |  | Adds brackets around text |
| Dynamic color | on/off | on |  | Adjusts the text color based on your ping |
| Low ping color | color | rgba(85, 255, 85, -1) |  | Text color when your ping is low (&lt; 65) |
| Medium ping color | color | rgba(255, 255, 85, -1) |  | Text color when your ping is medium (>= 65) |
| High ping color | color | rgba(255, 85, 85, -1) |  | Text color when your ping is high (>= 120) |
| Very high ping color | color | rgba(170, 0, 0, -1) |  | Text color when your ping is very high (>= 250) |

## Position

Modifies the position text

Default key: none. Draws on the HUD: move it in the HUD editor.

| Setting | Type | Default | Range or choices | Description |
|---|---|---|---|---|
| Anchor | choice | Top left | Top left, Top right, Bottom left, Bottom right |  |
| Centered horizontally | on/off | off |  |  |
| Centered vertically | on/off | off |  |  |
| Disable | on/off | off |  | Disables the position text from being rendered |
| No background | on/off | off |  | Removes the background from the position text |
| Move | on/off | on |  | Makes the position text movable |

## PotionCount

Displays the amount of potions in your inventory

Default key: none. Draws on the HUD: move it in the HUD editor.

| Setting | Type | Default | Range or choices | Description |
|---|---|---|---|---|
| Anchor | choice | Top left | Top left, Top right, Bottom left, Bottom right |  |
| Centered horizontally | on/off | off |  |  |
| Centered vertically | on/off | off |  |  |
| Font | choice | Noto Sans | Noto Sans, Mojangles |  |
| Shadow | on/off | on |  | Displays a shadow behind the text |
| Rainbow text | on/off | off |  |  |
| Text color | color | rgba(200, 200, 200, -1) |  |  |
| Mod text type | choice | Prefix | None, Prefix, Suffix | Whether the module should have a prefix, suffix or nothing |
| Background | on/off | off |  |  |
| Background color | color | rgba(0, 0, 0, 0.5) |  |  |
| Outline | on/off | off |  |  |
| Outline size | number | 1 | 1 to 4 |  |
| Outline color | color | rgba(0, 0, 0, 0.8) |  |  |
| Round corners | on/off | on |  |  |
| Roundness | number | 10 | 0.5 to 45 |  |
| Radius | number | 4.2 | 0.1 to 15 |  |
| Size | number | 1 | 0.5 to 2 |  |
| Brackets | on/off | on |  | Adds brackets around text |
| Show item | on/off | on |  | Shows a potion next to the text |

## ReachDisplay

Displays your reach.

Default key: none. Draws on the HUD: move it in the HUD editor.

| Setting | Type | Default | Range or choices | Description |
|---|---|---|---|---|
| Anchor | choice | Top left | Top left, Top right, Bottom left, Bottom right |  |
| Centered horizontally | on/off | off |  |  |
| Centered vertically | on/off | off |  |  |
| Font | choice | Noto Sans | Noto Sans, Mojangles |  |
| Shadow | on/off | on |  | Displays a shadow behind the text |
| Rainbow text | on/off | off |  |  |
| Text color | color | rgba(200, 200, 200, -1) |  |  |
| Mod text type | choice | Prefix | None, Prefix, Suffix | Whether the module should have a prefix, suffix or nothing |
| Background | on/off | off |  |  |
| Background color | color | rgba(0, 0, 0, 0.5) |  |  |
| Outline | on/off | off |  |  |
| Outline size | number | 1 | 1 to 4 |  |
| Outline color | color | rgba(0, 0, 0, 0.8) |  |  |
| Round corners | on/off | on |  |  |
| Roundness | number | 10 | 0.5 to 45 |  |
| Radius | number | 4.2 | 0.1 to 15 |  |
| Size | number | 1 | 0.5 to 2 |  |
| Brackets | on/off | on |  | Adds brackets around text |

## RenderDistance

Modifies Minecraft's render distance

Default key: none.

| Setting | Type | Default | Range or choices | Description |
|---|---|---|---|---|
| Display message | on/off | on |  | Sends a message when the render distance is changed through the increase/decrease key |
| Change amount | integer | 1 | 1 to 10 | How much the render distance should be changed when pressing the increase/decrease key |
| Increase key | key | none |  |  |
| Decrease key | key | none |  |  |

## Requeue

Requeues once, uses settings from HiveUtils

Default key: none.

No settings of its own.

## Schematica

Renders a schematic file (beta)

Default key: none. Draws on the HUD: move it in the HUD editor.

| Setting | Type | Default | Range or choices | Description |
|---|---|---|---|---|
| Anchor | choice | Top left | Top left, Top right, Bottom left, Bottom right |  |
| Centered horizontally | on/off | off |  |  |
| Centered vertically | on/off | off |  |  |
| Opacity | integer | 255 | 0 to 255 | Opacity of the schematic |
| Air | on/off | on |  | Shows an outline for blocks that are air instead of their supposed block |
| Air color | color | rgba(0, 120, 215, 0.3) |  | Color of the air outline |
| Wrong | on/off | on |  | Shows an outline for blocks that have an incorrect block in their place |
| Wrong color | color | rgba(255, 0, 0, 0.3) |  | Color of the wrong outline |
| Outline opacity | number | 1 | 0 to 1 | Opacity of the air and wrong blocks outline |
| Overlay | on/off | on |  | Renders a colored overlay on the sides of air and wrong blocks |
| Bounding box | on/off | on |  | Renders an outline around the whole schematic |
| Box color | color | rgba(255, 255, 255, 1) |  | Color of the bounding box |
| Block info | on/off | on |  | Shows the expected and the actual block you're looking at |
| Block info scale | number | 0.65 | 0.5 to 1.5 | Size of the block info display |
| Ignore air | on/off | off |  | Ignores blocks that are air in the schematic |
| Ignore liquids | on/off | off |  | Ignores blocks that are liquids (water, lava) in the schematic |
| Reset on load | on/off | on |  | Resets offsets and max sizes when loading a schematic file |
| Offset X | integer | 0 | 0 and up | X offset into the schematic |
| Offset Y | integer | 0 | 0 and up | Y offset into the schematic |
| Offset Z | integer | 0 | 0 and up | Z offset into the schematic |
| Decrease offset X | key | none |  | Key to decrease the X offset |
| Increase offset X | key | none |  | Key to increase the X offset |
| Decrease offset Y | key | none |  | Key to decrease the Y offset |
| Increase offset Y | key | none |  | Key to increase the Y offset |
| Decrease offset Z | key | none |  | Key to decrease the Z offset |
| Increase offset Z | key | none |  | Key to increase the Z offset |
| Max width | integer | -1 | 1 and up | Max width of the schematic shown |
| Max height | integer | -1 | 1 and up | Max height of the schematic shown |
| Max length | integer | -1 | 1 and up | Max length of the schematic shown |
| X | integer | 0 | -3e+07 to 3e+07 |  |
| Y | integer | 0 | -3e+07 to 3e+07 |  |
| Z | integer | 0 | -3e+07 to 3e+07 |  |
| Rot | integer | 0 | 0 to 270 |  |
| Schematic file | text | empty |  |  |

## Scoreboard

Modifies the scoreboard

Default key: none. Draws on the HUD: move it in the HUD editor.

| Setting | Type | Default | Range or choices | Description |
|---|---|---|---|---|
| Anchor | choice | Top left | Top left, Top right, Bottom left, Bottom right |  |
| Centered horizontally | on/off | off |  |  |
| Centered vertically | on/off | off |  |  |
| Disable | on/off | off |  | Disables the scoreboard from being rendered |
| No background | on/off | off |  | Removes the background from the scoreboard |
| No numbers | on/off | off |  | Removes the numbers from the scoreboard |
| Move | on/off | on |  | Makes the scoreboard movable |

## Screenshot

Takes a screenshot

Default key: none.

| Setting | Type | Default | Range or choices | Description |
|---|---|---|---|---|
| Hide UI | on/off | off |  | Hides the UI |
| Print saved | on/off | on |  | Prints where the screenshot got saved |
| Print folder | on/off | on |  | Prints the client's folder when the first screenshot is created |
| Copy to clipboard | on/off | on |  | Copies the screenshot to your clipboard |

## ServerDisplay

Displays the server you're playing on

Default key: none. Draws on the HUD: move it in the HUD editor.

| Setting | Type | Default | Range or choices | Description |
|---|---|---|---|---|
| Anchor | choice | Top left | Top left, Top right, Bottom left, Bottom right |  |
| Centered horizontally | on/off | off |  |  |
| Centered vertically | on/off | off |  |  |
| Font | choice | Noto Sans | Noto Sans, Mojangles |  |
| Shadow | on/off | on |  | Displays a shadow behind the text |
| Rainbow text | on/off | off |  |  |
| Text color | color | rgba(200, 200, 200, -1) |  |  |
| Mod text type | choice | Prefix | None, Prefix | Whether the module should have a prefix or nothing |
| Background | on/off | off |  |  |
| Background color | color | rgba(0, 0, 0, 0.5) |  |  |
| Outline | on/off | off |  |  |
| Outline size | number | 1 | 1 to 4 |  |
| Outline color | color | rgba(0, 0, 0, 0.8) |  |  |
| Round corners | on/off | on |  |  |
| Roundness | number | 10 | 0.5 to 45 |  |
| Radius | number | 4.2 | 0.1 to 15 |  |
| Size | number | 1 | 0.5 to 2 |  |
| Brackets | on/off | on |  | Adds brackets around text |
| Port | on/off | on |  |  |

## ShulkerPreview

Displays contents of a shulker box when hovered

Default key: none.

| Setting | Type | Default | Range or choices | Description |
|---|---|---|---|---|
| Show shulker name | on/off | on |  |  |
| Show original tooltip | on/off | off |  |  |
| Color | on/off | on |  | Sets the shulker background color to the color of the shulker box |
| Color slots | on/off | on |  | Sets the shulker slots color to the color of the shulker box |
| Background color | choice | White | Undyed, Black, Blue, Brown, Cyan, Gray, Green, Light blue, Light gray, Lime, Magenta, Orange, Pink, Purple, Red, White, Yellow | Color of the shulker background |
| Slot color | choice | White | Undyed, Black, Blue, Brown, Cyan, Gray, Green, Light blue, Light gray, Lime, Magenta, Orange, Pink, Purple, Red, White, Yellow | Color of the shulker slots |
| Hold key | on/off | off |  | The preview will only show if a certain key is held |
| Keycode | key | none |  | The key to hold |

## SkinStealer

Steal skins or capes from other players or the texture(s) of regular entities

Default key: none.

| Setting | Type | Default | Range or choices | Description |
|---|---|---|---|---|
| Steal key | key | Mouse Middle |  | The key to press to steal a skin |
| Clone key | key | none |  | The key to press to clone a skin without saving it |
| Self steal | on/off | off |  | Steals your own skin |
| Skin | on/off | on |  | Steals skins |
| Cape | on/off | on |  | Steals capes |
| Geometry | on/off | on |  | Steals geometry |
| Copy path | on/off | on |  | Copies the skin path to your clipboard after stealing |
| Clone | on/off | off |  | Sets your own skin to the stolen one |
| Ignore resource patch | on/off | off |  | Ignores the resource patch from the cloned skin |
| Steal entity texture | on/off | on |  | Steals the texture(s) from regular entities |

## SlimeChunk

Displays slime chunks around you

Default key: none.

| Setting | Type | Default | Range or choices | Description |
|---|---|---|---|---|
| Radius | integer | 5 | 1 to 32 | Chunk radius to check |
| Fixed height | on/off | on |  |  |
| Y position | number | -64 | -96 to 340 |  |
| Vertical camera offset | number | -64 | -128 to 64 |  |
| Color | color | rgba(0, 255, 0, 0.25) |  | Color of the chunks |
| Outline color | color | rgba(0, 255, 0, 0.5) |  | Color of the chunk outlines |
| Outline thickness | number | 0.5 | 0.1 to 2 | Thickness of the chunk outlines |

## SnapLook

Sets perspective to third person while the module is active

Default key: none.

| Setting | Type | Default | Range or choices | Description |
|---|---|---|---|---|
| Mode | choice | Front | Front, Back |  |

## StickSensitivity

More precise stick sensitivity options

Default key: none.

| Setting | Type | Default | Range or choices | Description |
|---|---|---|---|---|
| Dead zone LS X | number | 0 | 0 to 1 | Dead zone for the X-axis on the left stick |
| Dead zone LS Y | number | 0 | 0 to 1 | Dead zone for the Y-axis on the left stick |
| Dead zone RS X | number | 0 | 0 to 1 | Dead zone for the X-axis on the right stick |
| Dead zone RS Y | number | 0 | 0 to 1 | Dead zone for the Y-axis on the right stick |
| Multiplier LS X | number | 1 | 0.5 to 3 | Multiplier for the X-axis on the left stick |
| Multiplier LS Y | number | 1 | 0.5 to 3 | Multiplier for the Y-axis on the left stick |
| Multiplier RS X | number | 1 | 0.5 to 3 | Multiplier for the X-axis on the right stick |
| Multiplier RS Y | number | 1 | 0.5 to 3 | Multiplier for the Y-axis on the right stick |

## Stopwatch

A simple stopwatch

Default key: none. Draws on the HUD: move it in the HUD editor.

| Setting | Type | Default | Range or choices | Description |
|---|---|---|---|---|
| Anchor | choice | Top left | Top left, Top right, Bottom left, Bottom right |  |
| Centered horizontally | on/off | off |  |  |
| Centered vertically | on/off | off |  |  |
| Font | choice | Noto Sans | Noto Sans, Mojangles |  |
| Shadow | on/off | on |  | Displays a shadow behind the text |
| Rainbow text | on/off | off |  |  |
| Text color | color | rgba(200, 200, 200, -1) |  |  |
| Mod text type | choice | Prefix | None, Prefix, Suffix | Whether the module should have a prefix, suffix or nothing |
| Background | on/off | off |  |  |
| Background color | color | rgba(0, 0, 0, 0.5) |  |  |
| Outline | on/off | off |  |  |
| Outline size | number | 1 | 1 to 4 |  |
| Outline color | color | rgba(0, 0, 0, 0.8) |  |  |
| Round corners | on/off | on |  |  |
| Roundness | number | 10 | 0.5 to 45 |  |
| Radius | number | 4.2 | 0.1 to 15 |  |
| Size | number | 1 | 0.5 to 2 |  |
| Brackets | on/off | on |  | Adds brackets around text |
| Start | button |  |  | Starts/resumes the stopwatch |
| Stop | button |  |  | Stops/pauses the stopwatch |
| Reset | button |  |  | Resets the stopwatch |
| Stop on event | on/off | off |  | Stops when certain events are triggered |
| Stop on ender dragon | on/off | off |  | Stops when the ender dragon is killed |
| Stop on wither | on/off | off |  | Stops when the wither is killed |
| Show milliseconds | on/off | on |  |  |
| Start/Stop key | key | none |  | Key to start/stop the stopwatch |
| Reset key | key | none |  | Key to reset the stopwatch |

## Subtitles

Displays subtitles for sounds, like in Minecraft: Java Edition

Default key: none.

| Setting | Type | Default | Range or choices | Description |
|---|---|---|---|---|
| Size | number | 1 | 0.5 to 2 |  |
| Text color | color | rgba(255, 255, 255, -1) |  |  |
| Background color | color | rgba(0, 0, 0, 0.8) |  |  |
| Font | choice | Noto Sans | Noto Sans, Mojangles |  |

## Swing

Custom attack swing animations

Default key: none.

| Setting | Type | Default | Range or choices | Description |
|---|---|---|---|---|
| Custom attack swing speed | on/off | off |  | Uses a custom attack swing speed value |
| Ignore effects | on/off | off |  | Ignores speed multipliers by effects |
| Swing speed | number | 0.166667 | 0.01 to 1 |  |
| Sword Animations | on/off | off |  | Do you want to be able to chose custom sword animations |
| Mode | choice | Flux | Flux, Windshield Wiper | Which type of swing do you wanna swing |
| Blockhit | on/off | on |  | When right-clicking with a sword, it will be displayed like you're blocking like in older Minecraft Java versions |

## TNTTimer

Displays the time until a TNT block explodes

Default key: none.

| Setting | Type | Default | Range or choices | Description |
|---|---|---|---|---|
| Time only | on/off | off |  | Only display the TNT time |

## Tablist

Displays the name of every user on the server.

Default key: TAB.

| Setting | Type | Default | Range or choices | Description |
|---|---|---|---|---|
| Font | choice | Noto Sans | Noto Sans, Mojangles |  |
| Shadow | on/off | on |  | Displays a shadow behind the text |
| Rainbow text | on/off | off |  |  |
| Text color | color | rgba(255, 255, 255, 1) |  |  |
| Background | on/off | on |  |  |
| Background color | color | rgba(0, 0, 0, 0.3) |  |  |
| Outline | on/off | off |  |  |
| Outline size | number | 1 | 1 to 4 |  |
| Outline color | color | rgba(0, 0, 0, 0.6) |  |  |
| Round corners | on/off | on |  |  |
| Roundness | number | 10 | 0.5 to 45 |  |
| Radius | number | 4.2 | 0.1 to 15 |  |
| Player count | on/off | on |  | Shows the amount of players on the server |
| Max columns | integer | 10 | 1 to 20 |  |
| Max rows | integer | 5 | 1 to 7 |  |
| Text size | number | 1 | 0.1 to 2 | Size of the name text |
| Display heads | on/off | off |  | Displays the player's heads |
| Isometric heads | on/off | off |  | Displays the heads in an isometric view |

## TextHotkey

Sends messages, commands or client commands in chat!

Default key: none.

No settings of its own.

## TimeChanger

Changes the local time

Default key: none.

| Setting | Type | Default | Range or choices | Description |
|---|---|---|---|---|
| Real life time | on/off | off |  | Uses the system's time as the ingame time |
| Custom time passage speed | on/off | off |  | Use a custom tick amount for the passing time |
| Time passage speed | integer | 3 | 0 to 100 | Speed in ticks time should advance per tick |
| Time | integer | 6000 | 0 to 24000 | Target time |

## ToggleSneak

Toggles the sneak state when pressing the sneak key

Default key: none. Draws on the HUD: move it in the HUD editor.

| Setting | Type | Default | Range or choices | Description |
|---|---|---|---|---|
| Anchor | choice | Top left | Top left, Top right, Bottom left, Bottom right |  |
| Centered horizontally | on/off | off |  |  |
| Centered vertically | on/off | off |  |  |
| Font | choice | Noto Sans | Noto Sans, Mojangles |  |
| Shadow | on/off | on |  | Displays a shadow behind the text |
| Rainbow text | on/off | off |  |  |
| Text color | color | rgba(200, 200, 200, -1) |  |  |
| Mod text type | choice | Prefix | None, Prefix, Suffix | Whether the module should have a prefix, suffix or nothing |
| Background | on/off | off |  |  |
| Background color | color | rgba(0, 0, 0, 0.5) |  |  |
| Outline | on/off | off |  |  |
| Outline size | number | 1 | 1 to 4 |  |
| Outline color | color | rgba(0, 0, 0, 0.8) |  |  |
| Round corners | on/off | on |  |  |
| Roundness | number | 10 | 0.5 to 45 |  |
| Radius | number | 4.2 | 0.1 to 15 |  |
| Size | number | 1 | 0.5 to 2 |  |
| Brackets | on/off | on |  | Adds brackets around text |
| Always sneak | on/off | off |  | Always sneaks |
| Hide text | on/off | off |  | Hides the sneak state text |

## ToggleSprint

Toggles the sprint state when pressing the sprint key

Default key: none. Draws on the HUD: move it in the HUD editor.

| Setting | Type | Default | Range or choices | Description |
|---|---|---|---|---|
| Anchor | choice | Top left | Top left, Top right, Bottom left, Bottom right |  |
| Centered horizontally | on/off | off |  |  |
| Centered vertically | on/off | off |  |  |
| Font | choice | Noto Sans | Noto Sans, Mojangles |  |
| Shadow | on/off | on |  | Displays a shadow behind the text |
| Rainbow text | on/off | off |  |  |
| Text color | color | rgba(200, 200, 200, -1) |  |  |
| Mod text type | choice | Prefix | None, Prefix, Suffix | Whether the module should have a prefix, suffix or nothing |
| Background | on/off | off |  |  |
| Background color | color | rgba(0, 0, 0, 0.5) |  |  |
| Outline | on/off | off |  |  |
| Outline size | number | 1 | 1 to 4 |  |
| Outline color | color | rgba(0, 0, 0, 0.8) |  |  |
| Round corners | on/off | on |  |  |
| Roundness | number | 10 | 0.5 to 45 |  |
| Radius | number | 4.2 | 0.1 to 15 |  |
| Size | number | 1 | 0.5 to 2 |  |
| Brackets | on/off | on |  | Adds brackets around text |
| Always sprint | on/off | off |  | Always sprints |
| Hide text | on/off | off |  | Hides the sprint state text |

## TotemCount

Displays the amount of totems in your inventory

Default key: none. Draws on the HUD: move it in the HUD editor.

| Setting | Type | Default | Range or choices | Description |
|---|---|---|---|---|
| Anchor | choice | Top left | Top left, Top right, Bottom left, Bottom right |  |
| Centered horizontally | on/off | off |  |  |
| Centered vertically | on/off | off |  |  |
| Font | choice | Noto Sans | Noto Sans, Mojangles |  |
| Shadow | on/off | on |  | Displays a shadow behind the text |
| Rainbow text | on/off | off |  |  |
| Text color | color | rgba(200, 200, 200, -1) |  |  |
| Mod text type | choice | Prefix | None, Prefix, Suffix | Whether the module should have a prefix, suffix or nothing |
| Background | on/off | off |  |  |
| Background color | color | rgba(0, 0, 0, 0.5) |  |  |
| Outline | on/off | off |  |  |
| Outline size | number | 1 | 1 to 4 |  |
| Outline color | color | rgba(0, 0, 0, 0.8) |  |  |
| Round corners | on/off | on |  |  |
| Roundness | number | 10 | 0.5 to 45 |  |
| Radius | number | 4.2 | 0.1 to 15 |  |
| Size | number | 1 | 0.5 to 2 |  |
| Brackets | on/off | on |  | Adds brackets around text |

## Twerk

Crouch Spam.

Default key: none.

| Setting | Type | Default | Range or choices | Description |
|---|---|---|---|---|
| Delay | integer | 10 | 1 to 100 |  |

## ViewModel

Custom item view model.

Default key: none.

| Setting | Type | Default | Range or choices | Description |
|---|---|---|---|---|
| Swap hands | on/off | off |  | Swaps the main hand and the offhand |
| Reset | button |  |  | Reset transformation |
| Translate | on/off | on |  | Reposition |
| Scale | on/off | on |  | Rescaling |
| Rotate | on/off | off |  | Rotation |
| TranslateX | number | 0 | -2 to 2 |  |
| TranslateY | number | 0 | -2 to 2 |  |
| TranslateZ | number | 0 | -2 to 2 |  |
| ScaleX | number | 1 | 0 to 2 |  |
| ScaleY | number | 1 | 0 to 2 |  |
| ScaleZ | number | 1 | 0 to 2 |  |
| AxisX | number | 0 | -180 to 180 |  |
| AxisY | number | 0 | -180 to 180 |  |
| AxisZ | number | 0 | -180 to 180 |  |

## Waila

Displays the type of the block or entity you're looking at

Default key: none. Draws on the HUD: move it in the HUD editor.

| Setting | Type | Default | Range or choices | Description |
|---|---|---|---|---|
| Anchor | choice | Top left | Top left, Top right, Bottom left, Bottom right |  |
| Centered horizontally | on/off | off |  |  |
| Centered vertically | on/off | off |  |  |
| Font | choice | Noto Sans | Noto Sans, Mojangles |  |
| Size | number | 1 | 0.5 to 2 |  |
| Simple names | on/off | off |  | Uses simplified names |
| Show nametag | on/off | on |  | Uses the nametag of an entity instead of its type, if available |
| Text color | color | rgba(255, 255, 255, -1) |  |  |
| Background color | color | rgba(0, 0, 0, 0.5) |  |  |

## Watermark

Displays the watermark

Default key: none. Draws on the HUD: move it in the HUD editor.

| Setting | Type | Default | Range or choices | Description |
|---|---|---|---|---|
| Anchor | choice | Top left | Top left, Top right, Bottom left, Bottom right |  |
| Centered horizontally | on/off | off |  |  |
| Centered vertically | on/off | off |  |  |
| Font | choice | Noto Sans | Noto Sans, Mojangles |  |
| Size | number | 1.5 | 0.5 to 2 |  |

## Waypoints

Shows holograms for user-defined coordinates.

Default key: none.

| Setting | Type | Default | Range or choices | Description |
|---|---|---|---|---|
| Size | number | 1 | 0.3 to 1.6 |  |
| 3D | on/off | on |  | Renders waypoints in 3D world space |
| Interdimensional | on/off | on |  | Display waypoints from different dimensions |
| Show Coordinates | on/off | off |  |  |
| Ignore world check | on/off | off |  | Ignore in which world a waypoint was created inside of |
| Chat Waypoints | on/off | off |  | Click coordinates in the opened chat to create a waypoint |

## WeatherChanger

Changes the weather

Default key: none.

| Setting | Type | Default | Range or choices | Description |
|---|---|---|---|---|
| Weather | choice | Rain | Clear, Rain, Snow |  |
| Intensity | number | 13.5 | 1 to 30 | Intensity of the chosen weather |

## Zoom

Zoom in or out!

Default key: none.

| Setting | Type | Default | Range or choices | Description |
|---|---|---|---|---|
| Hold | on/off | on |  | Only active when holding keybind |
| Strength | number | 0.5 | 0.01 to 1 | The initial zoom multiplier (lower = stronger zoom) |
| Play sound on toggle | on/off | off |  | Plays the spyglass use/stop using sounds when toggling the module |
| Animation | on/off | on |  | Animates the zooming |
| Animation on disable | on/off | on |  | Animation when disabling the mod |
| Animation speed | number | 16 | 7 to 28 |  |
| Scroll | on/off | on |  | Scroll to increase/decrease Zoom strength |
| Play sound on scroll | on/off | off |  | Plays the spyglass use/stop using sounds when scrolling |
| Scroll sensitivity | number | 0.05 | 0.01 to 0.25 |  |
| Adjust camera sensitivity | on/off | off |  |  |
| Smooth camera | on/off | off |  | Smoothes camera movement |
| Camera sensitivity multiplier | number | 1 | 0.1 to 5 |  |
| Hide hand | on/off | off |  | Hides the hands while Zoom is enabled |

