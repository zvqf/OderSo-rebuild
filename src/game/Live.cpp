#define NOMINMAX
#include <windows.h>
#include <shellapi.h>
#include <algorithm>
#include <array>
#include <atomic>
#include <bit>
#include <chrono>
#include <cmath>
#include <cstdarg>
#include <cstring>
#include <deque>
#include <filesystem>
#include <format>
#include <fstream>
#include <mutex>
#include <optional>
#include <sstream>
#include <unordered_map>
#include <set>
#include <utility>
#include "../commands/CommandManager.h"
#include "../core/Config.h"
#include "../core/GlobalSettings.h"
#include "../core/HudModule.h"
#include "../core/Menu.h"
#include "../core/Memory.h"
#include "../core/ModuleManager.h"
#include "../modules/HiveUtils.h"
#include "../modules/Notifications.h"
#include "../sdk/Game.h"
#include "Addresses.h"
#include "Entity.h"
#include "Extras.h"
#include "Hook.h"
#include "Live.h"
#include "Picture.h"
#include "Render.h"
#include "Sound.h"
#include "World.h"
namespace game {
namespace {
std::filesystem::path logPath; std::mutex logLock;
void note(const std::string& s) {                  // log next to the DLL
    const std::lock_guard g(logLock);
    std::ofstream(logPath, std::ios::app) << s << '\n';
}

ModuleManager* modules = nullptr; CommandManager* commands = nullptr;
std::uintptr_t clientSlot = 0, mouseDevice = 0;
void *client = nullptr, *mcGame = nullptr, *instance = nullptr; HWND window = nullptr;
std::atomic<bool> running{false}, ejecting{false}; std::atomic<int> frames{0}, inside{0};
std::recursive_mutex gameLock;                     // frame, tick and input come from different threads
struct Busy { Busy() { ++inside; } ~Busy() { --inside; } };

// An invalid read in a module method must not take the game down.
thread_local const char* step = "?";               // current step, for the log
thread_local struct { void* code; std::uintptr_t address; } broken{};
int keep(const EXCEPTION_POINTERS* p) {
    if (p->ExceptionRecord->ExceptionCode != EXCEPTION_ACCESS_VIOLATION) return EXCEPTION_CONTINUE_SEARCH;
    broken = {p->ExceptionRecord->ExceptionAddress, p->ExceptionRecord->ExceptionInformation[1]}; return EXCEPTION_EXECUTE_HANDLER;
}
std::string place() {                              // module and relative address of the faulty instruction
    HMODULE m = nullptr; char file[MAX_PATH]{}; const auto at = reinterpret_cast<std::uintptr_t>(broken.code);
    if (GetModuleHandleExA(GET_MODULE_HANDLE_EX_FLAG_FROM_ADDRESS | GET_MODULE_HANDLE_EX_FLAG_UNCHANGED_REFCOUNT, static_cast<const char*>(broken.code), &m) && m) GetModuleFileNameA(m, file, MAX_PATH);
    const std::string_view f = file; return std::format("{}+{:x}, address {:x}", m ? f.substr(f.find_last_of('\\') + 1) : "hors module", at - reinterpret_cast<std::uintptr_t>(m), broken.address);
}
template <class F> bool guarded(F&& f) { __try { f(); return true; } __except (keep(GetExceptionInformation())) { return false; } }
void fault(Module& m, const char* where) { m.enabled = false; note(std::format("{}: invalid memory access in {} ({}), module disabled", m.getName(), where, place())); }
template <class F> bool safely(F&& f, bool* threw = nullptr) {
    return guarded([&] { try { f(); } catch (const std::exception& e) { if (threw) *threw = true; static std::atomic<int> n = 0; if (++n <= 30) note(std::format("exception ({}) : {}", step, e.what())); } });
}
// Walks the modules (0x4abf70 and similar): the enabled ones, or those that ask for it through vf24.
template <class F> void each(const char* where, F&& f) {
    for (const auto& m : modules->modules)
        if (m->enabled || m->vf24()) if (!safely([&] { f(*m); })) fault(*m, where);
}

// On-screen messages, until the real chat window.
struct Message { std::string text; std::int64_t until; }; std::deque<Message> messages;
std::int64_t now() { return std::chrono::duration_cast<std::chrono::milliseconds>(std::chrono::system_clock::now().time_since_epoch()).count(); }
void say(const std::string& s) { note(s); const std::lock_guard g(gameLock); messages.push_back({s, now() + 5000}); if (messages.size() > 8) messages.pop_front(); }

// Isolated step: if it fails, only that one is set aside, then tried again every five seconds (a world still
// loading gives temporary failures).
struct Attempt { int failures = 0; std::int64_t until = 0; };
template <class F> bool attempt(const char* what, Attempt& a, F&& f) {
    if (a.until && now() < a.until) return false;
    const char* before = std::exchange(step, what); bool threw = false; const bool ok = safely(f, &threw); step = before;
    if (ok && !threw) { a.until = 0; return true; }
    if (++a.failures <= 3 && !ok) note(std::format("invalid memory access: {} ({})", what, place()));
    if (a.failures >= 3) a.until = now() + 5000;
    return false;
}
#define READ(what, ...) { static Attempt tries; attempt(what, tries, [&] { __VA_ARGS__; }); }
void* option(int id) {                             // 0x18ea90 then 0x166780
    void* a = field<void*>(instance, 0xE00); void* list = a ? field<void*>(a, 0x348) : nullptr;
    return list ? field<void*>(list, 0x10 + 8ull * id) : nullptr;
}
bool isOption(void* o, int type) { return o && field<void*>(o, 8) && field<int>(field<void*>(o, 8), 0x1D4) == type; }

// Key set in the game: keyboard table, two layouts of 0x480 bytes, 0x40 per action (0x21f380, 0x377c40).
void* keyTable() {
    void* i = field<void*>(instance, 0x1E0); void* h = i ? field<void*>(i, 0x48) : nullptr; void* k = h ? field<void*>(h, 0x110) : nullptr; if (!k) return nullptr;
    return field<std::byte*>(k, 8) + (field<int>(k, 0x68) == 1 ? 0x480 : 0);
}
int boundKey(void* table, int at) { const int* from = field<int*>(table, at + 0x20); return from && from != field<int*>(table, at + 0x28) ? *from : 0; }   // 0x168900

void readItems(void* player) {
    auto& b = sdk::backend(); b.inventory.clear(); b.mainHand.reset(); b.offhand.reset();
    if (void* s = field<void*>(player, 0x5B8)) if (void* c = field<void*>(s, 0xB8)) {
        for (int i = 0; i < 36; ++i) b.inventory.push_back(world::stack(world::slotOf(c, i)));
        b.mainHand = world::stack(world::slotOf(c, field<int>(s, 0x10)));
    }
    if (void* e = component(player, 0xB06141A9, 16)) b.offhand = world::stack(world::slotOf(field<void*>(e, 0), 1));
}
int categories(void* a) { const int* c = static_cast<int*>(component(a, 0x4F6BA419, 4)); return c ? *c : 0; }
const float* health(void* actor) {
    if (void* list = component(actor, 0xFD3B0613, 0x50))
        for (auto* a = field<std::byte*>(list, 0x18); a != field<std::byte*>(list, 0x20); a += 0x88)
            if (void* d = field<void*>(a, 8)) if (field<std::string>(d, 0x10) == "minecraft:health") return &field<float>(a, 0x7C);
    return nullptr;
}
void readActors(void* player) {                    // 0x50a860, then what 0x2ec410 reads from each entity
    auto& b = sdk::backend(); b.actors.clear(); b.targetId = 0;
    void* reg = field<void*>(player, 0x10); void* all = reg ? pool(reg, 0x85B93800) : nullptr; if (!all) return;
    const std::uint32_t* from = field<std::uint32_t*>(all, 0x20); const std::uint32_t* to = field<std::uint32_t*>(all, 0x28);
    const auto actorOf = [&](std::uint32_t id) { void** p = static_cast<void**>(componentOf(reg, id, 0x85B93800, 8)); return p ? *p : nullptr; };
    static const auto eyes = reinterpret_cast<Vec3* (*)(void*, Vec3*, int, float)>(byGetter(0x192FB0));   // 0x192e80
    for (const std::uint32_t* e = to; e != from && b.actors.size() < 2048;) {
        void* a = *--e > 0xFFFBFFFF ? nullptr : actorOf(*e); if (!a) continue;
        void* box = field<void*>(a, 0x220); const Vec3* at = static_cast<Vec3*>(component(a, 0xE53C7221, 12)); if (!box || !at) continue;
        sdk::ActorView v; const int k = categories(a);
        v.id = reinterpret_cast<std::int64_t>(a); v.self = a == player; v.player = hasComponent(a, 0xF95D258F);
        v.projectile = (k & 0x400000) != 0; v.itemFamily = (k & 0x40) != 0; v.vehicle = (k & 0x80000) != 0; v.item = k == 0x40; v.hiddenType = k == 0x42 || k == 0x45; v.type = k; v.dying = hasComponent(a, 0x710A62C4);
        const float* hp = field<bool>(a, 0x269) ? nullptr : health(a); v.mob = hp && *hp > 0;
        if (void* f = component(a, 0xE6A1B550, 0x18)) { auto* p = field<std::byte*>(f, 0); const auto n = (field<std::byte*>(f, 8) - p) / 0x90; v.invisible = n > 14 && field<int>(p, 14 * 0x90) != 0; }
        if (const int* m = static_cast<int*>(component(a, 0x88D3EDDF, 4))) v.spectator = *m == 6;
        if (const auto* x = static_cast<std::uint8_t*>(component(a, 0xC67426F3, 0x18))) v.excluded = (*x & 0x20) != 0;
        v.position = *at; v.size = field<Vec2>(box, 0x18);
        if (const Vec2* r = static_cast<Vec2*>(component(a, 0xD15944E2, 8))) v.rotation = *r;
        if (const Vec2* h = static_cast<Vec2*>(component(a, 0xBABE7211, 8))) v.headYaw = h->x;
        if (eyes && v.mob && !v.player) { Vec3 top, foot; eyes(a, &top, 6, 1.0f); eyes(a, &foot, 0, 1.0f); v.eyeHeight = top.y - foot.y; }
        b.actors.push_back(v);
    }
    if (void* l = field<void*>(player, 0x1D8)) if (void* h = field<void*>(l, 0x1E8)) if (field<int>(h, 0x18) == 1 && field<void*>(h, 0x38)) b.targetId = reinterpret_cast<std::int64_t>(actorOf(field<std::uint32_t>(h, 0x48)));
}
void* registryOf(void* o) { return static_cast<std::byte*>(o) + 0x30; }
void readCamera() {                                // 0x17e250: the camera is a separate entity
    void* a = field<void*>(instance, 0x1B0); void* world = a ? field<void*>(a, 0x118) : nullptr; if (!world) return;
    void* reg = registryOf(world); void* list = pool(reg, 0x119E772B); const auto* from = list ? field<std::uint32_t*>(list, 0x20) : nullptr; if (!from || from == field<std::uint32_t*>(list, 0x28)) return;
    if (void* c = componentOf(reg, *from, 0x4F6047C7, 0x120)) std::memcpy(sdk::backend().cameraRotation, static_cast<std::byte*>(c) + 0x30, 16);
}
void readPacks() {                                 // 0x290690
    auto& b = sdk::backend(); b.activePacks.clear(); b.packInfos.clear(); b.activePackCount = 0;
    void* m = field<void*>(mcGame, 0x218); void* list = m ? field<void*>(m, 0xA0) : nullptr; if (!list) return;
    auto *from = field<std::byte*>(list, 8), *to = field<std::byte*>(list, 0x10);
    for (auto* e = from; e && e < to && b.activePacks.size() < 256; e += 0x128) {
        void** owner = field<void**>(e, 0x100); void* pack = owner ? *owner : nullptr; void** about = pack ? field<void**>(pack, 8) : nullptr; if (!about || !*about) continue;
        b.activePacks.push_back(field<std::string>(*about, 0x110)); b.packInfos.push_back({field<std::string>(pack, 0x70) + "/pack_icon.png", field<std::string>(*about, 0x28)});
    }
    b.activePackCount = static_cast<int>(b.activePacks.size());
}
void readChat() {                                  // 0x4ae810
    auto& b = sdk::backend(); b.chatMessages.clear(); void* g = field<void*>(instance, 0x650); if (!g) return;
    for (auto* e = field<std::byte*>(g, 0x150); e && e != field<std::byte*>(g, 0x158) && b.chatMessages.size() < 512; e += 0x110) b.chatMessages.push_back(field<std::string>(e, 0x90));
}
void* filterFlag() { void* m = field<void*>(mcGame, 0x1D0); return m ? static_cast<std::byte*>(m) + 0x18 : nullptr; }   // 0x1642b0

// Game screen elements: modules work on a copy, applied afterwards (0x153c30, 0x153920, 0x153b80).
struct Proxy { sdk::UIControl ui; void* real = nullptr; };
std::map<std::string, Proxy> controls; void* screenRoot = nullptr;
void* search(void* node, const std::string& name, int depth = 0) {
    if (!node || depth > 64) return nullptr;
    if (field<std::string>(node, 0x20) == name) return node;
    for (void** p = field<void**>(node, 0x98); p && p < field<void**>(node, 0xA0); p += 2) if (void* f = search(*p, name, depth + 1)) return f;
    return nullptr;
}
template <class F> void below(void* node, F&& f, int depth = 0) { if (depth < 64) for (void** p = field<void**>(node, 0x98); p && p < field<void**>(node, 0xA0); p += 2) if (*p) { f(*p, node); below(*p, f, depth + 1); } }
void take(Proxy& p) { p.ui.position = field<Vec2>(p.real, 0x10); p.ui.size = field<Vec2>(p.real, 0x48); p.ui.valid = field<void*>(p.real, 0) == p.real; p.ui.dirty = false; }
sdk::UIControl* findControl(const std::string& name) {
    void* real = search(screenRoot, name); if (!real) return nullptr;
    Proxy& p = controls[name]; p.real = real; take(p); p.ui.scale = 1; return &p.ui;
}
void beforeControls(void* root) {                  // screen rebuilt: modules must search again
    bool changed = root != screenRoot; screenRoot = root;
    for (auto& [name, p] : controls) if (p.real) { if (changed || search(root, name) != p.real) { changed = true; p.real = nullptr; } else take(p); }
    if (changed) for (const auto& m : modules->modules) if (!safely([&] { m->vf16(nullptr); })) fault(*m, "vf16");
}
void afterControls() {
    for (auto& [name, p] : controls) if (p.real && p.ui.dirty) {
        const bool moved = p.ui.position.x != field<Vec2>(p.real, 0x10).x || p.ui.position.y != field<Vec2>(p.real, 0x10).y; p.ui.dirty = false;
        if (moved) { field<Vec2>(p.real, 0x10) = p.ui.position; below(p.real, [](void* c, void* parent) {   // 0x153e90: absolute position = the parent's + offset
            const Vec2 a = field<Vec2>(parent, 0x10), d = field<Vec2>(c, 0x40); field<Vec2>(c, 0x10) = {a.x + d.x, a.y + d.y}; field<std::uint8_t>(c, 0x18) &= 0xFE; }); }
        if (name == "chat_panel") below(p.real, [&](void* c, void*) {   // 0x41b700: text size
            if (field<std::string>(c, 0x20) != "chat_text") return;
            const std::uint64_t mask = field<std::uint64_t>(c, 0xB0); if (!(mask & 0x20000)) return;
            const std::size_t at = std::popcount(mask & 0x1FFFF); auto* parts = field<void**>(c, 0xB8); if (at >= std::size_t(field<void**>(c, 0xC0) - parts)) return;
            if (field<float>(parts[at], 0x13C) != p.ui.scale) { field<float>(parts[at], 0x13C) = p.ui.scale; field<std::uint8_t>(parts[at], 0x2FD) |= 2; }
        });
    }
}

// Chunk rebuild: we fill the game's waiting table (0x15c430, 0x15c640).
struct Section { int x, y, z; bool operator==(const Section&) const = default; };
struct SectionHash { std::size_t operator()(const Section& s) const {
    const auto part = [](std::uint32_t v) { std::uint64_t h = 0xcbf29ce484222325ull; for (int i = 0; i < 4; ++i) h = (h ^ (v >> (8 * i) & 0xFF)) * 0x100000001b3ull; return h + 0x9e3779b9; };
    std::uint64_t h = part(s.x); h = (part(s.y) + (h >> 2) + h * 0x40) ^ h; return (part(s.z) + (h >> 2) + h * 0x40) ^ h;
} };
struct SectionFlags { bool now = false, immediate = false; std::uint8_t rest[2]{}; int unused = 0; };
using Pending = std::unordered_map<Section, SectionFlags, SectionHash>;
#ifndef _DEBUG
static_assert(sizeof(Pending) == 0x40);
#endif
void* coordinator() {                              // 0x162c60
    void* player = sdk::backend().localPlayer; void* d = player ? field<void*>(player, 0x1C8) : nullptr; void* r = field<void*>(instance, 0x1C0); void* head = d && r ? field<void*>(r, 0x30) : nullptr; if (!head) return nullptr;
    int guard = 0;
    for (void* n = field<void*>(head, 0); n != head && ++guard < 64; n = field<void*>(n, 0)) if (field<short>(n, 0x10) == field<short>(d, 0x1A0)) return field<void*>(n, 0x18);
    return nullptr;
}
void rebuildAll() {
    void* c = coordinator(); if (!c) return;
    auto& waiting = field<Pending>(c, 0x88); waiting.clear(); void* head = field<void*>(c, 0x20); int guard = 0;
    if (head) for (void* n = field<void*>(head, 0); n != head && ++guard < 200000; n = field<void*>(n, 0)) waiting.try_emplace(field<Section>(n, 0x10), SectionFlags{true, false});
}

// Packets made by the game (0x12c640), filled like the original then sent the same way as its own.
struct Packet { void* p = nullptr; void* control = nullptr; Packet() = default; Packet(const Packet&) = delete; ~Packet() { releaseShared(control); } };
bool create(int id, Packet& out) { static const auto make = reinterpret_cast<void* (*)(void*, int)>(byGetter(0x12C640)); if (!make) return false; make(&out, id); return out.p != nullptr; }
void send(void* packet) { if (void* s = field<void*>(instance, 0x1D0)) callVirtual<void>(s, 0x20, packet); }
bool runCommand(const std::string& line);
void sendChat(const std::string& text) {           // 0x2195d0
    void* player = sdk::backend().localPlayer; if (text.empty() || !player) return;
    if (text[0] == '.') { runCommand(text); return; }
    Packet packet;
    if (text[0] == '/') {
        if (!create(0x4D, packet)) return;
        field<std::string>(packet.p, 0x30) = text; field<std::uint8_t>(packet.p, 0x50) = 0; field<std::uint64_t>(packet.p, 0x58) = 0xABBAED85; field<std::uint64_t>(packet.p, 0x60) = 0x72AEFB63;
        field<std::string>(packet.p, 0x68).clear(); field<std::int64_t>(packet.p, 0x88) = sdk::backend().localRuntimeId; field<int>(packet.p, 0x90) = 0x2A;
    } else {
        if (!create(9, packet)) return;
        auto& body = field<std::optional<std::string>>(packet.p, 0xC8); body = text; void* entry = nullptr;
        field<std::string>(packet.p, 0xA8) = synched(player, 4, 4, entry) ? field<std::string>(entry, 0x10) : std::string();
        field<std::string>(packet.p, 0x38) = field<std::string>(mcGame, 0x260); field<std::uint8_t>(packet.p, 0xA0) = 1;
    }
    send(packet.p);
}
void deliver(Packet& packet) {                     // 0x2deed0: given to the game as if it came from the server
    void* s = field<void*>(instance, 0x1D0); void* net = s ? field<void*>(s, 0x20) : nullptr; void* link = net ? field<void*>(net, 0xF8) : nullptr;
    void* a = field<void*>(instance, 0x1B0); void* b = a ? field<void*>(a, 0xC8) : nullptr; void* listener = b ? field<void*>(b, 0x50) : nullptr; void* handler = field<void*>(packet.p, 0x20); if (!link || !listener || !handler) return;
    void* id = callVirtual<void*>(link, 0x78); void* copy[2] = {packet.p, packet.control};
    if (packet.control) InterlockedIncrement(&field<long>(packet.control, 8));
    callVirtual<void>(handler, 8, id, listener, static_cast<void*>(copy)); releaseShared(copy[1]);
}

void readServer() {                                // 0x60c10, 0x61180, 0x50a630, 0x164980
    auto& b = sdk::backend(); b.localWorld = field<void*>(mcGame, 0x15E0) != nullptr; b.serverHost.clear(); b.serverAddress.clear(); b.serverPort = 0; b.ping = 0;
    void* sender = field<void*>(instance, 0x1D0); void* net = sender ? field<void*>(sender, 0x20) : nullptr; if (!net) return;
    void* info = nullptr;
    if (void* c = field<void*>(net, 0xF8)) {
        void *first = field<void*>(c, 0x68), *second = field<void*>(c, 0x70);
        if (first && (field<std::size_t>(first, 0x220) || field<std::size_t>(first, 0x240))) info = static_cast<std::byte*>(first) + 0x208;
        else if (second && (field<std::size_t>(second, 0x518) || field<std::size_t>(second, 0x538))) info = static_cast<std::byte*>(second) + 0x500;
    }
    if (info) { b.serverHost = field<std::string>(info, 0x08); b.serverAddress = field<std::string>(info, 0x28); b.serverPort = field<int>(info, 0x8C); }
    b.serverName = b.serverAddress.empty() ? b.serverHost : b.serverAddress;
    b.onHive = b.serverName.find("hivebedrock") != std::string::npos;
    for (void** p = field<void**>(net, 0xC0); p && p != field<void**>(net, 0xC8); ++p)
        if (*p && !field<bool>(*p, 0x199)) if (void* peer = field<void*>(*p, 0x118)) { int status[18]{}; callVirtual<void>(peer, 0x10, static_cast<void*>(status)); b.ping = status[2]; break; }
}
void readWorld(void* player) {                     // once per tick, on the game thread
    auto& b = sdk::backend(); void* l = field<void*>(player, 0x1D8); if (!l) return;
    if (void* d = field<void*>(l, 0x90)) b.worldName = b.localWorld ? field<std::string>(l, 0x258) : field<std::string>(d, 0x2A8);   // 0x17bb40
    static const auto biomeAt = reinterpret_cast<void* (*)(void*, const BlockPos*)>(byGetter(0x196AB0));   // 0x1969f0
    b.biome.clear();
    if (void** region = static_cast<void**>(component(player, 0xA2E26A5A, 16)); region && *region && biomeAt) {
        const BlockPos at{static_cast<int>(std::floor(b.playerPosition.x)), static_cast<int>(std::floor(b.playerPosition.y)), static_cast<int>(std::floor(b.playerPosition.z))};
        if (void* k = biomeAt(*region, &at)) {
            b.biome = field<std::string>(k, 0x198); const auto c = field<std::uint32_t>(k, 0x38);
            b.biomeColor = {(c >> 16 & 0xFF) / 255.0f, (c >> 8 & 0xFF) / 255.0f, (c & 0xFF) / 255.0f, (c >> 24) / 255.0f};
        }
    }
    b.onlinePlayers.clear(); b.playerList.clear();
    if (void* list = field<void*>(l, 0x4E0)) if (void* head = field<void*>(list, 8)) for (void* n = field<void*>(head, 0); n != head && b.playerList.size() < 1000; n = field<void*>(n, 0)) {
        const auto* skin = field<std::string*>(n, 0xA0);
        b.playerList.push_back({field<std::string>(n, 0x38), field<std::int64_t>(n, 0x20), field<int>(n, 0x98), skin ? *skin : std::string(), field<bool>(n, 0xC1)});
        b.onlinePlayers.push_back(b.playerList.back().name);
    }
    void *has = nullptr, *where = nullptr; b.deathPosition.reset();
    if (synched(player, 0x81, 0, has) && field<bool>(has, 0xC) && synched(player, 0x7F, 6, where)) b.deathPosition = field<BlockPos>(where, 0xC);
}

bool locateClient() {                              // 0x50aee0
    client = field<void*>(*reinterpret_cast<void**>(clientSlot), 8); if (!client) return false;
    void* a = field<void*>(client, 0x20); mcGame = a ? field<void*>(a, 0x48) : nullptr; if (!mcGame) return false;
    void* w = field<void*>(client, 0x40); window = w ? field<HWND>(w, 0xC8) : nullptr; if (!window) return false;
    void* head = field<void*>(mcGame, 0x970);      // std::map<byte, unique_ptr<ClientInstance>>
    if (!head || field<std::size_t>(mcGame, 0x978) == 0) return false;
    void* first = field<void*>(head, 0);           // smallest key: main player
    if (field<bool>(first, 0x19) || field<std::uint8_t>(first, 0x20) != 0) return false;
    instance = field<void*>(first, 0x30);
    return instance != nullptr;
}
void refresh() {                                   // once per frame and per tick
    auto& b = sdk::backend();
    void* player = b.localPlayer = callVirtual<void*>(instance, 0xF8);
    b.clockMillis = b.timeMillis = now(); b.steadyNanos = std::chrono::steady_clock::now().time_since_epoch().count();
    SYSTEMTIME t; GetLocalTime(&t); b.localTime = {t.wYear, t.wMonth, t.wDay, t.wHour, t.wMinute, t.wSecond};
    READ("interface size", if (void* g = field<void*>(instance, 0x650)) {
        b.gui = {field<float>(g, 0x50), field<float>(g, 0x54), field<float>(g, 0x5C), field<float>(g, 0x60)}; b.guiWidthPixels = std::max(1.0f, field<float>(g, 0x48));
        for (int i = 0; i < 32; ++i) b.hudElementVisible[i] = field<int>(g, 0x2A8 + 4 * i) != 0;   // 0x168f70
    })
    READ("screen", b.inGameScreen = field<bool>(mcGame, 0x1E8))
    READ("options", if (void* f = option(0x2F); isOption(f, 3)) b.floatOptions[0x2F] = field<sdk::FloatOption>(f, 0x10);
        if (void* f = option(0x26); isOption(f, 0)) b.boolOptions[0x26] = field<bool>(f, 0x10))
    READ("camera", if (void* r = field<void*>(instance, 0x1C0)) if (void* v = field<void*>(r, 0x468)) b.cameraPosition = field<Vec3>(v, 0x660))
    READ("camera rotation", readCamera(); b.cameraAngles = field<Vec3>(instance, 0x360 + 0x118))
    READ("filtre", if (void* f = filterFlag()) b.profanityFilter = *static_cast<bool*>(f))
    READ("vue", static const auto view = reinterpret_cast<int (*)(void*)>(byGetter(0x166980));   // 0x166860; the pattern points at the function itself
        if (void* s = field<void*>(instance, 0xE00)) { b.skinPlayerName = field<std::string>(s, 0x358); if (void* o = field<void*>(s, 0x348); o && view) b.cameraMode = view(o); })
    READ("game keys", static const auto kind = reinterpret_cast<int (*)(void*)>(callTarget(byGetter(0x168B00)));   // 0x1689e0
        if (void* i = field<void*>(instance, 0x1E0); i && kind) b.device = static_cast<sdk::InputDevice>(kind(i));
        b.actionKey[0] = b.gameKey(sdk::KeySneak); b.actionKey[1] = b.gameKey(sdk::KeySprint); b.actionDown[0] = b.gameKeyHeld(sdk::KeySneak); b.actionDown[1] = b.gameKeyHeld(sdk::KeySprint))
    READ("serveur", readServer())
    b.attributes.clear();
    if (!player) { b.actors.clear(); b.inventory.clear(); b.mainHand.reset(); b.offhand.reset(); b.biome.clear(); b.onlinePlayers.clear(); b.playerList.clear(); world::forget(); return; }
    READ("identifiant", if (const auto* id = static_cast<std::int64_t*>(component(player, 0x18F957AF, 8))) b.localRuntimeId = *id)
    READ("position", if (const float* p = field<float*>(player, 0x218)) { b.playerPosition = {p[0], p[1], p[2]}; b.playerSpeed = std::hypot(p[0] - p[3], p[2] - p[5]) * 20.0f; }
        if (const Vec2* r = field<Vec2*>(player, 0x228)) b.playerRotation = *r)
    READ("player state", b.hurtTime = field<short>(player, 0x19C); b.swingProgress = field<float>(player, 0x40C); b.deathTime = field<short*>(player, 0x418) ? *field<short*>(player, 0x418) : 0)
    READ("dimension", if (void* d = field<void*>(player, 0x1C8)) b.dimension = field<std::uint16_t>(d, 0x1A0))
    READ("world", if (void* l = field<void*>(player, 0x1D8)) {
        b.levelTime = callVirtual<int>(l, 0x420);  // 0x167730
        if (void* h = field<void*>(l, 0x1E8)) b.hit = {field<Vec3>(h, 0), field<int>(h, 0x18), field<Vec3>(h, 0x2C), field<std::uint8_t>(h, 0x1C)};
    })
    READ("game mode", if (const int* m = static_cast<int*>(component(player, 0x88D3EDDF, 4))) { b.gameMode = *m; b.creative = *m == 1; b.spectator = *m == 6; })
    READ("mouvements", if (void* m = component(player, 0x18B1887, 100, 10)) b.moveFlags = field<std::uint16_t>(m, 0x10))
    READ("attributs", if (void* list = component(player, 0xFD3B0613, 0x50))
        for (auto* a = field<std::byte*>(list, 0x18); a != field<std::byte*>(list, 0x20); a += 0x88) if (void* d = field<void*>(a, 8)) b.attributes[field<std::string>(d, 0x10)] = field<float>(a, 0x7C))
    b.experience = sdk::getAttribute("minecraft:player.experience", -1);
}
void newWorld() {                                  // cached addresses to forget when the world changes
    static void* last = nullptr; void* player = sdk::backend().localPlayer; void* l = player ? field<void*>(player, 0x1D8) : nullptr;
    if (l != last) { last = l; world::forget(); }
}
void writeBack(std::uint16_t flagsBefore, float fovBefore) {   // what the modules change
    auto& b = sdk::backend();
    if (void* f = filterFlag(); f && *static_cast<bool*>(f) != b.profanityFilter) *static_cast<bool*>(f) = b.profanityFilter;
    if (b.chunkReloadPending) { b.chunkReloadPending = false; if (b.rebuildAllChunks) b.rebuildAllChunks(); }
    if (b.moveFlags != flagsBefore && b.localPlayer) if (void* m = component(b.localPlayer, 0x18B1887, 100, 10)) field<std::uint16_t>(m, 0x10) = b.moveFlags;
    if (const auto f = b.floatOptions.find(0x2F); f != b.floatOptions.end() && f->second.value != fovBefore) if (void* o = option(0x2F); isOption(o, 3)) field<float>(o, 0x18) = f->second.value;
}
template <class F> void session(const char* what, F&& f) {   // common entry point of the hooks
    if (!running || ejecting) return;
    const Busy busy; const std::lock_guard g(gameLock);
    const char* before = std::exchange(step, what); const bool ok = safely(f); step = before;
    if (!ok) { static int n = 0; if (++n < 20) note(std::format("invalid memory access: {} ({})", what, place())); }
}

// ---- Hooks ----------------------------------------------------------------------------------------------------
void (*hudOriginal)(void*, void*); void (*tickOriginal)(void*); void (*mouseOriginal)(void*); LRESULT (*windowOriginal)(HWND, UINT, WPARAM, LPARAM);
void (*levelOriginal)(void*, void*, void*); void (*attackOriginal)(void*, void*, void*, void*); void (*chatOriginal)(void*, std::string*); void (*sendOriginal)(void*, void*);

void drawMessages() {
    float y = 4; const std::int64_t t = now();
    while (!messages.empty() && messages.front().until < t) messages.pop_front();
    for (const Message& m : messages) { render::text({4, y}, m.text, {1, 1, 1, 1}, 1, 1, 7, true); y += 12; }
    if (!messages.empty()) render::flush();
}
Notifications& bubbles() { static Module* m = modules->find("Notifications"); return static_cast<Notifications&>(*m); }
void drawNotices() {                               // command replies, then notification bubbles
    drawMessages();
    if (!safely([] { bubbles().drawBubbles(); render::flush(); })) bubbles().bubbles.clear();
}
void* screenView = nullptr;                        // global 0x977fe0
void* screenNow = nullptr;                         // its root
void* shownContainer() { return screenView ? field<void*>(screenView, 0x40) : nullptr; }
Module& menuModule() { static Module* m = modules->find("ClickGui"); return *m; }
void hudDetour(void* view, void* context) {        // 0x52e290
    hudOriginal(view, context);
    session("HUD drawing", [&] {
        void* tree = field<void*>(view, 0x50); void* root = tree ? field<void*>(tree, 8) : nullptr; if (!root) return;
        // The game draws several screens per frame. These four never become the current screen, and everything is drawn
        // during "debug_screen", the last layer.
        auto& b = sdk::backend(); const std::string& name = field<std::string>(root, 0x20); const bool last_ = name == "debug_screen";
        static std::set<std::string> seen; if (seen.size() < 40 && seen.insert(name).second) note("screen seen: " + name);
        if (!last_ && name != "toast_screen" && name != "modal_progress_screen" && name != "hud_crosshair_screen") { if (b.screenName != name) extras::screenChanged(); b.screenName = name; screenView = view; screenNow = root; }
        if (!last_ || !screenView) return;
        static auto last = std::chrono::steady_clock::now(); const auto t = std::chrono::steady_clock::now();
        b.deltaTime = std::chrono::duration<float>(t - last).count(); last = t; ++frames;
        READ("game state", refresh(); newWorld()) if (b.localPlayer) READ("target", world::readTarget(b.localPlayer))
        READ("mouse position", extras::fixMousePosition()) extras::everyFrame();
        READ("control search", beforeControls(screenNow))
        render::setGame(instance, mcGame); render::beginUI(context); READ("materials", render::loadMaterials())
        if (!b.localPlayer) { drawNotices(); return; }
        static bool first = true, open = false; if (first) { first = false; note("first drawing done up to the modules"); }
        if (open != menuModule().enabled) { open = !open; note(open ? "menu opened" : "menu closed"); }
        const auto window = [] { if (!safely([] { Menu::instance().draw(); render::flush(); })) fault(menuModule(), "menu window"); };   // 0x473330
        if (void* f1 = option(0x1A5); isOption(f1, 0) && field<bool>(f1, 0x10) && !globals().ignoreF1) {   // interface hidden
            if (menuModule().enabled) window(); else each("vf36", [](Module& m) { m.vf36(); });
            b.clickGuiOpen = menuModule().enabled; return;
        }
        each("onFrame", [](Module& m) { m.onFrame(); });
        const bool covered = menuModule().enabled; b.clickGuiOpen = covered; if (covered) window();   // the menu replaces the HUD
        if (!covered) for (const auto& m : modules->modules) {
            if (!m->isHudModule() || !m->enabled) continue;
            auto& h = static_cast<HudModule&>(*m);
            if (!safely([&] { if (h.shouldRender()) { h.render(); render::flush(); } })) fault(*m, "render");
        }
        if (!covered) each("onRender14", [&](Module& m) { m.onRender14(context); });
        READ("controls", afterControls())
        READ("text flush", render::flush())
        b.clickGuiOpen = menuModule().enabled;
        drawNotices();
    });
    render::finish();
}
void tickDetour(void* self) {                      // 0x5216c0
    tickOriginal(self);
    session("tick", [] {
        refresh(); auto& b = sdk::backend(); if (!b.localPlayer) return;
        newWorld(); READ("inventaire", readItems(b.localPlayer))
        READ("corps", world::readBody(b.localPlayer))
        if (static int turn = 0; turn++ % 20 == 0) { READ("packs", readPacks()) READ("messages", readChat()) }
        READ("biome and players", readWorld(b.localPlayer))
        const std::uint16_t flags = b.moveFlags; const float fov = b.floatOptions[0x2F].value;
        each("onTick", [](Module& m) { m.onTick(); });
        writeBack(flags, fov);
    });
}
std::atomic<bool> keys[256], buttons[8]; std::deque<std::int64_t> clicks[2];
bool keyEvent(int key, bool down) {                // 0x54cbb0; true = the game must not see the key
    bool cancel = false;
    if (keys[key].exchange(down) == down) return false;
    session("keyboard", [&] {
        auto& g = globals(); const auto held = [](int k) { return k >= 0 && k < 256 && keys[k]; };
        const bool guarded = g.alwaysSecondary || sdk::backend().screenName == "chat_screen";   // typing: the second key is needed too
        if (down && key == g.eject && (!guarded || g.secondaryEject == 0 || held(g.secondaryEject))) { sdk::backend().ejectRequested = true; return; }
        if (down && key == g.secondaryEject && guarded && held(g.eject)) { sdk::backend().ejectRequested = true; return; }
        if (down && key == g.muteChat && sdk::backend().inGameScreen) if (void* gui = field<void*>(instance, 0x650)) field<bool>(gui, 0x300) = !field<bool>(gui, 0x300);   // 0x168fe0
        const bool playing = sdk::backend().screenName == "hud_screen" && sdk::backend().inGameScreen;
        each("onKeyEvent", [&](Module& m) { m.onKeyEvent(key, down, &cancel); });
        const auto menuKey = [&] { if (!safely([&] { Menu::instance().key(key, down, cancel); })) fault(menuModule(), "menu key"); };
        const bool open = menuModule().enabled;
        if (open) { menuKey(); if (cancel) return; }   // the open menu keeps the key for itself
        if (down && !playing) return;              // no shortcut while typing
        for (const auto& m : modules->modules) if (!safely([&] { m->onKey(key, down); })) fault(*m, "onKey");
        if (!open && menuModule().enabled) menuKey();   // the press that has just opened it
    });
    return cancel;
}
LRESULT windowDetour(HWND h, UINT msg, WPARAM w, LPARAM l) {   // 0x536580
    if (msg == WM_KEYDOWN || msg == WM_SYSKEYDOWN || msg == WM_KEYUP || msg == WM_SYSKEYUP)
        if (keyEvent(static_cast<int>(w & 0xFF), msg == WM_KEYDOWN || msg == WM_SYSKEYDOWN)) return DefWindowProcA(h, msg, w, l);
    if (msg == WM_KILLFOCUS) for (int k = 0; k < 256; ++k) if (keys[k]) keyEvent(k, false);
    return windowOriginal(h, msg, w, l);
}
bool mouseEvent(int button, int action, short x, short y) {   // 0x54c2e0; false = event removed
    bool cancel = false; auto& b = sdk::backend();
    const bool open = menuModule().enabled && b.screenName == "hud_screen";
    if (button == 0) { b.mouseX = x; b.mouseY = y; if (open) safely([] { Menu::instance().moved(); }); return !open; }
    if (button == 4 && open) { safely([&] { Menu::instance().wheel(action > 0); }); return false; }
    if (button == 4) { each("onScroll", [&](Module& m) { m.onScroll(action > 0, &cancel); }); return !cancel && !(globals().noMouseWheel && b.screenName == "hud_screen"); }
    const bool down = action != 0;
    if (down && globals().eject < -70 && globals().eject + 101 == button) { b.ejectRequested = true; return true; }
    if (button < 8) buttons[button] = down;
    if (button < 3) { b.mouseDown[button - 1] = down; if (down) clicks[button - 1].push_back(now()); }
    if (open || !down) safely([&] { Menu::instance().button(button, down); });
    if (open && down) return false;                // the game does not see clicks made in the menu, but does see releases
    each("onMouseEvent", [&](Module& m) { m.onMouseEvent(button, down, &cancel); });
    if (!cancel && (!down || b.screenName == "hud_screen")) for (const auto& m : modules->modules) if (!safely([&] { m->onMouseButton(button, down); })) fault(*m, "onMouseButton");
    if (button == 5 && globals().keepInventoryOnMouse5) if (void* c = shownContainer()) if (callVirtual<bool>(c, 0x130, 0x26, 0x189EBCAA13A768CDull)) return false;   // 0x15d230: conteneur ouvert
    return !cancel;
}
void mouseDetour(void* self) {                     // 0x523de0
    mouseOriginal(self);
    session("mouse", [] {
        #pragma pack(push, 2)
        struct Action { short x, y, dx, dy; std::uint8_t button; std::int8_t action; std::byte rest[10]; };
        #pragma pack(pop)
        static_assert(sizeof(Action) == 0x14);
        auto*& from = field<Action*>(reinterpret_cast<void*>(mouseDevice), 0x18); auto*& to = field<Action*>(reinterpret_cast<void*>(mouseDevice), 0x20);
        if (!from || to < from || to - from > 4096) return;
        for (Action* a = from; a != to;) {
            if (mouseEvent(a->button, a->action, a->x, a->y)) { ++a; continue; }
            std::memmove(a, a + 1, reinterpret_cast<std::byte*>(to) - reinterpret_cast<std::byte*>(a + 1)); --to;
        }
        for (auto& c : clicks) while (!c.empty() && now() - c.front() >= 1000) c.pop_front();
        sdk::backend().leftCps = static_cast<int>(clicks[0].size()); sdk::backend().rightCps = static_cast<int>(clicks[1].size());
        extras::centreCursor(reinterpret_cast<void*>(mouseDevice));
    });
}
void levelDetour(void* self, void* context, void* extra) {   // 0x514da0
    extras::setRenderThread(context); levelOriginal(self, context, extra); extras::setRenderThread(nullptr);
    session("world drawing", [&] {
        if (!sdk::backend().localPlayer) return;
        render::setGame(instance, mcGame); render::beginLevel(context); READ("materials", render::loadMaterials())
        READ("entities", readActors(sdk::backend().localPlayer))
        newWorld(); READ("target", world::readTarget(sdk::backend().localPlayer))
        each("onRenderLevel", [&](Module& m) { m.onRenderLevel(context); });
    });
    render::finish();
}
void attackDetour(void* self, void* a, void* target, void* b) {   // 0x521ab0
    session("attack", [&] { each("onAttack", [&](Module& m) { m.onAttack(target); }); });
    attackOriginal(self, a, target, b);
}
bool runCommand(const std::string& line) {         // 0x53c910
    if (line.empty()) return true;
    std::vector<std::string> args(1);              // the name, then the arguments; two spaces in a row give an empty argument
    for (const char c : line.substr(1)) if (c == ' ') args.emplace_back(); else args.back() += c;
    std::string name = args[0]; for (char& c : name) c = static_cast<char>(std::tolower(static_cast<unsigned char>(c)));
    Command* found = nullptr;
    for (const auto& c : commands->commands) if (!found && std::find(c->aliases.begin(), c->aliases.end(), name) != c->aliases.end()) found = c.get();
    if (!found) { say(std::format("{}Command '{}' could not be found!", "§c", name)); return true; }
    bool ok = false; try { ok = found->execute(args); } catch (const std::exception&) {}
    if (!ok) say(std::format("{}{}Usage: {}{}{} {}", "§c", "§l", "§r", sdk::backend().commandPrefix, found->name, found->usage));
    return true;
}
bool chatEvent(const std::string& text) {          // true = do not send to the server
    static bool explained = false, warned = false; const char prefix = sdk::backend().commandPrefix;
    if (globals().chatBehavior.selected == 2) if (void* c = shownContainer()) callVirtual<void>(c, 0x60, 0xC, 0x18A78AFC4B071F27ull);   // 0x15d1d0: closes the chat
    if (text.empty()) return false;
    if (text[0] == prefix) return runCommand(text);
    if (text[0] == '.' && !explained) {
        explained = true;
        say(std::format("{}Your prefix is: \"{}{}{}\"", "§c", "§e", prefix, "§c")); say(std::format("{}Enter \"{}{}prefix .{}\" to reset your prefix", "§c", "§e", prefix, "§c"));
    } else if (text[0] == ',' && !warned) {
        warned = true;
        say(std::format("{}{}[WARNING]{} {}You accidentally typed , in front of your message, if you do this again the message will not cancel and it will send!", "§c", "§l", "§r", "§b"));
        return true;
    }
    return false;
}
void chatDetour(void* self, std::string* text) {   // 0x538b60
    bool handled = false;
    session("chat", [&] { if (text) handled = chatEvent(*text); });
    if (!handled) chatOriginal(self, text);
}
// Three settings of the Global tab that each fit in one hook.
void (*unfocusOriginal)(void*); void (*hurtOriginal)(void*); void (*inventoryOriginal)(void*);
void unfocusDetour(void* self) {                   // 0x539690: the game loses the window
    bool skip = false;
    session("window focus loss", [&] {
        if (modules->find("ClickGui")->enabled) skip = true;
        else if (globals().noUnfocusPause) { skip = true; callVirtual<void>(mcGame, 0x440); }
    });
    if (!skip) unfocusOriginal(self);
}
void hurtDetour(void* player) {                    // 0x53b350: closes the open screen when the player is hurt
    session("damage", [&] { if (player && globals().keepOpenOnDamage) field<bool>(player, 0xF30) = false; });
    hurtOriginal(player);
}
void inventoryDetour(void* self) {                 // 0x51af10
    inventoryOriginal(self);
    session("inventaire", [&] {
        const int mode = sdk::backend().gameMode; if (!self || !globals().noDefaultRecipe || !sdk::backend().localPlayer || (mode != 0 && mode != 2)) return;
        if (field<std::uint8_t>(self, 0x1324) == 2) field<std::uint8_t>(self, 0x1324) = 1;   // "recipes" tab -> inventory only
    });
}
void sendDetour(void* sender, void* packet) {      // 0x53b2c0
    bool cancel = false;
    session("packet sent", [&] { if (packet) each("onSendPacket", [&](Module& m) { m.onSendPacket(packet, &cancel); }); });
    if (!cancel) sendOriginal(sender, packet);
}

// Received packets (0x5ad620): each kind has its own dispatcher, only those read by the modules matter.
constexpr int received[] = {0x09, 0x0D, 0x15, 0x19, 0x1A, 0x1B, 0x1E, 0x2E, 0x3D, 0x56, 0x58, 0x64};
using Dispatch = void (*)(void*, void*, void*, void**); Dispatch receiveOriginal[std::size(received)]{};
template <std::size_t N> void receiveDetour(void* handler, void* from, void* listener, void** packet) {   // 0x540a30
    bool cancel = false;
    session("packet received", [&] { if (packet && *packet) each("onReceivePacket", [&](Module& m) { m.onReceivePacket(*packet, &cancel); }); });
    if (!cancel) receiveOriginal[N](handler, from, listener, packet);
}
template <std::size_t... N> constexpr std::array<Dispatch, sizeof...(N)> receivers(std::index_sequence<N...>) { return {receiveDetour<N>...}; }
void* (*tooltipOriginal)(void*, void*, void*, void*);
void* tooltipDetour(void* manager, void* a, void* b, void* c) {   // 0x51bc10
    session("tooltip", [&] { READ("hovered slot", world::readHovered(manager)) READ("inventory settings", extras::inventoryFrame(manager)) each("onTooltip", [&](Module& m) { m.onTooltip(manager, a); }); });
    return tooltipOriginal(manager, a, b, c);
}

// ---- Setup ----------------------------------------------------------------------------------------------------
bool install(const char* name, std::uintptr_t target, void* detour, void** original) {
    std::string why = "address not found";
    const bool ok = target && hook::create(reinterpret_cast<void*>(target), detour, original, &why);
    note(std::format("hook {:<18} {}", name, ok ? "installed" : "missing: " + why));
    return ok;
}
bool inCode(std::uintptr_t at) { MEMORY_BASIC_INFORMATION m{}; return at && VirtualQuery(reinterpret_cast<void*>(at), &m, sizeof m) && m.State == MEM_COMMIT && (m.Protect & (PAGE_EXECUTE | PAGE_EXECUTE_READ | PAGE_EXECUTE_READWRITE)); }
bool inGame(std::uintptr_t at) {
    static const std::uintptr_t base = reinterpret_cast<std::uintptr_t>(GetModuleHandleW(nullptr));
    static const std::uint32_t size = field<std::uint32_t>(reinterpret_cast<void*>(base), field<std::uint32_t>(reinterpret_cast<void*>(base), 0x3C) + 24 + 56);
    return at >= base && at < base + size;
}
void wireBackend(const std::filesystem::path& data) {
    auto& b = sdk::backend();
    b.draw = [](const std::string& o, const std::vector<float>& v, const std::string& s) { render::execute(o, v, s); };
    b.textWidth = render::textWidth; b.textHeight = render::textHeight; b.fontHeight = render::fontHeight;
    b.keyDown = [](int k) { return k >= 0 && k < 256 && keys[k]; };
    b.log = say;
    b.fileExists = [data](const std::string& p) { std::error_code e; return std::filesystem::exists(data / L"Images" / p, e); };
    b.dataFolder = data.string() + "\\";
    b.soundExists = [data](const std::string& p) { std::error_code e; return std::filesystem::exists(data / L"Audio" / p, e); };
    b.option = option; b.optionType = [](const void* o) { return isOption(const_cast<void*>(o), 0) ? 0 : -1; };
    b.packetId = [](const void* p) { return callVirtual<int>(const_cast<void*>(p), 8); };
    b.runtimeId = [](void* a) { const auto* id = static_cast<std::int64_t*>(component(a, 0xFC0DBBB5, 8)); return id ? *id : 0; };
    b.actorPosition = [](void* a) { const auto* p = static_cast<Vec3*>(component(a, 0xE53C7221, 12)); return p ? *p : Vec3{}; };
    b.padDown = [](int) { return false; };
    b.gameKey = [](int k) { void* t = keyTable(); static constexpr int at[] = {0x540, 0x480, 0x500, 0x4C0, 0x3C0, 0x400, 0x440}; return t && k >= 0 && k < 7 ? boundKey(t, at[k]) : 0; };
    b.gameKeyHeld = [](int k) { const int v = sdk::backend().gameKey(k); return v > 0 && v < 256 && keys[v]; };
    b.sendKey = [](int k, bool down) { PostMessageA(window, down ? WM_KEYDOWN : WM_KEYUP, k, 0); };
    b.setBoolOption = [](int id, bool v) { if (void* o = option(id); isOption(o, 0)) field<bool>(o, 0x10) = v; };
    b.grabMouse = [] { if (void* m = field<void*>(instance, 0x1A8)) callVirtual<void>(m, 0x438); };
    b.releaseMouse = [] { if (void* m = field<void*>(instance, 0x1A8)) callVirtual<void>(m, 0x440); };   // 0x164aa0
    b.gameReady = true; b.findControl = findControl; b.chat = sendChat; b.toScreen = render::toScreen; b.labelHeight = render::labelHeight; b.hasHead = render::hasHead;
    b.playSound = [](int id) {                     // 0x16be20
        void* p = sdk::backend().localPlayer; void* l = p ? field<void*>(p, 0x1D8) : nullptr; if (l) callVirtual<void>(l, 0x5F0, id, field<void*>(p, 0x218), 1.0f, 1.0f);
    };
    b.playSoundFile = [data](const std::string& name, float volume) { sound::play(data / L"Audio" / name, volume); };
    b.pauseSoundFile = sound::pause;
    b.notify = [](const std::string& title, const std::string& text, float seconds) { note(title + " : " + text); const std::lock_guard g(gameLock); bubbles().push(title, text, seconds); };
    b.rebuildAllChunks = rebuildAll;
    b.rebuildChunk = [](int x, int y, int z) { if (void* c = coordinator()) field<Pending>(c, 0x88).try_emplace(Section{x, y, z}, SectionFlags{true, false}); };
    b.refreshGuiScale = [] {                       // 0x1983c0
        static const auto resize = reinterpret_cast<void (*)(void*, void*, const Vec2*, float)>(byGetter(0x1984F0)); const Vec2 one{1, 1};
        if (void* g = field<void*>(instance, 0x650); g && resize) resize(instance, static_cast<std::byte*>(g) + 0x40, &one, 0);
    };
    b.answerForm = [](int form, std::optional<int> button) {   // 0x35baf0
        Packet p; if (!create(0x65, p)) return;
        field<int>(p.p, 0x30) = form;
        if (button) { field<std::int64_t>(p.p, 0x38) = *button; field<std::uint8_t>(p.p, 0x40) = 1; field<std::uint8_t>(p.p, 0x48) = 1; } else field<std::uint16_t>(p.p, 0x50) = 0x100;
        send(p.p);
    };
    b.closeContainer = [](int window, int type) { Packet p; if (!create(0x2F, p)) return; field<std::uint8_t>(p.p, 0x30) = static_cast<std::uint8_t>(window); field<std::int8_t>(p.p, 0x31) = static_cast<std::int8_t>(type); field<std::uint8_t>(p.p, 0x32) = 0; send(p.p); };
    b.openInventory = [](BlockPos at) { Packet p; if (!create(0x2E, p)) return; field<std::uint16_t>(p.p, 0x30) = 0xFF00; field<BlockPos>(p.p, 0x34) = at; field<std::int64_t>(p.p, 0x40) = sdk::backend().localRuntimeId; deliver(p); };
    b.pathExists = [](const std::string& p) { std::error_code e; return std::filesystem::exists(p, e); };
    b.createFolder = [](const std::string& p) { std::error_code e; std::filesystem::create_directories(p, e); };
    b.writeFile = [](const std::string& path, const std::string& content, bool binary) { std::ofstream f(path, binary ? std::ios::binary : std::ios::out); f.write(content.data(), static_cast<std::streamsize>(content.size())); return f.good(); };
    b.packName = [](const std::string& folder) {   // 0x28d150: "pack.name" key of the language file
        static std::map<std::string, std::string> known; const auto [i, fresh] = known.try_emplace(folder);
        if (fresh) { std::ifstream f(std::filesystem::path(folder) / "texts" / "en_US.lang"); for (std::string l; std::getline(f, l);) if (l.starts_with("pack.name=")) { i->second = l.substr(10, l.find_first_of("\t\r#", 10) - 10); break; } }
        return i->second;
    };
    b.applyRenderDistance = [] { callVirtual<void>(instance, 0x628, 0xC5, 0x185EFD4574050BC5ull); };   // 0x198360
    b.clearItemRotations = [] {                    // 0x386600: clears a component table, like entt::storage::clear
        void* player = sdk::backend().localPlayer; void* reg = player ? field<void*>(player, 0x10) : nullptr; void* all = reg ? pool(reg, 0xEB873E36) : nullptr; if (!all) return;
        callVirtual<void>(all, 0x18); field<std::uint64_t>(all, 0x48) = field<std::uint8_t>(all, 0x40) == 2 ? 0 : 0x3FFFF; field<void*>(all, 0x28) = field<void*>(all, 0x20);
    };
    b.readImage = [](const std::string& path) -> std::optional<sdk::Image> {
        std::ifstream f(path, std::ios::binary); if (!f) return {};
        const std::vector<std::uint8_t> bytes(std::istreambuf_iterator<char>(f), {}); return picture::decode(bytes);
    };
    b.writeImage = [](const std::string& path, const sdk::Image& image) { std::error_code e; std::filesystem::create_directories(std::filesystem::path(path).parent_path(), e); return picture::savePng(path, image); };
    b.openFolder = [](const std::string& path) { return reinterpret_cast<std::intptr_t>(ShellExecuteA(nullptr, "open", path.c_str(), nullptr, nullptr, SW_SHOWNORMAL)) > 32; };
    b.gifFrame = [data](const std::string& file) -> std::string {   // 0x54300: one texture per frame
        struct Gif { std::vector<std::pair<std::string, int>> frames; int total = 0; }; static std::map<std::string, Gif> known; const auto [i, fresh] = known.try_emplace(file); Gif& g = i->second;
        if (fresh) for (const auto& f : picture::animation(data / L"Images" / L"BlockOverlay" / file)) {
            const std::string name = std::format("mario/gif/{}/{}", file, g.frames.size()); if (!render::addImage(name, f.image)) break;
            const int time = f.milliseconds > 0 ? f.milliseconds : 100; g.frames.emplace_back(name, time); g.total += time;
        }
        if (g.frames.empty()) return "";
        int t = static_cast<int>(now() % g.total); for (const auto& [name, time] : g.frames) { if (t < time) return name; t -= time; }
        return g.frames.back().first;
    };
    world::wire();
    b.clipboard = [](const std::string& s) {
        if (!OpenClipboard(nullptr)) return false;
        EmptyClipboard(); bool ok = false;
        if (const HGLOBAL h = GlobalAlloc(GMEM_MOVEABLE, s.size() + 1)) {
            if (void* p = GlobalLock(h)) { std::memcpy(p, s.c_str(), s.size() + 1); GlobalUnlock(h); ok = SetClipboardData(CF_TEXT, h) != nullptr; }
            if (!ok) GlobalFree(h);
        }
        CloseClipboard(); return ok;
    };
    auto& m = memory::backend();
    m.resolve = [](std::uint32_t rva) { return byGetter(rva); };
    m.allocate = [](std::uintptr_t at, std::size_t n) { return hook::allocateNear(reinterpret_cast<const void*>(at), n); };
    m.read = [](std::uintptr_t at, std::span<std::uint8_t> out) { if (inGame(at)) std::memcpy(out.data(), reinterpret_cast<const void*>(at), out.size()); };
    m.write = [](std::uintptr_t at, std::span<const std::uint8_t> in) {   // 0x51260
        DWORD old = 0; void* p = reinterpret_cast<void*>(at);
        if (!inGame(at)) return;                   // signature missing: null address, sometimes off by a few bytes
        if (!VirtualProtect(p, in.size(), PAGE_EXECUTE_READWRITE, &old)) return;
        std::memcpy(p, in.data(), in.size()); VirtualProtect(p, in.size(), old, &old); FlushInstructionCache(GetCurrentProcess(), p, in.size());
    };
}
// The original reads and writes OderSoClient\\Configs. Here everything written goes to OderSoClient\\reconstruit: the
// real client's configurations are copied there the first time, then only read.
void loadConfig(const std::filesystem::path& data) {
    std::error_code e; const auto own = data / L"reconstruit"; std::filesystem::create_directories(own / L"Configs", e);
    for (std::filesystem::directory_iterator i(data / L"Configs", e), end; !e && i != end; i.increment(e))
        if (i->path().extension() == L".conf") { std::error_code skip; std::filesystem::copy_file(i->path(), own / L"Configs" / i->path().filename(), std::filesystem::copy_options::skip_existing, skip); }
    { std::error_code skip; std::filesystem::copy_file(data / L"dodged.txt", own / L"dodged.txt", std::filesystem::copy_options::skip_existing, skip); }
    static_cast<HiveUtils*>(modules->find("HiveUtils"))->dodgedFile = (own / L"dodged.txt").string();
    sdk::backend().configFolder = own.string() + "\\";
    Config& c = Config::instance(); int broken = 0;
    c.guard = [&broken](Module& m, const char* what, const std::function<void()>& action) { if (!safely(action)) { fault(m, what); ++broken; } };
    globals().makeBackup = [] { Config::instance().backup(true); };
    safely([&] {                                   // 0x459bd0: the setting is read from the "default" configuration, then 0x44e230
        std::ifstream f(c.path("default"), std::ios::binary); const auto json = Json::parse(std::string(std::istreambuf_iterator<char>(f), {}));
        if (json) { GlobalSettings before; before.load(*json); if (before.configBackups) c.backup(false); }
    });
    safely([&] { c.load("default", true, false); });
    c.guard = [](Module& m, const char* what, const std::function<void()>& action) { if (!safely(action)) fault(m, what); };
    int n = 0; for (const auto& m : modules->modules) n += m->enabled;
    note(std::format("configuration loaded, {} modules enabled", n));
}
}

void run(void* dll) {
    wchar_t own[MAX_PATH]{}, exe[MAX_PATH]{}, local[MAX_PATH]{};
    GetModuleFileNameW(static_cast<HMODULE>(dll), own, MAX_PATH); GetModuleFileNameW(nullptr, exe, MAX_PATH);
    if (_wcsicmp(std::filesystem::path(exe).filename().c_str(), L"Minecraft.Windows.exe") != 0) return;
    GetEnvironmentVariableW(L"LOCALAPPDATA", local, MAX_PATH);
    scanAll(describe(GetModuleHandleW(nullptr)));
    attach(std::filesystem::path(own).replace_extension(L".log"), std::filesystem::path(local) / L"OderSoClient");
}
void attach(const std::filesystem::path& log, const std::filesystem::path& data) {
    logPath = log; { std::ofstream(logPath, std::ios::trunc); }
    { int n = 0; for (const auto& s : memory::signatures) n += byKey(s.key) != 0; note(std::format("{} signatures found out of {}", n, memory::signatures.size())); }
    clientSlot = ripTarget(byGetter(0x50A110), 3, 7); mouseDevice = ripTarget(byGetter(0x1661F0), 2, 6);
    if (!render::locate() || !clientSlot) { note("required addresses missing: unsupported game version, nothing is modified"); return; }
    bool ok = false;
    for (int i = 0; i < 600 && !ok; ++i) { if (!guarded([&] { ok = locateClient(); })) ok = false; if (!ok) Sleep(200); }
    if (!ok) { note("client not found, nothing is modified"); return; }

    wireBackend(data);
    modules = new ModuleManager; ModuleManager::instance = modules;   // never destroyed: a hook may still use them
    commands = new CommandManager; CommandManager::instance = commands;
    { const std::lock_guard g(gameLock); if (!safely([] { refresh(); })) { note("cannot read the game, nothing is modified"); return; } loadConfig(data); }
    running = true;

    install("HUD", callTarget(byKey(0x7c75240708be781aull)), hudDetour, reinterpret_cast<void**>(&hudOriginal));
    install("tick", byKey(0x5ed9e49b66a8e6abull), tickDetour, reinterpret_cast<void**>(&tickOriginal));
    install("keyboard", byKey(0x4257352f2ea355c2ull), windowDetour, reinterpret_cast<void**>(&windowOriginal));
    if (mouseDevice) install("mouse", byKey(0xe45346fd3a56e8eull), mouseDetour, reinterpret_cast<void**>(&mouseOriginal));
    install("world", callTarget(byKey(0x33d3a40a35990bfcull)), levelDetour, reinterpret_cast<void**>(&levelOriginal));
    install("attack", byKey(0x5c6905809e83f18aull), attackDetour, reinterpret_cast<void**>(&attackOriginal));
    install("chat", callTarget(byKey(0x1b6ce029daa0a061ull)), chatDetour, reinterpret_cast<void**>(&chatOriginal));
    install("focus loss", byKey(0xbe5eb2933fe9c4f3ull), unfocusDetour, reinterpret_cast<void**>(&unfocusOriginal));
    install("inventory opening", byKey(0xe379735505c6cbc2ull), inventoryDetour, reinterpret_cast<void**>(&inventoryOriginal));
    if (const std::uintptr_t table = ripTarget(byKey(0xe05abdc3e4e43a32ull), 3, 7); inGame(table)) {   // player virtual table, entry 24
        std::uintptr_t target = 0; guarded([&] { target = field<std::uintptr_t>(reinterpret_cast<void*>(table), 0xC0); });
        install("damage received", inCode(target) ? target : 0, hurtDetour, reinterpret_cast<void**>(&hurtOriginal));
    }
    std::uintptr_t send = 0;
    guarded([&] { if (void* s = field<void*>(instance, 0x1D0)) send = field<std::uintptr_t>(field<void*>(s, 0), 0x20); });
    install("packets sent", send, sendDetour, reinterpret_cast<void**>(&sendOriginal));
    install("tooltip", callTarget(byKey(0x84a236e6d7e916b5ull)), tooltipDetour, reinterpret_cast<void**>(&tooltipOriginal));
    guarded([&] { extras::install({client, mcGame, instance, &screenView, install, inCode, [](const char* what, const std::function<void()>& f) { session(what, f); }}); });
    int listening = 0; static constexpr auto detours = receivers(std::make_index_sequence<std::size(received)>{});
    for (std::size_t i = 0; i < std::size(received); ++i) {
        std::uintptr_t target = 0;
        guarded([&] { Packet p; if (create(received[i], p)) if (void* h = field<void*>(p.p, 0x20)) target = field<std::uintptr_t>(field<void*>(h, 0), 8); });
        if (inCode(target) && *reinterpret_cast<const std::uint8_t*>(target) != 0xE9) listening += hook::create(reinterpret_cast<void*>(target), reinterpret_cast<void*>(detours[i]), reinterpret_cast<void**>(&receiveOriginal[i]));   // already hooked: left as is
    }
    note(std::format("hook received packets    {} of {}", listening, std::size(received)));
    note(std::format("OderSo-reconstruit: {} to remove", sdk::keyName(globals().eject)));
    sdk::backend().notify("Notification", "src code on zvqf github", 5.0f);
    if (globals().injectNotification && sdk::backend().notify) {   // 0x452720
        const int menu = modules->find("ClickGui")->key;
        sdk::backend().notify("Notification", menu ? std::format("Injected OderSo! Press {} ingame to open the mod menu", sdk::keyName(menu)) : "Injected OderSo! The mod menu can be bound with .bind ClickGui <key>", 5.0f);
    }

    int before = 0;
    while (!sdk::backend().ejectRequested) {       // 0x4f3100: one measure per second
        Sleep(1000); const int n = frames; sdk::backend().fps = n - before; before = n;
    }
    ejecting = true;
    { const std::lock_guard g(gameLock); for (const auto& m : modules->modules) if (m->enabled) { m->enabled = false; safely([&] { m->onDisable(); }); } }
    extras::remove(); hook::removeAll();
    Sleep(300); { const std::lock_guard g(gameLock); safely([] { sound::pause(); render::forget(); world::forget(); }); }
    note("removed: the game has its original code back");
}
}
