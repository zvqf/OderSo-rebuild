#pragma once
// Rest of the fake game: blocks, chunks, items and NBT tags, textures, matrices, received packets, tooltips, screen elements.
#include <array>
#include <bit>
#include "core/Module.h"
#include "game/Entity.h"
#include "game/Render.h"
static std::atomic<int> textured, badTexture, stacksMade, stacksFreed, contexts, blocksDrawn, uploads, loads, tooltips, received3D, badWorld; static std::atomic<int> received[256];
static std::vector<std::string> names3D; static float lastMatrixX = 0; static float gameMatrix[16] = {1, 0, 0, 0, 0, 1, 0, 0, 0, 0, 1, 0, 5, 0, 0, 1};
static Blob wRegion, wType, wBlock, wChunk, wSource, wNode, wHit, wLevelRenderer, wBlockRenderer, wAtlas, wGroup, wTexture, wShared, wCoordinator, wCoordNode, wManager, wScreenChild, wScreenText, wCamera, wCameraHolder, wPeople, wPerson, wSkin;
static VTable vRegion, vType, vItem, vStack, vGroup, vHandlers[256], vPacketOf; static std::uint8_t light[2048], lamp[2048]; static long texRefs[4] = {0, 0, 100, 100};
struct Root { void* table = nullptr; game::TagMap map; };
struct Control { void** table; long uses = 1, weaks = 1; }; static int controlsFreed = 0;
static VTable vControl;

