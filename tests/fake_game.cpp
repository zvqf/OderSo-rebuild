// Runs src/game against a fake Minecraft: same memory layouts as those read by the original DLL,
// fake functions to hook, fake renderer that records what it receives. No link with the real game.
#define NOMINMAX
#include <windows.h>
#include <atomic>
#include <cstdio>
#include <cstring>
#include <fstream>
#include <map>
#include <memory>
#include <set>
#include <sstream>
#include <string>
#include <string_view>
#include <format>
#include <thread>
#include <unordered_map>
#include <vector>
#include "../src/core/GlobalSettings.h"
#include "../src/modules/Nick.h"
#include "../src/modules/Subtitles.h"
#include "commands/CommandManager.h"
#include "core/Memory.h"
#include "core/ModuleManager.h"
#include "core/GlobalSettings.h"
#include "game/Addresses.h"
#include "game/Hook.h"
#include "game/Live.h"
#include "game/Tessellator.h"
#include "sdk/Game.h"
using game::field;
static int failures = 0, checks = 0;
static void check(bool ok, const char* what) { ++checks; if (!ok) ++failures; std::printf("%s %s\n", ok ? "ok    " : "ECHEC ", what); }

struct Blob { alignas(16) std::byte b[0x2000]{}; operator void*() { return b; } };
template <class T> void put(void* o, std::size_t at, T v) { field<T>(o, at) = v; }
// --- fake game functions
static std::atomic<int> huds, ticks, mice, levels, attacks, chats, sends, keysSeen, meshes, vertices, flushes, badMesh, materials; static std::string lastChat; static std::vector<std::string> texts; static std::map<std::string, float> textX; static int biggestMesh = 0; static std::set<std::string> materialNames;
#define GAME __declspec(noinline)
static volatile int sink;
struct VTable { void* f[0x100]{}; };
#include "fake_world.h"
GAME void fakeHud(void* v, void* c) { sink = sink + 1; huds += v != c && field<std::string>(field<void*>(field<void*>(v, 0x50), 8), 0x20) == "hud_screen"; }
GAME void fakeTick(void* s) { sink = sink + 2; ticks += s != nullptr; }
GAME LRESULT fakeWindow(HWND, UINT m, WPARAM, LPARAM) { sink = sink + 3; if (m == WM_KEYDOWN) ++keysSeen; return 7; }
GAME void fakeMouse(void* s) { sink = sink + 4; mice += s != nullptr; }
GAME void fakeLevel(void* a, void* b, void* c) { sink = sink + 5; levels += a != b || c; }
GAME void fakeAttack(void* a, void*, void* c, void*) { sink = sink + 6; attacks += a != c; }
GAME void fakeChat(void*, std::string* s) { sink = sink + 7; ++chats; lastChat = *s; }
static void* lastSent = nullptr;
GAME void fakeSend(void*, void* p) { sink = sink + 8; ++sends; lastSent = p; }
GAME void fakeRenderMesh(void* mesh, void* screen10, void* mat, void* tex, int a, int b, void* o1, std::uint64_t z, void* o2) {
    sink = sink + 9; ++meshes;
    auto& d = field<game::MeshData>(mesh, 0x58); vertices += static_cast<int>(d.positions.size()); biggestMesh = std::max(biggestMesh, static_cast<int>(d.positions.size()));
    checkTexture(tex); const bool zero = true; lastMatrixX = gameMatrix[12];
    const bool good = screen10 && mat && zero && !a && !b && !z && field<std::uint8_t>(o1, 0x20) == 0 && field<std::uint8_t>(o2, 0x40) == 0 && field<std::uint8_t>(mesh, 0x40) == 1 && field<std::uint8_t>(mesh, 0x41) == static_cast<std::uint8_t>(d.mode) &&
        field<std::uint16_t>(mesh, 0x1F0) == 0 && field<std::uint8_t>(mesh, 0x1F2) == 0xFF && field<std::uint8_t>(mesh, 0x20F) == 0xFF && field<std::uint16_t>(mesh, 0x210) == 0 && field<std::uint8_t>(mesh, 0x212) == 1 && field<std::uint8_t>(mesh, 0x25A) == 1 &&
        !d.positions.empty() && (d.colors.size() == d.positions.size() || (d.colors.empty() && field<std::uint64_t>(tex, 0x140) == 1));
    if (!good) ++badMesh;
}
// --- tables virtuelles
static void* player_ = nullptr; static void* getPlayer(void*) { return player_; }
static int levelTime(void*) { return 1234; }
static void getMaterial(void*, void** out, void* h) { static int m; out[0] = &m; out[1] = nullptr; ++materials; materialNames.insert(field<std::string>(h, 8)); }
static int fontWidth(void*, const std::string_view* s, float size, std::uint64_t flag) { if (flag & 0xFF) return 0; return static_cast<int>(static_cast<float>(s->size()) * 6 * size); }
static float fontLine(void*) { return 9; } static float fontPixel(void*) { return 1; } static int fontType(void*, int) { return 0; }
static std::atomic<int> badText;
static void drawText(void*, void* font, const float* r, const std::string* s, const Color* c, float alpha, int z, const float* measure, const std::uint64_t* caret) {
    if (!font || r[1] != 0 || r[3] != 0 || z || *caret || !(measure[0] > 0) || !(alpha >= 0) || !(c->a >= -1)) ++badText;
    texts.push_back(*s); textX[*s] = r[0];
}
static void flushText(void*, float a, std::uint64_t b) { flushes += a == 1.0f && b == 0; }
static int packetId(void*) { return 9; }
static std::uint8_t* code; static std::size_t used = 0;
static std::uintptr_t emit(std::initializer_list<int> op, const void* target, int tail) {   // instruction with a relative displacement
    std::uint8_t* at = code + used; std::size_t n = 0; for (int b : op) at[n++] = static_cast<std::uint8_t>(b);
    const std::int32_t d = static_cast<std::int32_t>(reinterpret_cast<std::intptr_t>(target) - reinterpret_cast<std::intptr_t>(at + tail)); std::memcpy(at + n, &d, 4); used += 16;
    return reinterpret_cast<std::uintptr_t>(at);
}
static const std::map<std::uint32_t, std::uint64_t> getters = {
#include "game/Getters.inc"
};
#pragma pack(push, 2)
struct Click { short x, y, dx, dy; std::uint8_t button; std::int8_t action; std::byte rest[10]; };
#pragma pack(pop)

// Three game functions tied to global settings
static std::atomic<int> pauses, hurts, opened, mouseCalls; static bool closedOnHit = false;
GAME static void fakeUnfocus(void*) { ++pauses; } GAME static void fakeHurt(void* p) { ++hurts; closedOnHit = field<bool>(p, 0xF30); } GAME static void fakeInventory(void* s) { ++opened; field<std::uint8_t>(s, 0x1324) = 2; }

