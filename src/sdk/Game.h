#pragma once
// Boundary with Minecraft. In the DLL, these functions go through addresses found by signature.
// Everything goes through a Backend: src/game/Live.cpp connects it to the real game, the tests replace it with known values.
#include <array>
#include <map>
#include <memory>
#include <optional>
#include <string>
#include <unordered_map>
#include <vector>
#include "../core/Types.h"
class Module;
namespace sdk {
struct GuiData { float width = 0, height = 0, scale = 1, invScale = 1; };   // +0x50, +0x54, +0x5C, +0x60
enum class InputDevice : int { None = 0, KeyboardMouse = 1, Touch = 2, Gamepad = 3 };          // 0x1689e0
enum class Action : int { Sneak, Sprint };
enum GameKey : int { KeyForward, KeyLeft, KeyBack, KeyRight, KeyJump, KeySneak, KeySprint };
enum MoveFlag : std::uint16_t { MoveSneak = 0x001, MoveJump = 0x080, MoveSprint = 0x100 };   // bits read at +0x10 / +0x11
struct FloatOption { float min = 0, max = 0, value = 0, defaultValue = 0; };                  // +0x10 .. +0x1C
struct IntOption { int max = 0, min = 0, value = 0; };                                        // +0x10, +0x14, +0x18 (the DLL's order)
struct HitResult { Vec3 from; int type = 0; Vec3 to; int face = 0; };                                       // +0x00, +0x18, +0x2C; type 1 = entity
struct WorldBlock { int id = 0; bool solidTop = false; int emission = 0; };                     // 0x195c90, 0x195e90, 0x193e30
struct BlockView {                                  // a block of the world or of a schematic
    int id = 0, data = 0;                          // type + 0x17E, block + 0x50
    int material = 0; bool liquid = false;         // (type + 0x28): +0, +5
    std::string name, shortName;                   // type + 0xE8, + 0x98
    std::vector<std::pair<std::string, std::string>> states;   // 0x1d6b20: NBT "states" as text
    std::uint8_t layer = 0;                        // 0x195c30: render layer (1 to 4 transparent, 13 End portal)
    bool customShape = false;                      // 0x193f50, and shape missing from the game's (0x195830)
    const void* handle = nullptr;
};
struct Geometry {                                  // vertices of a mesh, in the order of the game's tessellator
    std::vector<Vec3> at; std::vector<std::uint32_t> color; std::vector<std::array<float, 4>> extra; std::vector<Vec2> uv, uv2;
};
struct Baked { Geometry geometry; std::shared_ptr<void> uploaded; };   // uploaded: game mesh, created on first display
struct BlockEntity {                               // chest, pot, cauldron... of a schematic
    const void* handle = nullptr; BlockPos position; Vec3 min, max;   // + 0x08, + 0x50
    const BlockView* plant = nullptr;              // 0x167c10, plant of a flower pot
    std::optional<Color> potion;                   // 0x197d60 then 0x197e80
    std::optional<std::uint32_t> dye;              // 0x197dc0, 0x197e20
    BlockEntity* pair = nullptr;                   // 0x1980f0, other half of a large chest
    BlockPos pairPosition; std::uint8_t pairFlags = 0;   // 0x198150, 0x198090 (value 2: this half is the one drawn)
};
struct Schematic {                                 // 0xD0, loaded .litematic, .schem or .mcstructure file
    struct Placed { BlockPos at; std::shared_ptr<BlockEntity> entity; };
    std::byte head[0x20]{};                        // name and palette: not detailed
    std::vector<const BlockView*> blocks;          // 0x20
    std::vector<const BlockView*> liquids;         // 0x38: second layer (blocks in water)
    std::byte rest[0x18]{};
    std::vector<Placed> entities;                  // 0x68
    std::unordered_map<int, BlockEntity*> entityAt;   // 0x80, by block rank
    std::uint16_t width = 0, height = 0, length = 0;   // 0xC0
    bool ready = false;                            // 0xC6
    bool byColumns = false;                        // 0xC7: order x, y, z instead of y, z, x
    std::byte tail[8]{};
    std::size_t index(BlockPos at) const { return byColumns ? (std::size_t(at.x) * height + at.y) * length + at.z : at.x + (std::size_t(at.y) * length + at.z) * width; }
    bool holds(BlockPos at) const { return at.x >= 0 && at.y >= 0 && at.z >= 0 && at.x < width && at.y < height && at.z < length; }
    const BlockView* get(const std::vector<const BlockView*>& layer, BlockPos at) const { return holds(at) && index(at) < layer.size() ? layer[index(at)] : nullptr; }   // 0x14d50, 0x14df0
    BlockEntity* entity(BlockPos at) const { const auto i = holds(at) ? entityAt.find(int(index(at))) : entityAt.end(); return i == entityAt.end() ? nullptr : i->second; }   // 0x14e90
};
struct CauldronFluid { int kind = 0, layer = 0; Color color; };   // kind: 4 tinted, 5 water, 6 lava, 7 powder snow
struct Tessellation {                              // what is asked of the game's block tessellator
    const BlockView* block = nullptr; BlockPos at; int layer = 0;   // layer: + 0x47940
    bool model = false;                            // 0x1546f0 instead of 0x1749c0
    const BlockView* plant = nullptr; std::optional<CauldronFluid> fluid;   // + 0x80: details for pots and cauldrons
};
struct Image { int width = 0, height = 0; std::vector<std::uint8_t> pixels; };   // four bytes per pixel
struct Skin { Image picture, cape; std::optional<std::string> geometry; const void* handle = nullptr; };   // SerializedSkin: + 0xA4, + 0xD4, + 0x118 (JSON)
struct SkinTarget {                                // player or entity whose skin is copied
    bool player = false; std::string name, nameTag; Skin skin;   // name: player list (empty = missing); nameTag: shown above them
    bool drawable = false; std::string space, shortName; std::vector<std::string> textures;   // entity: identifier and images of its model
};
struct LightPair { std::uint8_t sky = 0, block = 0; };                                       // 0x196b90, 0 to 15
struct PlayerEntry {                               // a player of the world's list (0x16baf0)
    std::string name;                              // +0x38
    std::int64_t uniqueId = 0;                     // +0x20
    int platform = -1;                             // +0x98
    std::string skinId;                            // *(+0xA0)
    bool host = false;                             // +0xC1
};
struct Panorama { std::string name; bool active = false; float yaw = 0; };   // 0x978028, 0x97801c, 0x978020
struct ActorView {                                 // what the DLL reads from an entity to outline it
    std::int64_t id = 0; bool self = false, player = false, mob = false, item = false, projectile = false, vehicle = false;
    bool itemFamily = false, hiddenType = false, invisible = false, spectator = false, excluded = false;   // hiddenType: types 0x42 and 0x45; excluded: 0x173870
    Vec3 position; Vec2 size;                      // 0x2c0240, 0x192670 + 0x18 (width, height)
    float eyeHeight = 0;                           // point 6 - point 0 (0x192e80)
    Vec2 rotation; std::optional<float> headYaw;   // 0x2ecbe0, 0x2ecb10
    int type = 0; bool dying = false;              // composants 0x4f6ba419, 0x710a62c4
};
struct StackChange { std::string before, after; int beforeCount = 0, afterCount = 0; std::int64_t item = 0; };   // action d'InventoryTransaction
struct LocalTime { int year = 0, month = 0, day = 0, hour = 0, minute = 0, second = 0; };
struct UIControl { Vec2 position; Vec2 size; bool dirty = false, valid = true; float scale = 1, alpha = 1; };         // +0x10, +0x48
struct ItemStack {
    std::string name; int count = 0; bool sword = false; int lightLevel = 0;      // name: Item + 0xD8, count: +0x22
    int maxDamage = 0, damage = 0; bool enchanted = false;                        // 0x16a260, 0x169e70, 0x16ad60
    int rarity = 0;                                                               // Item + 0x1BC
    const void* handle = nullptr;                                                 // the game's stack, to draw it
};
struct PackInfo { std::string icon, folder; };                                      // 0x15b3f0 (pack_icon.png), +0x28
struct Attribute { float min = 0, max = 0, value = 0; };                             // AttributeInstance + 0x74, +0x78, +0x7C
struct Target { std::string name, shortName, nametag; bool found = true, excluded = false; std::map<std::string, Attribute> attributes; ItemStack item; };   // block (type + 0xE8, + 0x98) or entity (component 0xdeb6534f + 0x88, + 0x20)
struct Mesh { int id = 0; bool ready = false; };                                     // 0x140090 (ready), 0x13f9e0 (release)
struct Effect { int id = 0; std::string name; int duration = 0, amplifier = 0; };  // +0x00, MobEffect + 0xB0, +0x04, +0x20; empty name = unknown effect
struct Matrix { float m[16] = {1, 0, 0, 0, 0, 1, 0, 0, 0, 0, 1, 0, 0, 0, 0, 1}; bool operator==(const Matrix&) const = default; };   // by columns
struct ChunkInfo { int state = 0, sections = 0; bool complete = false; std::vector<int> states; };              // +0xF4 (2 = generated), 0x1626d0 (0x68-byte elements, all with +0x18 != -1)
struct HoveredItem {                               // 0x15d450 + 0x15d4b0: slot hovered in an inventory
    int slot = -1; std::optional<ItemStack> item;
    std::string label;                             // 0x16a770, displayed name, on several lines
    bool hasItems = false; std::vector<std::pair<int, ItemStack>> items;   // NBT "Items", with their "Slot"
    std::int64_t mapId = 0;                        // NBT "map_uuid"
};
struct Food { int nutrition = 0; float saturation = 0; bool alwaysEdible = false; };      // Item + 0x1C8: +0x10, +0x14, +0x7C
struct HungerBar {                                 // read by the HUD hook (0x364af0) while the game draws the bar
    struct Icon { std::string texture; Vec2 corner, atlas; };   // null atlas: the whole image is 9 x 9
    bool drawn = false, poisoned = false;          // module + 0x94, + 0x1B0 (effet Faim)
    Vec2 at, places[10];                           // + 0x98, + 0xA0
    Icon icons[2][3];                              // [Hunger effect][empty, full, half]
    int width = 0, height = 0; std::vector<std::uint8_t> alpha;   // image of the empty icon, to extract its outline
};
struct Box { Vec3 min, max; };
struct Backend {
    HungerBar hungerBar;
    std::optional<Food> mainHandFood;
    std::optional<Box> targetBox;                  // 0x195e20, box of the targeted block
    std::function<std::string(const std::string&)> gifFrame;   // 0x54ce0 / 0x54300: texture of the current frame, empty if unreadable
    std::function<void()> releaseMouse;            // 0x164aa0
    std::function<std::optional<ChunkInfo>(int cx, int cz)> chunkInfo;   // 0x196520 then 0x196e80
    std::function<std::optional<std::vector<std::optional<Color>>>(BlockPos from, BlockPos to, int width, int height)> mapColors;   // 0x163780, line by line; empty = not ready yet
    std::function<bool(BlockPos from, int side, std::vector<const void*>& blocks)> readBlocks;   // 0x197060
    std::function<const BlockView*(BlockPos)> worldBlock, worldLiquid;   // 0x174510, 0x196590 (seconde couche)
    std::function<bool(BlockPos)> chunkLoaded;     // 0x1967a0, state 11
    std::function<std::optional<Schematic>(const std::string& path)> loadSchematic;   // 0x3220: empty if unreadable
    std::function<void(const Tessellation& what, Geometry& out)> tessellate;   // adds the block's vertices to out
    std::function<void(const Baked& mesh, bool blended)> drawGeometry;   // 0x140690 with the block texture, material 0xc7720 or 0xc7750
    std::function<void(const BlockEntity& entity, const BlockView* block)> drawBlockEntity;   // 0x195070
    std::function<bool()> endPortalTexture;        // 0x1d2560: prepares "mario/schematica_end_portal", false if impossible
    std::function<const BlockView*(const std::string&)> blockNamed;      // 0x197ab0
    std::function<const void*(const std::string& resource)> texture;
    bool gameReady = true;                         // global 0x977f38 + 0x1E8
    std::function<std::optional<SkinTarget>(bool self)> skinTarget;   // 0x16bd80 (targeted entity) or the player, then 0x192780
    std::function<void(const Skin& skin, bool keepGeometry)> wearSkin;   // 0x201fb0: changes the skin and tells the server
    std::function<std::optional<std::string>(const std::string& path)> readPackFile;   // 0x15cb20, in the active resource packs
    std::function<bool(const std::string& path)> pathExists;   // 0xaa100, chemin complet
    std::function<void(const std::string& path)> createFolder;   // 0xaaaa0
    std::function<bool(const std::string& path, const std::string& content, bool binary)> writeFile;
    HoveredItem hovered;
    std::function<void(const std::string& title, const std::string& text, float seconds)> notify;   // 0x50b290 then 0xbe9d0
    std::function<bool(const std::string& message)> partyMessage;   // 0xaefb0: Hive party tracking; true = message to hide
    std::function<void()> partyTick, partyReset;   // 0xaef70, 0xaef90
    std::function<void(int form, std::optional<int> button)> answerForm;   // ModalFormResponse packet (0x65)
    float headYaw = 0;                             // component 0xbabe7211 of the player
    void* localPlayer = nullptr;
    bool hudVisible = true;                        // global 0x978019
    std::string screenName;                        // global 0x972ea0, e.g. "hud_screen"
    std::function<UIControl*(const std::string&)> findControl;   // 0x153c30, on the displayed screen (global 0x977fe0)
    bool onHive = false;                           // 0xad9a0
    std::vector<std::optional<ItemStack>> inventory;   // 0x192930, 36 slots
    std::optional<ItemStack> offhand, mainHand;    // 0x1927e0, 0x193600
    std::optional<ItemStack> armor[4];             // 0x192d90, head to feet
    std::vector<Effect> effects;                   // component 0xe6a1b550, 0x90-byte elements
    std::vector<Matrix> matrices{Matrix{}};        // 0x174600: transformation stack, relative to the game's
    const void* drawnStack = nullptr;              // game stack to draw ("pile", "bloc")
    Matrix lastMatrix;                             // last one passed to draw
    std::map<std::string, float> attributes;       // 0x173ba0, current value at +0x7C
    bool creative = false, spectator = false;      // 0x193570, 0x193590
    float mouseX = 0, mouseY = 0, guiWidthPixels = 1;   // globals 0x978458, 0x97845C ; GuiData + 0x48
    std::function<bool(int)> keyDown;              // 0x50a220 / 0x4f8d0
    std::function<int(int)> gameKey;               // 0x168900 selon l'action (GameKey)
    bool mouseDown[2]{};                           // 0x50a260, 0x50a270
    std::function<bool(int)> padDown;              // 0x50a280
    float triggers[2]{};                           // 0x50a2a0 (>0 = pressed)
    Vec2 sticks[2];                                // 0x50a2c0, 0x50a2d0
    bool chatHeads = false, isometricHeads = false;
    std::function<void(bool restore)> alignChatStack;
    int cameraMode = 0;                            // 0x166860, 0 = first person
    float swingProgress = 0;                       // 0x191d20
    std::function<void()> grabMouse, rebuildAllChunks;   // 0x164a40, 0x15c430
    std::function<void(int x, int y, int z)> rebuildChunk;   // 0x15c640, section coordinates
    std::function<void(bool)> setPartyOverlay;     // HiveUtils object + 0x228
    std::map<int, bool> boolOptions;               // 0x166780
    std::function<std::int64_t(void*)> runtimeId;
    bool chunkReloadPending = false;               // global 0x978081
    Color biomeColor;                              // 0x193c10
    std::function<void(const std::string& op, const std::vector<float>& values, const std::string& text)> draw;   // all primitives
    Vec3 playerPosition;                           // 0x17bde0
    Vec2 playerRotation;                           // 0x17bf20 (tangage, lacet)
    float cameraRotation[4] = {0, 0, 0, 1};        // 0x17e250 + 0x30, quaternion x y z w
    std::function<std::optional<Vec2>(Vec3)> toScreen;   // 0xca030, world position -> screen
    std::function<float(const std::string&)> labelHeight;   // 0x168370 with the game's font 2
    std::optional<Vec2> savedRotation;             // global 0x972ee0: vraie rotation pendant Freelook
    Vec3 cameraAngles;                             // 0x174600 + 0x118
    float playerSpeed = 0;                         // 0x1926d0, blocks per second
    float experience = -1;                         // attribute minecraft:player.experience; -1 = missing
    int gameMode = 0;                              // 0x193400
    short hurtTime = 0;                            // +0x19C
    int levelTime = 0;                             // 0x167730
    std::string biome;                             // 0x1969f0, empty = no world
    Target target;                                 // what hit points at: 0x196xxx (block), 0x169100 (entity)
    int minHeight = -64, maxHeight = 320;          // Dimension + 0xC8, + 0xCA
    HitResult hit;                                 // 0x16b970
    std::uint16_t moveFlags = 0;                   // 0x21f500
    InputDevice device = InputDevice::KeyboardMouse;
    bool actionDown[2]{};                          // 0x168940 / 0x168990
    int actionKey[2]{}, actionButton[2]{}, actionButton2[2]{};   // 0x168900
    std::map<int, FloatOption> floatOptions;       // 0x166780
    bool profanityFilter = true;                   // 0x1642b0 + 0x18
    bool hudElementVisible[32]{};                  // 0x168f70
    int activePackCount = 0;
    int ping = 0; bool localWorld = false;         // 0x50a630, 0x164980
    int serverPort = 0;                            // 0x60c10() + 0x8C
    std::string serverHost, serverAddress;         // 0x60c10() + 0x08 and + 0x28
    std::vector<std::string> onlinePlayers;        // 0x16baf0
    std::vector<PlayerEntry> playerList;           // the same list, in detail
    Panorama panorama;                             // request of the "panorama" command
    bool hasLevel = true; std::int64_t seed = 0;   // 0x173730, 0x16c110
    char commandPrefix = '.';                      // 0x9784c0
    bool silentEject = false, ejectRequested = false;
    std::function<void()> clearChat;
    std::function<bool(const std::string&)> clipboard;   // 0x4f910
    std::function<std::string(int)> keyName;       // 0x377130
    std::function<bool(const std::string&)> fileExists;  // 0xaa100 after 0xc7d10: relative to the Images folder
    std::function<std::optional<Image>(const std::string& path)> readImage;   // 0xb4b70 (stb_image)
    std::function<bool(const std::string& path, const Image& image)> writeImage;   // 0x200d90, PNG
    std::function<bool(const std::string& path)> openFolder;   // 0x52ce0, Windows Explorer
    std::string configFolder;                          // where to write Configs and ConfigBackups; empty = dataFolder, like the DLL
    std::string dataFolder;                            // 0xaa850: client folder, ending with "\ "
    std::function<bool(const std::string& name)> soundExists;                  // 0xaa100 in the Audio folder
    std::function<void(const std::string& name, float volume)> playSoundFile;  // MediaSource.CreateFromUri then BackgroundMediaPlayer.Current
    std::function<void()> pauseSoundFile;
    std::function<void*(int optionId)> option;         // 0x166780: option object (value at +0x10)
    std::function<int(const void* option)> optionType; // 0x166720: 0 = boolean
    bool rayTracing = false, deferred = false;     // 0x166800, 0x1667a0
    LocalTime localTime;
    std::function<Vec3(void* actor)> actorPosition;
    std::function<void()> refreshGuiScale;         // 0x1983c0
    std::function<void()> applyRenderDistance;     // 0x198360
    std::function<void()> clearItemRotations;      // 0x386600: clears the player's component 0xeb873e36
    GuiData gui;
    std::string serverName;
    std::string hiveLastGame, hiveLastQueue;       // globals 0x970b20, 0x970b40
    Vec3 cameraPosition;                           // 0x162e90
    int dimension = 0;                             // 0x1675b0: 0 surface, 1 Nether, 2 End
    int deathTime = 0;                             // 0x192100
    std::optional<BlockPos> deathPosition;         // 0x192170
    std::string worldName;                         // 0x17bb40, local world
    std::string skinPlayerName;                    // 0x1982a0 -> 0x154340
    std::vector<std::string> chatMessages;         // GuiData + 0x150, text at +0x90
    std::function<ItemStack(std::int64_t item)> makeStack;
    std::function<const void*(const std::string& name)> stackNamed;   // game stack for "objet"
    std::vector<PackInfo> packInfos;               // same indices as activePacks
    std::function<std::string(const std::string& folder)> packName;   // 0x28d150: name read from texts/en_US.lang, empty while missing
    std::vector<std::string> activePacks;          // 0x164370 + 0xA0, name at +0x110
    std::int64_t localRuntimeId = 0;
    bool gameHasInput = false;                     // 0x193a20
    std::function<bool(int)> gameKeyHeld;          // 0x168940 selon l'action (GameKey)
    std::function<void(int key, bool down)> sendKey;     // 0x54dc70
    std::function<void(BlockPos)> openInventory;   // ContainerOpen packet (0x2E) given to the game
    std::function<void(int window, int type)> closeContainer;   // ContainerClose packet (0x2F) sent
    std::function<void()> resetMotionBlur;         // 0xd26f0
    std::function<bool(int cx, int cz, int y)> sectionReady;   // 0x196e80 then section state (0 or 7)
    std::function<std::optional<WorldBlock>(BlockPos)> blockAt;   // 0x1965a0, block by block
    std::function<LightPair(BlockPos)> lightAt;    // 0x196b90
    std::function<bool(const std::string& player)> hasHead;   // 0xd35b0, player head available
    std::vector<ActorView> actors;                 // 0x50a860
    std::int64_t targetId = 0;                     // 0x16b970 -> 0x169100
    std::function<std::vector<StackChange>(const void* packet)> stackChanges;   // inventory actions (source 0, container 0)
    float centeredAlpha = 1;                       // fourth component of the color passed to 0xc85b0
    std::function<int(const void*)> packetId;      // 0x15b720, virtual method of the packet
    int fps = 0;                                   // global 0x978170
    int leftCps = 0, rightCps = 0;
    float deltaTime = 0;                           // global 0x978010
    std::int64_t timeMillis = 0, clockMillis = 0, steadyNanos = 0;
    bool inGameScreen = true, clickGuiOpen = false; int clickGuiTab = 0;
    std::function<void(int soundId)> playSound;
    std::function<void(int optionId, bool value)> setBoolOption;
    std::function<bool(const std::string&)> isBlocked;
    std::function<void(const std::string&)> log;
    std::function<void(const std::string&)> chat;  // Text packet (9) or command
    std::function<float(const std::string&, float size, int font)> textWidth;
    std::function<float(float size, int font)> textHeight, fontHeight;
    std::function<void(Vec2, const std::string&, Color, float size, int font, bool shadow)> drawText;
};
Backend& backend();

void* getLocalPlayer();                            // (*g_clientInstance)->vtable[0xF8/8]
GuiData getGuiData();                              // g_clientInstance + 0x650
std::string getWorldName();                        // 0x17bb40: server, otherwise local world
ItemStack makeStack(std::int64_t item, const std::string& name);   // 0x16aad0, one copy of this item
std::string getServerName();                       // 0x61180
bool isModuleBlocked(const std::string& name);     // 0x2ee20 / 0x2ef30
void displayBlockedMessage(const std::string& name);
void notifyToggled(Module* m, bool on);            // 0x271d00
void log(const std::string& text);
bool isInGameScreen();                             // 0x50a1f0
bool isClickGuiOpen();
int getClickGuiTab();                              // 0x480300
float getTextWidth(const std::string& s, float size, int font);   // 0xc0bd0
float getTextHeight(float size, int font);                        // 0xc7800
void drawText(Vec2 at, const std::string& s, Color c, float size, int font, bool shadow, float alpha = 1);   // 0xc83b0
bool isHudVisible();
const std::string& screenName();
UIControl* findControl(const std::string& name);
void setControlScale(UIControl& c, float scale);   // visiteur 0x7bb1d0
bool isControlValid(UIControl& c);                 // 0x1541f0
void visitControl(UIControl& c);                   // visitor without effect on the position (0x7ac780)
void relayoutControl(UIControl& c);                // visiteur 0x7bb1a0
bool isKeyDown(int key);
int getGameKey(GameKey k);
bool isPadDown(int button);
bool isKeyboardDown(int key);                      // 0x50a220
bool getBoolOption(int optionId);
void* findOption(int optionId);
bool* boolOption(void* option);                    // null if the option is not a boolean
void resetBoolOption(void* option);                // default value then notification (0x121840)
void rebuildAllChunks();                           // without a player: requested on the next load
void rebuildChunk(BlockPos section);
std::int64_t getRuntimeId(void* actor);
float getAttribute(const std::string& name, float missing);

// Rendering primitives. In the DLL they fill the game's tessellator (global 0x9756d0); here each one is passed to Backend::draw.
float snap(float v);                               // 0x168ef0, snaps to screen pixels
float snapThickness(float v);                      // rounded to the pixel, one pixel minimum
float getFontHeight(float size, int font);         // 0xc7850
namespace draw {
struct Rect { float x0, y0, x1, y1; };
enum Mode : int { Quads = 1, Triangles = 2, TriangleStrip = 3, LineStrip = 5 };
void begin(Mode mode, int reserve = 0);                             // 0x151210
void end();                                        // 0x163cd0
void tint(Color c);                                // 0xc7680
void vertex(float x, float y, float z = 0);        // 0x1516a0
void vertexUV(float x, float y, float z, float u, float v);   // 0x151800
void color(Color c);                               // 0x151c50
void color(Color c, float alpha);                  // 0x151ce0
void rect(Rect r, Color c, float alpha);           // 0xcad40 (two triangles)
void rounded(Vec2 at, Vec2 size, float radius, Color c, float smoothness);        // 0xcb0f0
void roundedInBatch(Vec2 at, Vec2 size, float radius, Color c, float smoothness, int corners = 15); // 0xcb1e0, between begin and end; corners: four bits, one per corner (0x22: bottom left)
void roundedOutline(Vec2 at, Vec2 size, float radius, Color fill, Color outline, float thickness, float smoothness);   // 0xcb950
void outlineInBatch(Vec2 at, Vec2 size, float smoothness, Color fill, Color outline, float thickness, float radius, int corners = 15);   // 0xcba80, between begin and end
void circle(Vec2 center, Vec2 radius, Color c, float smoothness);                 // 0xcaaf0
void line(Vec2 from, Vec2 to, float width, Color c);                              // 0xc8360
void ring(Vec2 center, Vec2 radius, Color c, float smoothness, float width);      // 0xca910
void centeredText(Vec2 at, const std::string& s, Color rgb, float size, int font);// 0xc85b0
void textAt(Vec2 at, const std::string& s, Color rgb, float size, float alpha, bool shadow, bool centerX, bool centerY, int font = 7);   // 0xc85b0, full shape
void fittedText(Vec2 at, const std::string& s, Color c, float maxWidth, float size, bool shadow = false, bool centerY = true);   // 0xc88c0, centered and shrunk if it overflows
void quad(Vec2 a, Vec2 b, Vec2 c, Vec2 d);          // 0xc8180
void item(const std::string& name, Vec2 at, float scale);                         // 0xc9260, stack built through NBT
void middleText(Vec2 at, const std::string& s, Color c, float size, int font, bool shadow);   // 0xc7960, vertically centered on at.y
void playerHead(const std::string& player, Vec2 at, float size);            // 0xd4c10, flat head
void isometricHead(const std::string& player, Vec2 center, float size);     // 0xd4ff0
void groundText(Vec3 at, const std::string& s, Color c, float scale);       // 0x174600 + 0x168520, text lying on the ground, centered
void colorRGBA(float r, float g, float b, float a);  // 0x151bd0
void lines();                                      // begin in mode 4
void box(Vec3 from, Vec3 to, Color c);              // 0xca110, 12 edges, relative to the camera
void image(const std::string& resource, Vec2 at, Vec2 size);                      // 0xccf90, PNG embedded in the DLL
void endTexturedFile(const std::string& path, bool throughBlocks);   // image on disk; 0xc7700 or 0xc7740
void endTextured(const std::string& resource);      // 0x1425b0 then 0x163eb0, game texture
void stack(const ItemStack& s, Vec2 at, float alpha, float scale, bool glint);    // 0xc9260
void block(const ItemStack& s);                     // 0x1749c0, 3D block
const void* texture(const std::string& resource);    // 0x142390: texture loaded once and for all
void keep(Mesh& m);                                 // 0x151d80, keeps the vertices instead of showing them
void replay(const Mesh& m);                         // 0x140190
void replayTextured(const Mesh& m, const std::string& resource);   // 0x140690
void geometry(const Baked& m, bool blended);        // 0x140690, blocks already tessellated
void blockEntity(const BlockEntity& e, const BlockView* block);   // 0x195070
void clip(Vec2 at, Vec2 size);                      // 0x141380, only draws inside this area
void unclip();                                      // 0x141430
void spin(float radians);                           // rotates in the plane of the screen
void flush();                                       // 0xc7d00
void push();                                        // copy of the current matrix
void pop();
Matrix& matrix();
void translate(float x, float y, float z);
void isometric(float x, float y, float size);       // places a block seen in isometric view
void imageFile(const std::string& path, Vec2 at, Vec2 size, Color c = {1, 1, 1, 1}, float alpha = 1);   // 0xc8c40, file on disk
void scale(float x, float y, float z);
void rotate(const float quaternion[4]);             // 0x199fd0
void label3D(float x, float y, const std::string& s, Color c);   // 0x168520, the game's font 2
void scale(float k);                                // x and y columns only
}
std::int64_t currentTimeMillis();
std::string withoutFormat(const std::string& s);   // 0x4f7c0, removes "§x" (and any non-ASCII character, with the next one)
Vec2 lookRotation();                               // savedRotation, otherwise the player's rotation
std::string prettyName(const std::string& id);     // "oak_log" -> "Oak Log", trailing space included when there are several words
std::int64_t clockMillis();                        // 0x34d70, system clock
std::int64_t steadyNanos();                        // high resolution counter
void playSound(int soundId);                       // 0x16be20
void setBoolOption(int optionId, bool value);      // 0x166780 + write
int getPacketId(const void* packet);               // 0x15b720
Vec3 getPlayerPosition();
Vec3 actorPosition(void* actor);                   // 0x17bde0
std::vector<std::string> readLines(const std::string& path);   // 0xaabd0
int getLevelTime();
std::uint16_t& moveFlags();                        // only use with a player
FloatOption& getFloatOption(int optionId);
bool isActionDown(Action a);
int getActionKey(Action a);                        // keyboard key
bool isActionButton(Action a, int button);         // controller button (game value - 1)
LocalTime getLocalTime();
void refreshGuiScale();
void setControlPosition(UIControl& c, Vec2 p);     // 0x153920 then a new layout pass (0x153b80)
void notify(const std::string& title, const std::string& text, float seconds);
void sendChatOrCommand(const std::string& text);   // 0x2195d0
bool setClipboard(const std::string& text);
std::string keyName(int key);                      // 0x377130: tables of src/sdk/KeyNames.inc
int keyNamed(const std::string& lowered);          // keyboard key with this name, -1 if none
bool writeText(const std::string& path, const std::string& text, bool append);
void removeFile(const std::string& path);
bool fileExists(const std::string& relativePath);
bool pathExists(const std::string& path);
template <class T> T& at(void* p, std::size_t off) { return *reinterpret_cast<T*>(static_cast<std::byte*>(p) + off); }
}