GAME void* fakeUpload(void* group, const void* location, void* container, void* none) {
    sink = sink + 20; ++uploads; auto* storage = field<void*>(container, 0); auto* image = field<void*>(storage, 8); if (field<void*>(storage, 0) != vControl.f || field<std::byte*>(storage, 0x10) - static_cast<std::byte*>(image) != 0x30) ++badWorld; void* l = const_cast<void*>(location);
    const int w = field<int>(container, 0x10), h = field<int>(container, 0x14);
    if (field<int>(image, 0x20) != 0x1C || field<std::size_t>(image, 0x10) != std::size_t(w) * h * 4 || field<int>(container, 0x18) != 0x1C || field<std::uint8_t>(container, 0x50) != 1 || field<std::uint8_t>(none, 0x10) || field<int>(l, 0)) ++badWorld;
    using Key = std::pair<std::array<std::uint64_t, 1>, std::string>; (void)sizeof(Key);
    struct K { int kind; std::string path; std::uint64_t a, b; }; struct Less { bool operator()(const K& x, const K& y) const { return x.path < y.path; } };
    auto& m = field<std::map<K, std::array<void*, 4>, Less>>(group, 0x1A8); m[{0, field<std::string>(l, 8), 0, 0}] = {wTexture.b, nullptr, nullptr, nullptr};
    return nullptr;
}
static void loadTexture(void* self, void** out, void* location, int, std::uint64_t, bool) { ++loads; if (self != wGroup.b + 0x18) ++badWorld; names3D.push_back(field<std::string>(location, 8)); out[0] = wTexture; out[1] = out[2] = out[3] = nullptr; }
static void checkTexture(void* list) {              // called by the fake renderer
    const auto n = field<std::uint64_t>(list, 0x140); if (!n) { for (int i = 0; i < 0x148; ++i) if (field<std::uint8_t>(list, i)) { ++badTexture; break; } return; }
    ++textured; if (n != 1 || field<std::uint8_t>(list, 0x20) != 2 || field<void*>(list, 8) != &texRefs[3] || field<void*>(list, 0x10) != texRefs) ++badTexture;
    InterlockedDecrement(&texRefs[2]);              // the game destroys its copy
}
GAME void fakeLoadStack(void* stack, void* compound) {
    sink = sink + 21; ++stacksMade; const auto* n = game::tag<std::string>(compound, "Name", game::TagString); const auto* c = game::tag<std::uint8_t>(compound, "Count", game::TagByte);
    if (!n || !c || !game::tag<short>(compound, "Damage", game::TagShort)) { ++badWorld; return; }
    names3D.push_back(*n); put<void*>(stack, 8, wShared); put<std::uint8_t>(stack, 0x22, *c);
}
static void* freeStack(void* s, int flags) { ++stacksFreed; if (flags) ++badWorld; return s; }
static void reinitStack(void* s, void* item, int n, int) { ++stacksMade; put<void*>(s, 8, wShared); put<std::uint8_t>(s, 0x22, static_cast<std::uint8_t>(n)); if (item != field<void*>(wShared, 0)) ++badWorld; }
GAME void* fakeContext(void* ctx, void* screen, void* client, void* mcGame) { sink = sink + 22; ++contexts; if (!screen || !client || !mcGame) ++badWorld; put<void*>(ctx, 0x58, ctx); return ctx; }
static game::Tessellator* wTess = nullptr;
static void someVertices() { wTess->begin(1); wTess->color(1, 1, 1, 1); wTess->vertexUV(0, 0, 0, 0, 0); wTess->vertexUV(0, 1, 0, 0, 1); wTess->vertexUV(1, 1, 0, 1, 1); wTess->vertexUV(1, 0, 0, 1, 0); }
GAME void fakeItemRender(void* r, void* ctx, void* stack, int, float x, float, bool, float alpha, float one, float scale, int kind) {
    sink = sink + 23; if (r != ctx || !field<void*>(stack, 8) || one != 1 || kind != 0x11 || !(alpha >= 0) || !(scale > 0) || !(x > -1000)) ++badWorld;
    someVertices();
}
GAME void fakeBlockRender(void* r, void* tess, void* block, const int* at, bool flag) { sink = sink + 24; ++blocksDrawn; if (r != wBlockRenderer.b || tess != wTess || block != wBlock.b || at[0] || flag || !wTess->building()) ++badWorld; wTess->color(1, 1, 1, 1); wTess->vertexUV(0, 0, 0, 0, 0); wTess->vertexUV(0, 1, 0, 0, 1); wTess->vertexUV(1, 1, 0, 1, 1); wTess->vertexUV(1, 0, 0, 1, 0); }
static void* blockAt(void*, const int* p) { return p[1] >= 200 ? nullptr : wBlock.b; }
static void* chunkAt(void*, const int* c) { return c[0] == 0 && c[1] == 0 ? wChunk.b : nullptr; }
static float* outline(void*, void*, void*, const int* p, float* out) { for (int i = 0; i < 3; ++i) { out[i] = static_cast<float>(p[i]); out[i + 3] = out[i] + 1; } return out; }
static bool solidTop(void*, void*, int a, int b) { return a == 1 && b == 1; }
static short maxDamage(void*) { return 100; }
GAME bool fakeMap(void* region, int one, const int* from, const int* to, int w, int h, std::vector<std::array<std::uint64_t, 4>>* out, void*, void*) {
    sink = sink + 25; if (region != wRegion.b || one != 1 || w != 32 || h != 32 || out->size() != 1024 || from[1] != 320 || !to) ++badWorld;
    for (std::size_t i = 0; i < out->size(); i += 2) (*out)[i][2] = 1; return true;
}
GAME void fakeVolume(void* chunk, const int* from, void* volume) { sink = sink + 26; if (chunk != wChunk.b || field<int>(volume, 0x1C) != -64 || !from) ++badWorld; field<const void**>(volume, 0)[0] = wBlock.b; }
template <int N> GAME void fakeReceive(void* handler, void*, void*, void** packet) { sink = sink + 100 + N; ++received[N]; if (!handler || !*packet) ++badWorld; }
static int idOf(void* p) { return field<int>(p, 0x18); }
struct Made { alignas(16) std::byte raw[0x300]{}; Control control{vControl.f}; };
static std::vector<std::unique_ptr<Made>> packets; static void* listHandlers[256];
static void freeObject(void* c) { ++controlsFreed; (void)c; } static void freeControl(void*) {}
GAME void* fakeCreate(void** out, int id) {
    sink = sink + 27; packets.push_back(std::make_unique<Made>()); void* p = packets.back()->raw; put<void*>(p, 0, vPacketOf.f); put<int>(p, 0x18, id); put<void*>(p, 0x20, &listHandlers[id]);
    for (const int at : {0x30, 0x68}) if (id == 0x4D) new (packets.back()->raw + at) std::string; if (id == 9) { for (const int at : {0x38, 0xA8}) new (packets.back()->raw + at) std::string; new (packets.back()->raw + 0xC8) std::optional<std::string>; }
    out[0] = p; out[1] = &packets.back()->control; return out;
}
GAME void* fakeTooltip(void* a, void*, void*, void*) { sink = sink + 28; ++tooltips; return a; }
static Blob hoverStack, wBiome, wSpeed, wPacks, wPackList, wPack, wPackAbout; static void* effectTable[0x26]{}; static std::byte packEntry[0x128]{};
GAME void* fakeBiome(void* region, const int*) { sink = sink + 31; if (region != wRegion.b) ++badWorld; return wBiome; }
static void moreWorld(void* mcGame) {               // effect table, biome, active pack
    new (wSpeed.b + 0xB0) std::string("speed"); effectTable[1] = wSpeed; new (wBiome.b + 0x198) std::string("plains"); put<std::uint32_t>(wBiome, 0x38, 0xFF80FF00u);
    static void* about[1] = {wPackAbout}; static void* owner[1] = {wPack}; new (wPackAbout.b + 0x110) std::string("Mon pack"); new (wPackAbout.b + 0x28) std::string("C:\\packs\\mon"); put<void*>(wPack, 8, about); new (wPack.b + 0x70) std::string("C:\\packs\\mon");
    put<void*>(packEntry, 0x100, owner); put<void*>(wPackList, 8, packEntry); put<void*>(wPackList, 0x10, packEntry + sizeof packEntry); put<void*>(wPacks, 0xA0, wPackList); put<void*>(mcGame, 0x218, wPacks);
}
GAME void* fakeSlotItem(void* manager, void* selection, int slot) { sink = sink + 29; if (selection != static_cast<std::byte*>(manager) + 0x1098 || slot != 4) ++badWorld; return hoverStack; }
GAME void fakeLabel(void* stack, void* out, void* level, int) { sink = sink + 30; if (stack != hoverStack.b || !level) ++badWorld; new (static_cast<std::byte*>(out)) std::string("Coffre"); field<bool>(out, 0x40) = false; }
static void draw3D(void*, void* screen, const std::string_view* s, float, float, const Color* c, bool a, bool b, bool d, void* mat, int minus, bool e, float f, const void* z1, const void* z2, float g, float h, void* none, bool last) {
    ++received3D; names3D.push_back(std::string(*s)); if (!screen || !c || a || b || d || !mat || minus != -1 || e || f != 0 || !z1 || !z2 || g != 0 || h != 0 || field<std::uint8_t>(none, 0x20) || last) ++badWorld;
}
struct Probe : Module {                             // a module that uses everything
    std::function<void()> frame, world; Probe() : Module(0, Category::Category0, "") {}
    std::string getName() override { return "Sonde"; } void onFrame() override { if (frame) frame(); } void onRenderLevel(void*) override { if (world) world(); }
    void onReceivePacket(void* p, bool* cancel) override { if (sdk::getPacketId(p) == 0x1A) *cancel = true; }
};
static void child(Blob& parent, Blob& c, const char* name, Vec2 offset) {
    static std::map<void*, std::vector<std::array<void*, 2>>> lists; new (c.b + 0x20) std::string(name); put<void*>(c, 0, c); put<Vec2>(c, 0x40, offset); put<Vec2>(c, 0x48, {80, 30});
    auto& l = lists[parent.b]; l.reserve(8); l.push_back({c.b, nullptr}); put<void*>(parent, 0x98, l.data()); put<void*>(parent, 0xA0, l.data() + l.size());
}
template <int... N> static void receivers(std::integer_sequence<int, N...>) { ((vHandlers[N].f[1] = reinterpret_cast<void*>(fakeReceive<N>), listHandlers[N] = vHandlers[N].f), ...); }