// cursor and chat suggestions
struct FakeSuggestion { std::string label, text, description; int at, length; std::uint64_t one, two, zero; };
static volatile int grabs = 0, hides = 0, shows = 0, suggests = 0, completes = 0, layouts = 0; static std::vector<FakeSuggestion> suggested; static VTable vLayout; static void* layoutObject[2]; static Blob itemsObject;
__declspec(noinline) static void fakeGrab(void*, std::uint64_t, std::uint64_t) { grabs = grabs + 1; if (grabs == 123456) std::puts("grab"); }
__declspec(noinline) static void fakeHide(void*) { hides = hides + 1; if (hides == 123456) std::puts("hide"); }
__declspec(noinline) static void fakeShow(void*) { shows = shows + 1; if (shows == 123456) std::puts("show"); }
__declspec(noinline) static void fakeSuggest(void*, void*, std::string*) { suggests = suggests + 1; if (suggests == 123456) std::puts("suggest"); }
__declspec(noinline) static void fakeComplete(void*, void*, std::string*, int) { completes = completes + 1; if (completes == 123456) std::puts("complete"); }
static void* fakeItems(void*) { return itemsObject; }
static void** fakeLayout(void*, void** out, void** weak) { _InterlockedDecrement(reinterpret_cast<long*>(static_cast<std::byte*>(weak[1]) + 12)); *out = layoutObject; return out; }
static void fakeShowList(void*, std::vector<FakeSuggestion>* list, void*, void* where, bool, bool) { suggested = *list; if (where != &itemsObject) suggested.clear(); }
static int fakeInput(void*) { return 1; }
// functions whose result or arguments are changed by a module
static volatile int plain = 0; static int lastTime = 0; static float lastRain = 0; static Vec2 lastTurn{}; static std::byte* lastGlint = nullptr;
__declspec(noinline) static float gameFov(void*, float a, int) { plain = plain + 1; return a; }
__declspec(noinline) static int gamePerspective(void*) { plain = plain + 1; return plain < 0 ? 5 : 0; }
__declspec(noinline) static Color* gameSky(void*, Color* c, void*, float) { plain = plain + 1; *c = {0.1f, 0.2f, 0.3f, 1}; return c; }
__declspec(noinline) static float gameTime(void*, int t, float a) { plain = plain + 1; lastTime = t; return static_cast<float>(t) + a; }
__declspec(noinline) static void gameParticle(void*, void*, void*, std::uint64_t) { plain = plain + 1; if (plain == 123456) std::puts("particle"); }
__declspec(noinline) static void gameScale(void* g, std::uint64_t, std::uint64_t, std::uint64_t) { plain = plain + 1; field<float>(g, 0x5C) = 3; }
__declspec(noinline) static void gameRain(void* r, void*) { plain = plain + 1; lastRain = field<float>(field<void*>(r, 0x958), 0x2AA0); }
__declspec(noinline) static void gameTurn(void*, Vec2* v) { plain = plain + 1; lastTurn = *v; }
__declspec(noinline) static std::uint8_t* gameLight(void*, std::uint8_t* out, const BlockPos*) { plain = plain + 1; out[0] = 7; out[1] = 2; return out; }
__declspec(noinline) static void gameFog(void* r) { plain = plain + 1; field<float>(r, 0x43C) = 50; }
__declspec(noinline) static Color* gameOverlay(void* c, void*, void*) { plain = plain + 1; return static_cast<Color*>(c); }
__declspec(noinline) static void gameAnimate(void*, void*, void*) { plain = plain + 1; if (plain == 123456) std::puts("animate"); }
__declspec(noinline) static void gameCamera(void* c, void*, void*) { plain = plain + 1; std::memcpy(static_cast<std::byte*>(c) + 0x100, static_cast<std::byte*>(c) + 0x30, 16); }
__declspec(noinline) static void gameGlint(void*, void*, void*, void*, void* g, std::uint64_t, std::uint64_t, std::uint64_t, std::uint64_t, std::uint64_t, std::uint64_t, std::uint64_t j) { plain = plain + 1; lastGlint = j == 12 ? static_cast<std::byte*>(g) : nullptr; }
static float cloudY = 0; static Color cloudColour{};
__declspec(noinline) static void gameClouds(void* c) { plain = plain + 1; cloudY = gameMatrix[13]; cloudColour = field<Color>(field<void*>(c, 0x18), 0xA8); }
__declspec(noinline) static void* gameDropped(void*, void*, void**) { plain = plain + 1; return nullptr; }
// second group of module hooks
static float handSeen[16]{}; static Color tagText{}, tagBack{}; static float tagOffset = 0; static std::string widthOf, drawnText; static std::uint64_t drawnShadow = 0; static int shownControls = 0, passed = 0, sounds = 0; static std::string lastMessage;
struct FakeText { const char* data; std::uint64_t size; };
__declspec(noinline) static void gameHand(void*, void*, void*, std::uint64_t) { plain = plain + 1; std::memcpy(handSeen, gameMatrix, 64); }
__declspec(noinline) static void gameTag(void*, void*, void* tag, void*, void*) { plain = plain + 1; tagBack = field<Color>(tag, 0x30); tagText = field<Color>(tag, 0x40); tagOffset = field<float>(tag, 0x54); }
__declspec(noinline) static void gameTnt(void*) { plain = plain + 1; if (plain == 123456) std::puts("tnt"); }
__declspec(noinline) static std::uint64_t gameWidth(void*, FakeText* t, std::uint32_t, bool) { plain = plain + 1; widthOf.assign(t->data, t->size); return t->size; }
__declspec(noinline) static void gameText(void*, void*, FakeText* t, float x, float y, void*, std::uint64_t, std::uint64_t, std::uint64_t, void*, std::uint64_t, std::uint64_t shadow, float z, void*, void*, std::uint64_t, std::uint64_t, void*, std::uint64_t last) {
    plain = plain + 1; drawnText.assign(t->data, t->size); drawnShadow = shadow; if (x != 1 || y != 2 || z != 3 || last != 9) drawnText = "wrong arguments"; }
struct FakePad { int type, id, state; float x, y; }; static FakePad padEvent{};
__declspec(noinline) static FakePad* gamePad(void*, FakePad* out) { plain = plain + 1; *out = padEvent; return out; }
__declspec(noinline) static void gameTextControl(void*, void*) { ++shownControls; } __declspec(noinline) static void gameImageControl(void*, void*) { shownControls += 1 + (plain == 123456); }
__declspec(noinline) static void gameHistory(void*, void*, void*, void*) { ++passed; } __declspec(noinline) static void gameClimb(void*, void*, void*, void*) { passed += 1 + (plain == 123456); } __declspec(noinline) static void gameFly(void*, void*, void*, void*, std::uint64_t, std::uint64_t, std::uint64_t, std::uint64_t) { passed += 1 + (plain == 1234567); }
__declspec(noinline) static void gameMessage(void*, void* m) { plain = plain + 1; lastMessage = field<std::string>(m, 0x90); }
__declspec(noinline) static void gameActors(void* l, void*) { plain = plain + 1; passed = static_cast<int>((field<std::byte*>(l, 0x18) - field<std::byte*>(l, 0x10)) / 0x18); }
__declspec(noinline) static std::uint64_t gameOutline(void*, void*, std::uint64_t, std::uint64_t) { plain = plain + 1; return plain > 0; }
__declspec(noinline) static void gameCrosshair(void*, void*, void*, void*, std::uint32_t, void*) { plain = plain + 1; if (plain == 123456) std::puts("crosshair"); }
__declspec(noinline) static void gameSound(void*, std::uint64_t, int, const Vec3*, std::uint64_t, void*, std::uint64_t) { ++sounds; }
int main(int argc, char** argv) {
    const std::filesystem::path here = argc > 1 ? argv[1] : "."; std::filesystem::create_directories(here / "Configs");
    static Blob client, a20, a40, mc, instance, player, gui, level, dim, options, optList, uiCtx, screen, tess, light, repo, fontObj, matGroup, sender, view, tree, root, packet, target, levelObj;
    static VTable vClient, vLevel, vMat, vFont, vUi, vSender, vPacket; static std::uint8_t page[4096]; code = page; DWORD old; VirtualProtect(page, sizeof page, PAGE_EXECUTE_READWRITE, &old);
    // client -> game -> instance
    static void* holder[2] = {nullptr, client}; static void* g = holder;
    put<void*>(client, 0x20, a20); put<void*>(a20, 0x48, mc); put<void*>(client, 0x40, a40); put<void*>(a40, 0xC8, GetDesktopWindow());
    struct Two { void* pad; void* value; };
    static std::map<std::uint8_t, Two> clients{{std::uint8_t(0), {nullptr, instance}}}; std::memcpy(mc.b + 0x970, &clients, 16);
    put<bool>(mc, 0x1E8, true); vClient.f[0xF8 / 8] = getPlayer; put<void*>(instance, 0, vClient.f);
    put<void*>(instance, 0x650, gui); for (auto [o, v] : {std::pair{0x48, 1920.f}, {0x50, 640.f}, {0x54, 360.f}, {0x5C, 3.f}, {0x60, 1 / 3.f}}) put(gui, o, v);
    // player
    static float pos[6] = {10, 70, -5, 9.9f, 70, -5}, rot[2] = {12, 90}; static short death = 0; player_ = player;
    put<void*>(player, 0x218, pos); put<void*>(player, 0x228, rot); put<void*>(player, 0x418, &death); put<void*>(player, 0x1C8, dim); put<void*>(player, 0x1D8, level); put<short>(player, 0x19C, 4); put<std::uint16_t>(dim, 0x1A0, 1);
    vLevel.f[0x420 / 8] = levelTime; put<void*>(level, 0, vLevel.f);
    // components: a registry with two types
    static Blob reg, poolMode, poolFlags; const std::uint32_t entity = 5 | (3u << 18); put<void*>(player, 0x10, reg); put<std::uint32_t>(player, 0x18, entity);
    static std::vector<std::int64_t> buckets(8, -1); static Blob dense; put<void*>(reg, 0x48, buckets.data()); put<void*>(reg, 0x50, buckets.data() + 8); put<void*>(reg, 0x68, dense);
    static std::vector<std::uint32_t> sparse(2048, 0xFFFFFFFF); sparse[5] = 2 | (3u << 18); static std::uint32_t* pages[1] = {sparse.data()};
    static int modes[128]{}; modes[2] = 1; static Blob flags; put<std::uint16_t>(flags.b + 200, 0x10, 0x100); static void *mp[1] = {modes}, *fp[1] = {flags};
    const auto addPool = [&](int i, std::uint32_t type, Blob& p, void** packed) {
        put<std::int64_t>(dense.b + 0x20 * i, 0, buckets[type & 7]); buckets[type & 7] = i; put<std::uint32_t>(dense.b + 0x20 * i, 8, type); put<void*>(dense.b + 0x20 * i, 0x10, p);
        put<void*>(p, 8, pages); put<void*>(p, 0x10, pages + 1); put<void*>(p, 0x50, packed);
    };
    addPool(0, 0x88D3EDDF, poolMode, mp); addPool(1, 0x018B1887, poolFlags, fp);
    // an entity: pointer, position, category, "player" tag, health; and a stack in hand
    static Blob actors, places, kinds, isPlayer, attributes, box, attr, name, supplies, bag, shared, itemObj; static VTable vBag; static void* self[128]{}; self[2] = player; static Vec3 spots[128]{}; spots[2] = {3, 65, 4}; static int kind[128]{}; kind[2] = 0x101; static Blob lists;
    static void *ap[1] = {self}, *pp[1] = {spots}, *kp[1] = {kind}, *lp[1] = {lists};
    addPool(2, 0x85B93800, actors, ap); addPool(3, 0xE53C7221, places, pp); addPool(4, 0x4F6BA419, kinds, kp); addPool(5, 0xF95D258F, isPlayer, nullptr); addPool(6, 0xFD3B0613, attributes, lp);
    static std::uint32_t ids[1] = {entity}; put<void*>(actors, 0x20, ids); put<void*>(actors, 0x28, ids + 1); put<void*>(player, 0x220, box); put<Vec2>(box, 0x18, {0.6f, 1.8f});
    new (name.b + 0x10) std::string("minecraft:health"); put<void*>(attr, 8, name); put<float>(attr, 0x7C, 20); put<void*>(lists.b + 2 * 0x50, 0x18, attr); put<void*>(lists.b + 2 * 0x50, 0x20, attr.b + 0x88);
    static void* itemData = nullptr; vBag.f[7] = reinterpret_cast<void*>(+[](void*, int i) -> void* { static Blob stacks[64]; Blob& stack = stacks[i & 63]; put<void*>(stack, 8, i == 0 ? shared.b : nullptr); put<std::uint8_t>(stack, 0x22, 64); put<void*>(stack, 0x10, itemData); return stack; });
    put<void*>(player, 0x5B8, supplies); put<void*>(supplies, 0xB8, bag); put<void*>(bag, 0, vBag.f); put<void*>(shared, 0, itemObj); new (itemObj.b + 0xD8) std::string("arrow");
    // world: stone everywhere, one chunk loaded at (0, 0)
    static Blob region, hands, effects, effect, chosen; static void *rp[1] = {region}, *hp[1] = {hands}, *ep[1] = {effects}, *cp[1] = {chosen}; static Blob poolRegion, poolHands, poolEffects, poolId;
    addPool(7, 0xA2E26A5A, poolRegion, rp); addPool(8, 0xB06141A9, poolHands, hp); addPool(9, 0xE6A1B550, poolEffects, ep); addPool(10, 0x18F957AF, poolId, cp); put<std::int64_t>(chosen.b + 2 * 8, 0, 4242);
    put<void*>(region.b + 2 * 16, 0, wRegion); put<void*>(hands.b + 2 * 16, 0, bag); put<void*>(hands.b + 2 * 16, 8, bag); put<void*>(effects.b + 2 * 0x18, 0, effect); put<void*>(effects.b + 2 * 0x18, 8, effect.b + 0x90); put<int>(effect, 0, 1); put<int>(effect, 4, 200); put<int>(effect, 0x20, 2);
    vRegion.f[2] = vRegion.f[5] = blockAt; vRegion.f[0x148 / 8] = chunkAt; put<void*>(wRegion, 0, vRegion.f); put<void*>(wRegion, 0x28, wSource);
    static void* ends[2] = {wNode, wNode}; put<void*>(wSource, 0x78, wSource); put<void*>(wSource, 0x88, ends); put<int>(wNode, 0x10, 0); put<int>(wNode, 0x14, 0); put<void*>(wNode, 0x18, wChunk);
    put<std::uint8_t>(wChunk, 0xF0, 0x0B); put<bool>(wChunk, 0x10D1, true); put<int>(wChunk, 0xF4, 2); static std::byte sections[24 * 0x68]{}; put<void*>(wChunk, 0x140, sections); put<void*>(wChunk, 0x148, sections + sizeof sections);
    std::memset(light, 15, sizeof light); std::memset(lamp, 3, sizeof lamp); put<int>(sections + 0x68, 0x18, 3); for (int i = 0; i < 24; ++i) { put<void*>(sections + i * 0x68, 8, light); put<void*>(sections + i * 0x68, 0x10, lamp); }
    vType.f[8] = outline; vType.f[0x90 / 8] = solidTop; put<void*>(wType, 0, vType.f); new (wType.b + 0x98) std::string("stone"); new (wType.b + 0xE8) std::string("minecraft:stone"); put<std::uint16_t>(wType, 0x17E, 1); put<void*>(wType, 0x240, wBlock);
    put<void*>(wBlock, 0x68, wType); put<std::uint8_t>(wBlock, 0xA4, 9); put<short>(dim, 0xC8, -64); put<short>(dim, 0xCA, 320); put<void*>(level, 0x1E8, wHit); put<int>(wHit, 0x18, 0); put<std::uint8_t>(wHit, 0x1C, 1); put<BlockPos>(wHit, 0x20, {3, 64, 4});
    vItem.f[0x120 / 8] = maxDamage; put<void*>(itemObj, 0, vItem.f); put<void*>(itemObj, 0x178, wType); put<void*>(wShared, 0, itemObj); vStack.f[0] = freeStack; vStack.f[3] = reinitStack;
    static Root data; { game::Tag& d = data.map["Damage"]; d.type = game::TagInt; field<int>(d.data, 8) = 7; data.map["ench"].type = game::TagList; } itemData = &data;
    // tooltip: a box holding an item in slot 5
    static Root boxed, inner; static std::vector<void*> inside{&inner}; { game::Tag& i = boxed.map["Items"]; i.type = game::TagList; std::memcpy(i.data + 8, &inside, 24); auto set = [](const char* k, game::TagType ty, auto v) { game::Tag& x = inner.map[k]; x.type = ty; new (x.data + 8) auto(v); };
        set("Slot", game::TagByte, std::uint8_t(5)); set("Count", game::TagByte, std::uint8_t(12)); set("Damage", game::TagShort, short(0)); set("Name", game::TagString, std::string("minecraft:dirt")); }
    put<void*>(hoverStack, 8, wShared); put<void*>(hoverStack, 0x10, &boxed); put<int>(wManager, 0x1098 + 0x20, 4);
    // rendu: textures, matrices, atlas
    static std::map<std::string, int> empty; std::memcpy(wGroup.b + 0x1A8, &empty, 16); new (&empty) std::map<std::string, int>; vGroup.f[1] = loadTexture; put<void*>(wGroup, 0x18, vGroup.f); put<void*>(mc, 0x6B0, wGroup);
    vControl.f[0] = freeObject; vControl.f[1] = freeControl; put<void*>(wTexture, 8, &texRefs[3]); put<void*>(wTexture, 0x10, texRefs); put<void*>(wAtlas, 8, &texRefs[3]); put<void*>(wAtlas, 0x10, texRefs);
    static void* matrices[8] = {gameMatrix}; put<void*>(instance, 0x3A8, matrices); put<std::uint64_t>(instance, 0x3B0, 8); put<std::uint64_t>(instance, 0x3C0, 1); wTess = reinterpret_cast<game::Tessellator*>(tess.b);
    put<void*>(instance, 0x1C0, wLevelRenderer); put<void*>(wLevelRenderer, 0x1C0, wAtlas); put<void*>(wLevelRenderer, 0x390, wBlockRenderer); vPacketOf.f[1] = idOf; receivers(std::make_integer_sequence<int, 0x66>{});
    static void* regionOfDim[5] = {nullptr, nullptr, nullptr, wCoordinator, nullptr}; static void* headDim[2] = {regionOfDim, regionOfDim}; regionOfDim[0] = headDim; reinterpret_cast<short&>(regionOfDim[2]) = 1; put<void*>(wLevelRenderer, 0x30, headDim);
    struct Key { int x, y, z; bool operator==(const Key&) const = default; }; struct H { std::size_t operator()(const Key&) const { return 0; } }; struct V { int a, b; };
    static std::unordered_map<Key, int, H> known{{{1, 2, 3}, 0}, {{4, 5, 6}, 0}}; std::memcpy(wCoordinator.b + 0x18, &known, sizeof known); static std::unordered_map<Key, V, H> waiting; std::memcpy(wCoordinator.b + 0x88, &waiting, sizeof waiting);
    for (int i = 0; i < 4; ++i) put<float>(instance, 0x420 + 20 * i, 1); put<float>(instance, 0x420 + 4 * 11, -5.0f); put<void*>(instance, 0x1A8, wCameraHolder); put<void*>(wCameraHolder, 0x1440, wCamera); put<float>(wCamera, 0x408, 1); put<float>(wCamera, 0x408 + 20, 1);
    child(root, wScreenChild, "sidebar", {10, 20}); put<Vec2>(wScreenChild, 0x10, {10, 20}); child(wScreenChild, wScreenText, "texte", {3, 4});
    // rendu
    static std::shared_ptr<int> keep = std::make_shared<int>(1); std::weak_ptr<int> weak = keep; std::memcpy(tess.b + 0x2B0, &weak, 16); put<int>(tess, 0x29C, -1); new (&weak) std::weak_ptr<int>;
    put<void*>(uiCtx, 0, vUi.f); vUi.f[5] = drawText; vUi.f[6] = flushText; put<void*>(uiCtx, 0x10, screen); put<void*>(screen, 0xB8, tess); static float tint[8]; put<void*>(screen, 0x30, tint);
    vMat.f[1] = getMaterial; put<void*>(matGroup, 0, vMat.f);
    vFont.f[4] = draw3D; vFont.f[6] = fontWidth; vFont.f[7] = fontLine; vFont.f[9] = fontPixel; vFont.f[15] = fontType; put<void*>(fontObj, 0, vFont.f);
    static std::vector<std::pair<void*, void*>> fonts{{fontObj, nullptr}}; put<void*>(mc, 0x730, repo); std::memcpy(repo.b + 0x40, &fonts, 24); static void* list[2]; list[0] = list[1] = list; put<void*>(repo, 0x60, list);
    // screen, packet, mouse
    put<void*>(view, 0x50, tree); put<void*>(tree, 8, root); new (root.b + 0x20) std::string("hud_screen");
    vSender.f[4] = fakeSend; put<void*>(sender, 0, vSender.f); put<void*>(instance, 0x1D0, sender); vPacket.f[1] = packetId; put<void*>(packet, 0, vPacket.f);
    static Blob mouse; static Click events[8]{}; put<Click*>(mouse, 0x18, events); put<Click*>(mouse, 0x20, events);

    for (const auto& s : memory::signatures) game::assume(s.key, 0);
    const auto byG = [](std::uint32_t r, std::uintptr_t at) { game::assume(getters.at(r), at); };
    byG(0x50A110, emit({0x4C, 0x89, 0x3D}, &g, 7)); byG(0x1661F0, emit({0x8B, 0x05}, &mouse, 6)); byG(0x140460, emit({0xE8}, reinterpret_cast<void*>(fakeRenderMesh), 5)); byG(0x13F610, emit({0x48, 0x8D, 0x0D}, &matGroup, 7));
    game::assume(0x7c75240708be781aull, emit({0xE8}, reinterpret_cast<void*>(fakeHud), 5)); game::assume(0x5ed9e49b66a8e6abull, reinterpret_cast<std::uintptr_t>(fakeTick)); game::assume(0x4257352f2ea355c2ull, reinterpret_cast<std::uintptr_t>(fakeWindow));
    game::assume(0xe45346fd3a56e8eull, reinterpret_cast<std::uintptr_t>(fakeMouse)); game::assume(0x33d3a40a35990bfcull, emit({0xE8}, reinterpret_cast<void*>(fakeLevel), 5)); game::assume(0x5c6905809e83f18aull, reinterpret_cast<std::uintptr_t>(fakeAttack)); game::assume(0x1b6ce029daa0a061ull, emit({0xE8}, reinterpret_cast<void*>(fakeChat), 5));

    byG(0x16A9F0, emit({0x48, 0x8D, 0x05}, vStack.f, 7)); byG(0x16AC80, emit({0xE8}, reinterpret_cast<void*>(fakeLoadStack), 5)); byG(0x13E9B0, emit({0x48, 0x8D, 0x0D}, vControl.f, 7)); byG(0x141C90, reinterpret_cast<std::uintptr_t>(fakeUpload)); byG(0x122BA0, reinterpret_cast<std::uintptr_t>(fakeContext)); byG(0x169C00, emit({0xE8}, reinterpret_cast<void*>(fakeItemRender), 5));
    byG(0x1974C0, emit({0xE8}, reinterpret_cast<void*>(fakeBlockRender), 5)); byG(0x1638C0, emit({0xE8}, reinterpret_cast<void*>(fakeMap), 5)); byG(0x162B80, reinterpret_cast<std::uintptr_t>(fakeVolume)); byG(0x12C640, reinterpret_cast<std::uintptr_t>(fakeCreate));
    byG(0x15D590, emit({0xE8}, reinterpret_cast<void*>(fakeSlotItem), 5)); byG(0x16A840, reinterpret_cast<std::uintptr_t>(fakeLabel)); game::assume(0x84a236e6d7e916b5ull, emit({0xE8}, reinterpret_cast<void*>(fakeTooltip), 5));
    put<int>(gui, 0x2A8 + 4 * 11, 1);
    moreWorld(mc); byG(0x166040, emit({0x48, 0x8D, 0x05}, effectTable, 7)); byG(0x196AB0, reinterpret_cast<std::uintptr_t>(fakeBiome));
    static VTable vMouse; vMouse.f[0x438 / 8] = vMouse.f[0x440 / 8] = reinterpret_cast<void*>(+[](void*) { ++mouseCalls; }); put<void*>(wCameraHolder, 0, vMouse.f);
    static void* hurtTable[32]{}; hurtTable[24] = reinterpret_cast<void*>(fakeHurt); game::assume(0xe05abdc3e4e43a32ull, emit({0x48, 0x8D, 0x05}, hurtTable, 7));
    game::assume(0xbe5eb2933fe9c4f3ull, reinterpret_cast<std::uintptr_t>(fakeUnfocus)); game::assume(0xe379735505c6cbc2ull, reinterpret_cast<std::uintptr_t>(fakeInventory));
    { std::ofstream(here / "Configs" / "default.conf") << "{\"from\": \"OderSo\", \"prefix\": \".\", \"inconnu\": 7}"; }
    static VTable vGame, vWindow; vGame.f[0x438 / 8] = reinterpret_cast<void*>(fakeGrab); vGame.f[0x440 / 8] = vMouse.f[0x440 / 8]; put<void*>(mc, 0, vGame.f);
    static Blob cursorWindow; vWindow.f[0x1A0 / 8] = reinterpret_cast<void*>(fakeHide); vWindow.f[0x1A8 / 8] = reinterpret_cast<void*>(fakeShow); put<void*>(cursorWindow, 0, vWindow.f); put<void*>(client, 0x78, cursorWindow); put<bool>(cursorWindow, 0x4B9, true);
    vLayout.f[0] = reinterpret_cast<void*>(+[](void* self, int) -> void* { layouts = layouts + 1; return self; }); layoutObject[0] = vLayout.f; put<void*>(itemsObject, 0x10, &itemsObject);
    game::assume(0x7901E641CEE601ACull, emit({0xE8}, reinterpret_cast<void*>(fakeSuggest), 5)); game::assume(0x22875AA578447A48ull, reinterpret_cast<std::uintptr_t>(fakeComplete));
    byG(0x165C50, emit({0xE8}, reinterpret_cast<void*>(fakeItems), 5)); byG(0x1697B0, emit({0xE8}, reinterpret_cast<void*>(fakeLayout), 5)); byG(0x169500, emit({0xE8}, reinterpret_cast<void*>(fakeShowList), 5)); byG(0x168B00, emit({0xE8}, reinterpret_cast<void*>(fakeInput), 5));
    const auto direct = [](std::uint64_t key, auto* f) { game::assume(key, reinterpret_cast<std::uintptr_t>(f)); }; const auto called = [](std::uint64_t key, auto* f) { game::assume(key, emit({0xE8}, reinterpret_cast<void*>(f), 5)); };
    direct(0x3C38E4ABBE76A180ull, gameFov); direct(0x1F2FB7B90EE5CF9Bull, gamePerspective); direct(0x035FFA5F2552D2E2ull, gameSky); direct(0x598DA32251571955ull, gameTime); direct(0x8797F118484F3B0Dull, gameParticle); direct(0x7E871C1D72531520ull, gameScale);
    direct(0x3C9FC37A52FCA13Eull, gameHand); called(0x2C40135A1B6A2D79ull, gameTag); direct(0x2DBBEF0CCA74A554ull, gameTnt); direct(0xE500FD6437167C76ull, gameWidth); direct(0x56C04B774ECF1AB8ull, gameText); direct(0x136521CD46CE0110ull, gamePad);
    direct(0xC1FB5DF4BE9777F5ull, gameTextControl); called(0x7D74C3881BF2243Full, gameImageControl); direct(0xC25A6A71B3C6E3FFull, gameHistory); direct(0xEAB3956110826097ull, gameClimb); direct(0xC0916D121ED793FBull, gameFly); called(0xDF60E0B8FF30BE66ull, gameMessage);
    called(0x6FEDF020FFC0381Cull, gameActors); called(0x768FCDED18D89E92ull, gameOutline); direct(0x215CA57ECFD6FCB7ull, gameCrosshair);
    static void* levelTable[0x600 / 8]{}; levelTable[0x5D8 / 8] = reinterpret_cast<void*>(gameSound); game::assume(0x69C93537F129E0D9ull, emit({0x48, 0x8D, 0x05}, levelTable, 7));
    direct(0xA6A33B7D5B35BB8Full, gameClouds); direct(0x3C310FE527462A85ull, gameDropped);
    called(0xB619738190B110B3ull, gameRain); direct(0xEE48D87779A4B07Eull, gameTurn); direct(0x8A933A16875EE602ull, gameLight); direct(0x1BF5EE3B81072330ull, gameFog); called(0xE8D65C16AE9F41DCull, gameOverlay); direct(0x83AD655A022E72BFull, gameAnimate); direct(0x7F0506F8175CBC64ull, gameCamera); direct(0x90DBEA194A8C538Eull, gameGlint);
    const auto log = here / "fake_game.log"; std::filesystem::remove(log); std::thread t([&] { game::attach(log, here); });
    void (*volatile hud)(void*, void*) = fakeHud; void (*volatile tick)(void*) = fakeTick; auto* volatile window = fakeWindow; void (*volatile mouseFn)(void*) = fakeMouse; auto* volatile levelFn = fakeLevel; auto* volatile attack = fakeAttack; auto* volatile chat = fakeChat;
    const auto send = [&] { (*reinterpret_cast<void (***)(void*, void*)>(static_cast<void*>(sender)))[4](sender, packet); };
    const auto logged = [&](const char* w) { std::ifstream f(log); std::stringstream s; s << f.rdbuf(); return s.str().find(w) != std::string::npos; };
    for (int i = 0; i < 300 && !logged("to remove"); ++i) Sleep(20);
    check(hook::count() == 61, "61 hooks installed (including 12 kinds of received packets)"); std::printf("       %zu hooks\n", static_cast<std::size_t>(hook::count())); check(ModuleManager::instance != nullptr, "modules created");
    if (!ModuleManager::instance) { t.detach(); return 1; }
    auto* fly = &sdk::backend();
    static Blob upView[2], upTree[2], upRoot[2]; const char* const upName[] = {"toast_screen", "debug_screen"};   // layers drawn after the HUD
    for (int i = 0; i < 2; ++i) { put<void*>(upView[i], 0x50, upTree[i]); put<void*>(upTree[i], 8, upRoot[i]); new (upRoot[i].b + 0x20) std::string(upName[i]); }
    const auto frame = [&] { hud(view, uiCtx); hud(upView[0], uiCtx); hud(upView[1], uiCtx); hud(upView[0], uiCtx); };
    frame(); check(huds == 1, "the original function is called back"); { bool hello = false, notice = false; for (auto& s : texts) { hello |= s == "§l" "Notification§r\nsrc code on zvqf github"; notice |= s.find("Press L ingame to open the mod menu") != std::string::npos; } check(hello && notice, "welcome messages shown"); }
    check(fly->playerPosition.x == 10 && fly->playerPosition.y == 70 && fly->hurtTime == 4 && fly->dimension == 1 && fly->levelTime == 1234, "player reading"); check(std::abs(fly->playerSpeed - 2.0f) < 0.01f, "speed");
    check(fly->gameMode == 1 && fly->creative && fly->moveFlags == 0x100, "entity components"); tick(mc); check(fly->mainHand && fly->mainHand->name == "arrow" && fly->mainHand->count == 64 && fly->inventory.size() == 36, "inventory items"); check(sdk::getAttribute("minecraft:health", 0) == 20, "health");
    check(fly->gui.width == 640 && fly->gui.scale == 3, "interface size");
    for (const auto& m : ModuleManager::instance->modules) m->enabled = false;
    {   // cursor: free while the menu is open; the game's window functions are replaced
        auto* volatile grab = fakeGrab; auto* volatile hide = fakeHide; auto* volatile show = fakeShow; auto* menu = ModuleManager::instance->find("ClickGui");
        menu->enabled = true; grab(mc, 0, 0); const int open = grabs; menu->enabled = false; grab(mc, 0, 0); check(open == 0 && grabs == 1, "the game does not take the mouse back while the menu is open");
        hide(cursorWindow); const bool hidden = field<bool>(cursorWindow, 0x398); show(cursorWindow); check(hidden && !field<bool>(cursorWindow, 0x398) && hides == 0 && shows == 0, "cursor hidden then given back");
    }
    {   // "." in the chat
        auto* volatile suggest = fakeSuggest; auto* volatile complete = fakeComplete; static Blob list, control, chatBox; static std::byte old[2 * 0xA0]; for (int i = 0; i < 2; ++i) new (old + i * 0xA0) std::string("ancienne suggestion assez longue");
        put<std::byte*>(list, 0x50, old); put<std::byte*>(list, 0x58, old + sizeof old); put<int>(control, 8, 1000); put<int>(control, 12, 1000);
        const auto type = [&](std::string t) { void* weak[2] = {&control, &control}; put<int>(control, 12, field<int>(control, 12) + 1); suggested.clear(); suggest(list, weak, &t); };
        type("bonjour"); check(suggests == 1 && suggested.empty(), "normal text: the game decides"); put<int>(control, 12, 1000);
        type("."); const std::size_t all = suggested.size(); std::printf("       %zu suggestions for the dot\n", all); check(suggests == 1 && all >= CommandManager::instance->commands.size() && layouts == 1 && field<std::byte*>(list, 0x58) == old, "the dot lists every command");
        check(field<int>(control, 12) == 1000, "weak references given back");
        const std::string name = CommandManager::instance->commands.front()->name; type("." + name.substr(0, 2)); check(!suggested.empty() && suggested.size() < all && suggested[0].text.starts_with(name.substr(0, 2)) && suggested[0].length == 2, "the list shrinks while typing");
        type(".inexistante x"); check(suggested.empty() && suggests == 1, "unknown command: empty list");
        void* weak[2] = {&control, &control}; std::string t = "salut"; complete(list, weak, &t, 0); check(completes == 1 && t == "salut", "Tab on a normal text");
    }
    {   // modules that change a value computed by the game
        const auto on = [](const char* n, bool v) { ModuleManager::instance->find(n)->enabled = v; };
        const auto mod = [](const char* n) { return static_cast<void*>(ModuleManager::instance->find(n)); };
        auto* volatile fov = gameFov; auto* volatile view3 = gamePerspective; auto* volatile sky = gameSky; auto* volatile time = gameTime; auto* volatile particle = gameParticle; auto* volatile scale = gameScale; auto* volatile rain = gameRain;
        auto* volatile turn = gameTurn; auto* volatile light = gameLight; auto* volatile fog = gameFog; auto* volatile overlay = gameOverlay; auto* volatile animate = gameAnimate; auto* volatile camera = gameCamera; auto* volatile glint = gameGlint;
        check(fov(nullptr, 70, 1) == 70, "FOV normal"); on("Zoom", true); field<float>(mod("Zoom"), 0xB0) = 0.25f; check(fov(nullptr, 80, 1) == 20, "Zoom divides the FOV"); on("Zoom", false);
        check(view3(nullptr) == 0, "usual view"); on("Freelook", true); field<int>(mod("Freelook"), 0xB0) = 0; const int first = view3(nullptr); field<int>(mod("Freelook"), 0xB0) = 1; check(first == 1 && view3(nullptr) == 2, "Freelook changes the view"); on("Freelook", false);
        Color c; sky(nullptr, &c, nullptr, 0); const bool usual = c.r == 0.1f; on("NightMode", true); check(sky(nullptr, &c, nullptr, 0) == &c && usual && c.b == 0.2f && c.r == 0, "NightMode: sky color"); on("NightMode", false);
        levelFn(level, screen, nullptr); levels = 0; on("TimeChanger", true); field<bool>(mod("TimeChanger"), 0x81) = false;
        time(nullptr, 555, 0); std::printf("       time shown %d\n", lastTime); check(lastTime != 555, "TimeChanger replaces the time"); on("TimeChanger", false); time(nullptr, 555, 0); check(lastTime == 555, "usual time");
        static Blob info, gui2, renderer, world, cam, context; put<std::uint8_t>(info, 0x38, 4); int n = plain; particle(nullptr, nullptr, info, 0); const int one = plain - n; on("ParticleMultiplier", true); field<int>(mod("ParticleMultiplier"), 0x80) = 3; n = plain; particle(nullptr, nullptr, info, 0); check(one == 1 && plain - n == 3, "particles multiplied"); on("ParticleMultiplier", false);
        put<Vec2>(gui2, 0x48, {1920, 1080}); on("GuiScaleChanger", true); scale(gui2, 0, 0, 0); const float s = field<float>(gui2, 0x5C); check(s > 0 && std::abs(field<Vec2>(gui2, 0x50).x - 1920 / s) < 0.01f && std::abs(field<float>(gui2, 0x60) - 1 / s) < 0.001f, "interface scale"); on("GuiScaleChanger", false);
        put<void*>(renderer, 0x958, world); put<float>(world, 0x2AA0, 0.5f); rain(renderer, nullptr); const float usualRain = lastRain; on("WeatherChanger", true); field<int>(mod("WeatherChanger"), 0x98) = 1; rain(renderer, nullptr); check(usualRain == 0.5f && lastRain == 1 && field<float>(world, 0x2AA0) == 0.5f, "rain forced then given back"); on("WeatherChanger", false);
        Vec2 v{2, 3}; turn(nullptr, &v); check(lastTurn.x == 2 && lastTurn.y == 3, "rotation normale");
        std::uint8_t lit[4]{}; BlockPos where{10, 70, 5}; light(nullptr, lit, &where); check(lit[1] == 2, "normal light"); on("DynamicLighting", true); field<bool>(mod("DynamicLighting"), 0x8D) = true; field<std::uint8_t>(mod("DynamicLighting"), 0x8E) = 14; const auto feet = fly->playerPosition; where = {static_cast<int>(std::floor(feet.x)), static_cast<int>(std::floor(feet.y)), static_cast<int>(std::floor(feet.z))}; light(nullptr, lit, &where); std::printf("       light %d\n", lit[1]); check(lit[0] == 7 && lit[1] > 2 && lit[1] <= 15, "DynamicLighting gives light"); on("DynamicLighting", false);
        fog(renderer); const float usualFog = field<float>(renderer, 0x43C); on("NoRender", true); field<bool>(mod("NoRender"), 0xBC) = true; fog(renderer); check(usualFog == 50 && field<float>(renderer, 0x43C) == 1000, "NoRender : brouillard"); on("NoRender", false); field<bool>(mod("NoRender"), 0xBC) = false;
        put<void*>(context, 0x38, target); Color red{0, 0, 0, 0}; on("HurtColor", true); overlay(&red, nullptr, context); on("HurtColor", false); check(red.r == red.r, "HurtColor without error");
        n = plain; animate(nullptr, nullptr, nullptr); on("NoAnimTextures", true); field<bool>(mod("NoAnimTextures"), 0x80) = false; animate(nullptr, nullptr, nullptr); check(plain - n == 1, "NoAnimTextures bloque l'animation"); on("NoAnimTextures", false);
        const float q[4] = {-0.1f, 0.9f, 0.2f, 0.3f}; std::memcpy(cam.b + 0x30, q, 16); camera(cam, nullptr, nullptr); const bool untouched = std::memcmp(cam.b + 0x100, q, 16) == 0; on("Freelook", true); camera(cam, nullptr, nullptr); check(untouched && std::memcmp(cam.b + 0x100, q, 16) != 0 && std::memcmp(cam.b + 0x30, q, 16) == 0, "Freelook turns the camera then gives it back"); on("Freelook", false); fly->savedRotation.reset();
        auto* volatile clouds = gameClouds; auto* volatile dropped = gameDropped; static Blob cloud, tint; put<void*>(cloud, 0x18, tint); put<Color>(tint, 0xA8, {1, 1, 1, 1}); const float height = gameMatrix[13];
        clouds(cloud); const bool plainClouds = cloudColour.g == 1 && cloudY == height; on("CloudChanger", true); void* cc = mod("CloudChanger"); field<bool>(cc, 0x80) = false; field<bool>(cc, 0x98) = false; field<bool>(cc, 0x99) = field<bool>(cc, 0x9A) = true; field<Color>(cc, 0x84) = {1, 0.25f, 0, 1}; field<float>(cc, 0x9C) = 10;
        clouds(cloud); check(plainClouds && cloudColour.g == 0.25f && cloudY != height && gameMatrix[13] == height && field<Color>(tint, 0xA8).g == 1, "clouds changed then given back"); field<bool>(cc, 0x98) = true; n = plain; clouds(cloud); check(plain == n, "clouds hidden"); on("CloudChanger", false);
        on("NoRender", true); field<bool>(mod("NoRender"), 0xB3) = true; n = plain; dropped(nullptr, nullptr, nullptr); const bool gone = plain == n; field<bool>(mod("NoRender"), 0xB3) = false; dropped(nullptr, nullptr, nullptr); check(gone && plain == n + 1, "dropped items hidden"); on("NoRender", false);
        std::byte mark; glint(nullptr, nullptr, nullptr, nullptr, &mark, 1, 2, 3, 4, 5, 6, 12); const bool same = lastGlint == &mark; on("GlintColor", true); glint(nullptr, nullptr, nullptr, nullptr, &mark, 1, 2, 3, 4, 5, 6, 12); check(same && lastGlint == static_cast<std::byte*>(mod("GlintColor")) + 0x98, "GlintColor replaces the color"); on("GlintColor", false);
    }
    {   // second group
        const auto on = [](const char* n, bool v) { ModuleManager::instance->find(n)->enabled = v; }; const auto mod = [](const char* n) { return static_cast<void*>(ModuleManager::instance->find(n)); };
        auto* volatile hand = gameHand; auto* volatile tagFn = gameTag; auto* volatile tnt = gameTnt; auto* volatile width = gameWidth; auto* volatile text = gameText; auto* volatile pad = gamePad; auto* volatile textControl = gameTextControl; auto* volatile imageControl = gameImageControl;
        auto* volatile history = gameHistory; auto* volatile climb = gameClimb; auto* volatile fly2 = gameFly; auto* volatile message = gameMessage; auto* volatile actors = gameActors; auto* volatile outline = gameOutline; auto* volatile cross = gameCrosshair; auto* volatile sound = gameSound;
        auto& g = globals(); static Blob ctx, scr, tag; put<void*>(ctx, 0x28, scr); put<void*>(scr, 0x18, instance.b + 0x360); float before[16]; std::memcpy(before, gameMatrix, 64);
        on("ViewModel", true); void* vm = mod("ViewModel"); field<bool>(vm, 0x80) = false; field<bool>(vm, 0xC4) = field<bool>(vm, 0xC5) = true; field<bool>(vm, 0xC6) = false; field<Vec3>(vm, 0xC8) = {2, 3, 4}; field<Vec3>(vm, 0xD4) = {5, 0, 0};
        hand(nullptr, ctx, nullptr, 1); const bool scaled = std::abs(handSeen[0] - 2 * before[0]) < 1e-4f && std::abs(handSeen[12] - before[12] - 5 * before[0]) < 1e-4f; hand(nullptr, ctx, nullptr, 0); check(scaled && !std::memcmp(gameMatrix, before, 64) && !std::memcmp(handSeen, before, 64), "ViewModel: hand moved and scaled, matrix given back");
        field<bool>(vm, 0xC4) = field<bool>(vm, 0xC5) = false; field<bool>(vm, 0xC6) = true; field<Vec3>(vm, 0xE0) = {0, 0, 90}; hand(nullptr, ctx, nullptr, 1); check(std::abs(handSeen[0] - before[4]) < 1e-4f && std::abs(handSeen[4] + before[0]) < 1e-4f, "ViewModel: rotation"); on("ViewModel", false);
        void* nt = mod("Nametag"); field<bool>(nt, 0x83) = field<bool>(nt, 0x88) = field<bool>(nt, 0x9E) = true; field<bool>(nt, 0x9D) = false; field<float>(nt, 0x84) = 1.5f; field<Color>(nt, 0x8C) = {1, 0, 0, 1}; field<Color>(nt, 0xA0) = {0, 1, 0, 1};
        tagFn(nullptr, nullptr, tag, nullptr, nullptr); const bool usual = tagOffset == 0; on("Nametag", true); tagFn(nullptr, nullptr, tag, nullptr, nullptr); on("Nametag", false); check(usual && tagOffset == 1.5f && tagText.r == 1 && tagBack.g == 1, "Nametag: colors and offset");
        int n = plain; on("TNTTimer", true); tnt(player); on("TNTTimer", false); tnt(player); check(plain == n + 2, "TNTTimer without a fuse");
        void* oldOptions = field<void*>(instance, 0xE00); put<void*>(instance, 0xE00, options); new (options.b + 0x358) std::string("PlayerOne"); on("Nick", true); static_cast<Nick*>(ModuleManager::instance->find("Nick"))->nickname = "Bob"; const std::string line = "<PlayerOne> hello"; FakeText ft{line.data(), line.size()}; width(nullptr, &ft, 0, false);
        const bool changed = widthOf == "<§oBob§r> hello" && ft.data == line.data(); const std::string cut = "Playe..."; FakeText fc{cut.data(), cut.size()}; text(nullptr, nullptr, &fc, 1, 2, nullptr, 0, 0, 0, nullptr, 0, 0, 3, nullptr, nullptr, 0, 0, nullptr, 9); const std::string shortName = drawnText; on("Nick", false);
        text(nullptr, nullptr, &ft, 1, 2, nullptr, 0, 0, 0, nullptr, 0, 0, 3, nullptr, nullptr, 0, 0, nullptr, 9); check(changed && shortName == "Bob" && drawnText == line, "Nick: name replaced, also when it is cut"); put<void*>(instance, 0xE00, oldOptions);
        void* st = mod("StickSensitivity"); field<float>(st, 0x80) = field<float>(st, 0x84) = 0.2f; field<float>(st, 0x90) = 2; field<float>(st, 0x94) = 3; padEvent = {1, 0, 0, 0.1f, 0.5f}; FakePad out{}; on("StickSensitivity", true); FakePad* r = pad(nullptr, &out); check(r == &out && out.x == 0 && out.y == 1.5f, "StickSensitivity: dead zone and speed"); on("StickSensitivity", false);
        on("ClickGui", true); pad(nullptr, &out); check(out.state == 2 && out.y == 0, "the open menu blocks the sticks"); on("ClickGui", false);
        static Blob holder2, control, parent, count; new (control.b + 0x20) std::string("scoreboard_sidebar_score"); new (parent.b + 0x20) std::string("sidebar"); put<int>(count, 8, 1); put<int>(count, 12, 1); put<void*>(control, 0x88, parent); put<void*>(control, 0x90, count); put<void*>(holder2, 8, control);
        shownControls = 0; textControl(holder2, nullptr); void* sb = mod("Scoreboard"); on("Scoreboard", true); field<bool>(sb, 0xD1) = field<bool>(sb, 0xD2) = false; field<bool>(sb, 0xD3) = true; textControl(holder2, nullptr); const int numbers = shownControls; imageControl(holder2, nullptr); field<bool>(sb, 0xD2) = true; imageControl(holder2, nullptr); field<bool>(sb, 0xD2) = field<bool>(sb, 0xD3) = false; on("Scoreboard", false);
        check(numbers == 1 && shownControls == 2, "Scoreboard: numbers and background hidden");
        passed = 0; history(nullptr, nullptr, nullptr, nullptr); climb(nullptr, nullptr, nullptr, nullptr); fly2(nullptr, nullptr, nullptr, nullptr, 0, 0, 0, 0); const int free = passed; g.noChatHistoryKeys = g.noClimbingOffset = g.noItemAnimations = true; const bool bypass = g.shiftBypass; g.shiftBypass = false;
        history(nullptr, nullptr, nullptr, nullptr); climb(nullptr, nullptr, nullptr, nullptr); fly2(nullptr, nullptr, nullptr, nullptr, 0, 0, 0, 0); check(free == 3 && passed == 3, "chat history keys, climbing offset, item animations"); g.noChatHistoryKeys = g.noClimbingOffset = g.noItemAnimations = false; g.shiftBypass = bypass;
        static Blob chatGui; static std::byte lines[4 * 0x110]{}; for (int i = 0; i < 3; ++i) new (lines + i * 0x110 + 0x90) std::string(i == 1 ? "spam" : "other"); void* oldFrom = field<void*>(gui, 0x150); void* oldTo = field<void*>(gui, 0x158); put<std::byte*>(gui, 0x150, lines); put<std::byte*>(gui, 0x158, lines + 3 * 0x110);
        static Blob msg; auto* said = new (msg.b + 0x90) std::string("spam"); on("AntiSpam", true); on("MessageLogger", true); message(gui, msg); const bool alone = lastMessage == "spam"; *said = "spam"; message(gui, msg); on("AntiSpam", false); on("MessageLogger", false);
        std::ifstream written(here / "msglog.txt"); std::string firstLine; std::getline(written, firstLine); check(alone && lastMessage == "spam §c[2]" && field<std::byte*>(gui, 0x158) == lines + 2 * 0x110 && field<std::string>(lines + 0x110, 0x90) == "other", "AntiSpam: repeated line grouped"); check(firstLine == "spam", "MessageLogger: line written"); put<void*>(gui, 0x150, oldFrom); put<void*>(gui, 0x158, oldTo);
        static void* seen[6]{nullptr, nullptr, player.b, nullptr, nullptr, nullptr}; static Blob list2; put<void*>(list2, 0x10, seen); put<void*>(list2, 0x18, seen + 6); put<void*>(list2, 0x20, seen + 6); on("EntityCulling", true); field<bool>(mod("EntityCulling"), 0x80) = true; actors(list2, nullptr); on("EntityCulling", false); check(passed <= 1, "EntityCulling: list filtered");
        n = plain; check((outline(nullptr, nullptr, 0, 0) & 0xFF) == 1, "usual block outline"); on("BlockOutline", true); void* bo = mod("BlockOutline"); field<bool>(bo, 0x82) = field<bool>(bo, 0xA0) = false; check((outline(nullptr, nullptr, 0, 0) & 0xFF) == 1, "no drawing outside the world"); on("BlockOutline", false);
        static Blob element, picture; new (picture.b + 8) std::string("textures/ui/cross_hair"); put<void*>(element, 0x30, picture); n = plain; cross(element, uiCtx, instance, picture, 0, nullptr); check(plain == n + 1, "usual crosshair"); on("DebugMenu", true); field<bool>(mod("DebugMenu"), 0x102) = true; cross(element, uiCtx, instance, picture, 0, nullptr); check(plain == n + 1, "DebugMenu hides the crosshair"); on("DebugMenu", false);
        on("Subtitles", true); const Vec3 near2{10, 70, -5}; sound(nullptr, 0, 4, &near2, 0, nullptr, 0); auto& caps = static_cast<Subtitles*>(ModuleManager::instance->find("Subtitles"))->captions; check(sounds == 1 && !caps.empty() && caps.back().text == "Jump", "Subtitles: sound heard"); on("Subtitles", false);
        for (const auto& m : ModuleManager::instance->modules) m->enabled = false;
    }
    // every HUD module, one by one: do they draw something without error?
    int drew = 0, hudModules = 0; std::string silent;
    for (const auto& m : ModuleManager::instance->modules) if (m->isHudModule()) {
        ++hudModules; const int v = vertices + static_cast<int>(texts.size()); m->enabled = true; for (int i = 0; i < 2; ++i) { frame(); tick(mc); }
        if (!m->enabled) std::printf("       disabled: %s\n", m->getName().c_str());
        if (vertices + static_cast<int>(texts.size()) > v + 2) ++drew; else silent += m->getName() + " ";
        m->enabled = false;
    }
    std::printf("       %d HUD modules, %d draw in the fake game; silent: %s\n", hudModules, drew, silent.c_str());
    check(drew > hudModules / 2, "more than half of the HUD modules draw"); check(badMesh == 0 && meshes > 0, "well-formed meshes"); check(badText == 0, "well-formed texts"); check(flushes > 0, "text flushed"); check(ticks > 0, "tick");
    for (const auto& m : ModuleManager::instance->modules) { if (m->getName() == "Hitbox") m->enabled = true; }
    fly->cameraMode = 1; const int before = vertices; levelFn(level, screen, nullptr); check(fly->actors.size() == 1 && fly->actors[0].player && fly->actors[0].mob && fly->actors[0].position.y == 65 && fly->actors[0].size.y == 1.8f, "entity list"); check(levels == 1 && vertices > before && badMesh == 0, "3D box drawn (Hitbox)"); check(materialNames.count("ui_fill_color") && materialNames.count("selection_overlay"), "materials requested by name");
    // world
    { auto& b = *fly; tick(mc); frame(); const auto& w = b;
      check(b.mainHand->damage == 7 && b.mainHand->maxDamage == 100 && b.mainHand->enchanted && b.mainHand->lightLevel == 9 && b.armor[0] && !b.armor[1] && b.offhand == std::nullopt, "usure, enchantement, armure");
      check(w.effects.size() == 1 && w.effects[0].duration == 200 && w.effects[0].amplifier == 2 && w.effects[0].name == "speed" && w.biome == "plains" && w.localRuntimeId == 4242 && w.minHeight == -64 && w.maxHeight == 320, "effets, biome, identifiant, hauteurs"); check(w.hudElementVisible[11] && !w.hudElementVisible[10], "elements hidden by /hud"); check(w.activePackCount == 1 && w.activePacks[0] == "Mon pack" && w.packInfos[0].folder == "C:\\packs\\mon" && silent.find("PackDisplay") == std::string::npos && silent.find("EffectDisplay") == std::string::npos && silent.find("Biome") == std::string::npos, "active pack read, and EffectDisplay, PackDisplay, Biome draw");
      check(w.target.found && w.target.name == "minecraft:stone" && w.target.shortName == "stone" && w.targetBox && w.targetBox->max.y == 65 && w.hit.face == 1 && w.target.item.handle && w.target.item.count == 1, "targeted block, its box and its item");
      const auto here2 = b.blockAt({1, 2, 3}); check(here2 && here2->id == 1 && here2->solidTop && here2->emission == 9 && !b.blockAt({1, 250, 3}) && b.worldBlock({0, 0, 0})->name == "minecraft:stone", "block reading");
      const auto l = b.lightAt({1, 2, 3}); check(l.sky == 15 && l.block == 3 && b.lightAt({100, 2, 3}).sky == 0, "light"); const auto c = b.chunkInfo(0, 0); check(c && c->state == 2 && c->sections == 24 && c->complete && !b.chunkInfo(1, 0) && b.sectionReady(0, 0, 10) && b.sectionReady(0, 0, -50) && !b.sectionReady(0, 0, -49) && !b.sectionReady(0, 0, -34) && b.sectionReady(0, 0, -33) && !b.sectionReady(0, 0, -90) && b.chunkLoaded({3, 0, 3}) && !b.chunkLoaded({-3, 0, 3}), "morceaux");
      const auto m = b.mapColors({16, 320, 16}, {16, 320, 16}, 32, 32); check(m && m->size() == 1024 && (*m)[0] && !(*m)[1], "map colors"); std::vector<const void*> blocks; check(b.readBlocks({2, 5, 2}, 4, blocks) && blocks.size() == 64 && blocks[0] == wBlock.b, "volume reading");
      const auto p = b.toScreen({0, 0, -1}); const bool seen = p && std::abs(p->x - 320) < 0.01f && std::abs(p->y - 180) < 0.01f; check(seen && !b.toScreen({0, 0, 50}), "world point to screen");
      b.rebuildAllChunks(); b.rebuildChunk(7, 8, 9); b.rebuildChunk(7, 8, 9); check(field<std::size_t>(wCoordinator, 0x98) == 3, "chunks to rebuild"); }
    // drawing: every operation, from a module
    { auto probe = std::make_unique<Probe>(); Probe* s = probe.get(); s->enabled = true; ModuleManager::instance->modules.push_back(std::move(probe)); float moved = 0; bool top = false; const int m0 = meshes, r0 = texRefs[2]; std::string wrong; int own = 0, blocksBefore = 0, blocksOwn = 0;
      const auto once = [&](const char* name, int items, auto f) { const int a = textured, c = contexts; f(); if (textured - a != 1 || contexts - c != items) wrong += std::format(" {} ({} drawings, {} contexts)", name, textured - a, contexts - c); ++own; };
      s->frame = [&] { sdk::draw::push(); sdk::draw::translate(20, 0, 0); sdk::draw::begin(sdk::draw::Quads); sdk::draw::color({1, 1, 1, 1}); sdk::draw::vertex(0, 0); sdk::draw::vertex(0, 1); sdk::draw::vertex(1, 1); sdk::draw::vertex(1, 0); sdk::draw::end(); moved = lastMatrixX;
          once("pile", 1, [&] { sdk::draw::stack(fly->target.item, {5, 5}, 1, 1, false); }); blocksBefore = blocksDrawn; once("bloc", 0, [&] { sdk::draw::block(fly->target.item); }); blocksOwn = blocksDrawn - blocksBefore; once("objet", 1, [] { sdk::draw::item("minecraft:arrow", {1, 1}, 1); }); sdk::draw::pop();
          once("image", 0, [] { sdk::draw::image("mario/logo", {0, 0}, {20, 20}); }); once("fichier", 0, [] { sdk::draw::imageFile("C:\\x\\pack_icon.png", {0, 0}, {16, 16}); }); once("head", 0, [] { sdk::draw::playerHead("personne", {3, 3}, 8); }); once("3D head", 0, [] { sdk::draw::isometricHead("personne", {30, 30}, 10); });
          sdk::draw::clip({0, 0}, {320, 90}); top = field<bool>(screen, 0x78) && field<float>(screen, 0x70) == 0.5f && field<float>(screen, 0x74) == 0.25f; sdk::draw::unclip(); top = top && !field<bool>(screen, 0x78);
          static sdk::Mesh kept; sdk::draw::begin(sdk::draw::Quads); sdk::draw::vertexUV(0, 0, 0, 0, 0); sdk::draw::vertexUV(0, 1, 0, 0, 1); sdk::draw::vertexUV(1, 1, 0, 1, 1); sdk::draw::vertexUV(1, 0, 0, 1, 0); sdk::draw::keep(kept); once("mesh replayed", 0, [&] { sdk::draw::replayTextured(kept, "textures/map/map_icons"); }); sdk::draw::replay(kept);
          if (auto* k = sdk::findControl("sidebar")) sdk::setControlPosition(*k, {100, 50}); };
      s->world = [&] { sdk::draw::label3D(0, 0, "frame", {1, 1, 1, 1}); sdk::draw::groundText({1, 2, 3}, "7", {1, 1, 1, 1}, 0.07f); };
      frame(); levelFn(level, screen, nullptr);
      check(moved == 25 && gameMatrix[12] == 5 && gameMatrix[0] == 1, "matrix applied then given back"); check(own == 8 && wrong.empty() && badTexture == 0 && texRefs[2] == r0, "8 kinds of textured drawings, references released"); if (!wrong.empty()) std::printf("      %s\n", wrong.c_str()); check(meshes - m0 >= 11, "mesh kept and replayed");
      check(blocksOwn == 1, "block drawn by the game"); check(uploads == 1, "embedded image decoded and sent once"); check(loads >= 3, "textures requested from the game"); check(top, "drawing area"); check(received3D == 2, "text in the world");
      check(field<Vec2>(wScreenChild, 0x10).x == 100 && field<Vec2>(wScreenText, 0x10).x == 103 && field<Vec2>(wScreenText, 0x10).y == 54, "screen element moved with its children"); s->frame = s->world = {};
      auto* volatile receiveA = fakeReceive<0x1A>; auto* volatile receiveB = fakeReceive<0x15>; void* out[2]; fakeCreate(out, 0x1A); receiveA(field<void*>(out[0], 0x20), nullptr, nullptr, out); fakeCreate(out, 0x15); receiveB(field<void*>(out[0], 0x20), nullptr, nullptr, out);
      check(received[0x1A] == 0 && received[0x15] == 1, "received packets: one removed, one passed on"); auto* volatile tip = fakeTooltip; tip(wManager, nullptr, nullptr, nullptr); const auto& h = fly->hovered;
      check(tooltips == 1 && h.slot == 4 && h.item && h.label == "Coffre" && h.hasItems && h.items.size() == 1 && h.items[0].first == 5 && h.items[0].second.count == 12, "hovered slot and its content");
      const int before2 = sends; sdk::sendChatOrCommand("salut"); const bool said = sends == before2 + 1 && field<std::optional<std::string>>(lastSent, 0xC8) == "salut"; sdk::sendChatOrCommand("/hub"); check(said && field<std::string>(lastSent, 0x30) == "/hub" && field<std::int64_t>(lastSent, 0x88) == 4242, "message and command sent");
      check(badWorld == 0, "arguments conformes"); if (badWorld) std::printf("       %d differences\n", badWorld.load()); }
    // keyboard
    check(window(nullptr, WM_KEYDOWN, 'W', 0) == 7 && keysSeen == 1 && fly->keyDown('W'), "key seen by the client and the game"); window(nullptr, WM_KEYUP, 'W', 0); check(!fly->keyDown('W'), "key released");
    // mouse: two left clicks, one move
    events[0] = {1, 2, 0, 0, 1, 1}; events[1] = {1, 2, 0, 0, 1, 0}; events[2] = {1, 2, 0, 0, 1, 1}; events[3] = {300, 200, 0, 0, 0, 0}; put<Click*>(mouse, 0x20, events + 4); mouseFn(mouse);
    check(fly->leftCps == 2 && fly->mouseX == 300 && fly->mouseY == 200 && field<Click*>(mouse, 0x20) == events + 4, "clicks counted, events kept"); put<Click*>(mouse, 0x20, events);
    attack(mc, nullptr, target, nullptr); check(attacks == 1, "attack passed on"); { const int n0 = sends; send(); check(sends == n0 + 1, "packet passed on"); }
    // commandes
    {   // the menu opens with its key, keeps input for itself and closes with Escape
        auto* gui = ModuleManager::instance->find("ClickGui"); const int key = gui->key; const auto press = [&](int k) { window(nullptr, WM_KEYDOWN, k, 0); window(nullptr, WM_KEYUP, k, 0); };
        const auto send1 = [&](short x, short y, int button, int action) { events[0] = Click{}; events[0].x = x; events[0].y = y; events[0].button = std::uint8_t(button); events[0].action = std::int8_t(action); put<Click*>(mouse, 0x18, events); put<Click*>(mouse, 0x20, events + 1); mouseFn(mouse); return field<Click*>(mouse, 0x20) != events; };
        press(key); check(gui->enabled, "the key opens the menu"); texts.clear(); const int v0 = vertices; frame(); biggestMesh = 0; frame(); bool tabs = false; for (auto& t : texts) tabs |= t.find("Config Manager") != std::string::npos;
        check(gui->enabled && fly->clickGuiOpen && tabs && vertices > v0 + 500, "menu window drawn");
        std::printf("       menu: largest batch %d vertices; Modules %.2f, Config Manager %.2f, HUD Editor %.2f\n", biggestMesh, textX["Modules"], textX["Config Manager"], textX["HUD Editor"]);
        check(std::abs((textX["Config Manager"] + 14 * 3) - (textX["HUD Editor"] + 10 * 3)) < 0.5f && textX["Config Manager"] < textX["HUD Editor"], "tab titles centered");
        check(biggestMesh > 2000, "menu frames kept despite the images");
        const int seen = keysSeen; window(nullptr, WM_KEYDOWN, 'W', 0); check(keysSeen == seen, "the menu keeps the keys"); window(nullptr, WM_KEYUP, 'W', 0);
        check(!send1(400, 300, 0, 0) && !send1(400, 300, 1, 1), "the menu keeps the mouse"); frame(); send1(400, 300, 1, 0); send1(400, 300, 4, 120); frame();
        press(VK_ESCAPE); frame(); check(!gui->enabled && !fly->clickGuiOpen && !logged("menu window") && !logged("menu key"), "Escape closes the menu"); mouseCalls = 0;
    }
    std::string hello = "bonjour", cmd = ".help", cmd2 = ".nimportequoi"; chat(nullptr, &hello); check(chats == 1 && lastChat == "bonjour", "normal message sent"); chat(nullptr, &cmd2); check(chats == 1, "command not sent to the server");
    texts.clear(); frame(); bool unknown = false; for (auto& s : texts) unknown |= s.find("Command 'nimportequoi' could not be found!") != std::string::npos; check(unknown, "command reply shown"); chat(nullptr, &cmd); check(chats == 1, "known command swallowed");
    // commands with arguments, replies read from the log
    const auto own = here / "reconstruit"; const auto file = [](const std::filesystem::path& p) { std::ifstream f(p, std::ios::binary); return std::string(std::istreambuf_iterator<char>(f), {}); };
    const auto type = [&](std::string s) { const int before3 = chats; chat(nullptr, &s); return chats == before3; }; const std::string untouched = file(here / "Configs" / "default.conf");
    check(type(".bind Clock f5") && logged("The keybind of Clock is now 'f5'") && ModuleManager::instance->find("Clock")->key == 116, "command with arguments");
    check(type(".HELP") && logged("setprefix§7 - "), "command name case-insensitive"); check(type(".bind") && logged("Usage: §r.bind"), "usage shown when arguments are missing");
    check(type(".dodge add Jean Paul") && file(own / "dodged.txt").find("jean paul") == 0, "dodge list saved");
    check(type(".config save") && logged("Successfully saved config") && file(own / "Configs" / "default.conf").find("\"keybind\": 116") != std::string::npos, "configuration saved");
    check(file(own / "Configs" / "default.conf").find("\"inconnu\": 7") != std::string::npos, "unknown key kept");
    check(type(".config new essai") && logged("Successfully created config §7essai") && std::filesystem::exists(own / "Configs" / "essai.conf"), "nouvelle configuration");
    ModuleManager::instance->find("Clock")->key = 65; check(type(".config load default") && logged("Successfully loaded config §7default") && ModuleManager::instance->find("Clock")->key == 116, "back to the previous configuration");
    check(file(own / "Configs" / "essai.conf").find("\"keybind\": 65") != std::string::npos, "the other configuration keeps its settings");
    check(type(".config rename base") && !std::filesystem::exists(own / "Configs" / "default.conf") && type(".config rename default"), "configuration renamed"); check(type(".config list") && (logged("§aessai, default") || logged("§adefault, essai")), "configuration list");
    check(type(".config delete essai") && logged("Deleted config §7essai") && !std::filesystem::exists(own / "Configs" / "essai.conf"), "configuration deleted"); check(type(".config load essai") && logged("Could not load config §7essai"), "missing configuration reported");
    check(type(".setprefix !") && !type(".help") && logged("Your prefix is: \"§e!") && type("!help") && type("!setprefix ."), "prefix changed then restored"); check(type(",bonjour") && !type(",bonjour"), "virgule : premier message retenu seulement");
    { std::ofstream(here / "ancienne.h") << file(own / "Configs" / "default.conf"); check(type(".config migrate") && logged("Successfully migrated configs!") && std::filesystem::exists(own / "Configs" / "ancienne.conf"), "ancienne configuration reprise"); }
    globals().makeBackup(); check(logged("Created backup: ") && !std::filesystem::is_empty(own / "ConfigBackups"), "backup copy");
    check(file(here / "Configs" / "default.conf") == untouched && std::distance(std::filesystem::directory_iterator(here / "Configs"), {}) == 1, "the real client's configuration never touched");
    { auto& gs = globals(); auto* volatile away = fakeUnfocus; auto* volatile hit = fakeHurt; auto* volatile open = fakeInventory; static Blob inventoryScreen;
      away(mc); gs.noUnfocusPause = true; away(mc); check(pauses == 1 && mouseCalls == 1, "pause on focus loss, then no pause"); gs.noUnfocusPause = false;
      put<bool>(player, 0xF30, true); hit(player); const bool before4 = closedOnHit; gs.keepOpenOnDamage = true; hit(player); check(before4 && !closedOnHit && hurts == 2, "screen kept open on damage"); gs.keepOpenOnDamage = false;
      open(inventoryScreen); const int tab = field<std::uint8_t>(inventoryScreen, 0x1324); gs.noDefaultRecipe = true; fly->gameMode = 0; open(inventoryScreen); check(tab == 2 && field<std::uint8_t>(inventoryScreen, 0x1324) == 1, "inventory opened without the recipes"); gs.noDefaultRecipe = false; }
    // out of a game, the client must do nothing dangerous
    player_ = nullptr; frame(); tick(mc); levelFn(level, screen, nullptr); player_ = player; check(!logged("invalid memory access") && !logged("abandoned"), "no invalid access during the test");
    // load: two threads for two seconds, then live removal
    for (const auto& m : ModuleManager::instance->modules) if (m->isHudModule()) m->enabled = true;
    std::atomic<bool> stop{false}; std::atomic<int> loops{0}; std::thread a([&] { while (!stop) { frame(); ++loops; } }), b([&] { while (!stop) tick(mc); });
    Sleep(1500); check(fly->fps > 0, "frames per second"); window(nullptr, WM_KEYDOWN, VK_END, 0); t.join(); const int n = meshes; Sleep(200); stop = true; a.join(); b.join();
    std::printf("       %d frames\n", loops.load()); check(hook::count() == 0, "hooks removed"); check(meshes == n, "no drawing after removal"); check(logged("removed"), "removal noted in the log");
    const int k = huds; frame(); check(huds == k + 1, "the game works after removal"); check(!logged("invalid memory access"), "no invalid access under load"); check(keep.use_count() == 1, "reference counts balanced");
    std::printf("%d/%d\n", checks - failures, checks); return failures != 0;
}
