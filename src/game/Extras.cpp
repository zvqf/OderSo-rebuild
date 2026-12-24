// Small hooks of the original DLL (0x50aee0): cursor, command suggestions, and the modules that only change a value
// computed by the game. The number after each detour is the address of the same function in the original DLL.
#define NOMINMAX
#include "Extras.h"
#include <algorithm>
#include <atomic>
#include <chrono>
#include <cmath>
#include <cstring>
#include <fstream>
#include <functional>
#include <map>
#include <random>
#include <span>
#include <string>
#include <string_view>
#include <vector>
#include "../commands/CommandManager.h"
#include "../core/GlobalSettings.h"
#include "../core/Memory.h"
#include "../core/ModuleManager.h"
#include "../modules/AntiSpam.h"
#include "../modules/BetterTooltips.h"
#include "../modules/BlockOutline.h"
#include "../modules/BossBar.h"
#include "../modules/Chat.h"
#include "../modules/CinematicCamera.h"
#include "../modules/ClickGui.h"
#include "../modules/CloudChanger.h"
#include "../modules/CustomCrosshair.h"
#include "../modules/DaysPlayed.h"
#include "../modules/DebugMenu.h"
#include "../modules/DynamicLighting.h"
#include "../modules/EntityCulling.h"
#include "../modules/FogColor.h"
#include "../modules/Freelook.h"
#include "../modules/Fullbright.h"
#include "../modules/GlintColor.h"
#include "../modules/GuiScaleChanger.h"
#include "../modules/HurtColor.h"
#include "../modules/ItemPhysics.h"
#include "../modules/MessageLogger.h"
#include "../modules/MotionBlur.h"
#include "../modules/Nametag.h"
#include "../modules/Nick.h"
#include "../modules/NightMode.h"
#include "../modules/NoAnimTextures.h"
#include "../modules/NoRender.h"
#include "../modules/PaperDoll.h"
#include "../modules/ParticleMultiplier.h"
#include "../modules/Position.h"
#include "../modules/Scoreboard.h"
#include "../modules/SnapLook.h"
#include "../modules/StickSensitivity.h"
#include "../modules/Subtitles.h"
#include "../modules/Swing.h"
#include "../modules/TNTTimer.h"
#include "../modules/TimeChanger.h"
#include "../modules/ViewModel.h"
#include "../modules/WeatherChanger.h"
#include "../modules/Zoom.h"
#include "../sdk/Game.h"
#include "Addresses.h"
#include "Entity.h"
#include "Render.h"
#include "World.h"
namespace game::extras {
namespace {
using u64 = std::uint64_t;
Context at{};
std::atomic<DWORD> renderThread{0};
void* levelContext = nullptr;                      // drawing context of the world, while the game draws it
std::int64_t now() { return std::chrono::duration_cast<std::chrono::milliseconds>(std::chrono::system_clock::now().time_since_epoch()).count(); }
template <class T> T& module(const char* name) { return static_cast<T&>(*ModuleManager::instance->find(name)); }
#define MODULE(T) ([]() -> T& { static T& m = module<T>(#T); return m; }())
void* player() { return callVirtual<void*>(at.instance, 0xF8); }
void* effect(void* actor, int id) {                // 0x1930f0
    void* list = actor ? component(actor, 0xE6A1B550, 0x18) : nullptr; if (!list) return nullptr;
    auto* from = field<std::byte*>(list, 0); const auto n = (field<std::byte*>(list, 8) - from) / 0x90;
    return id < n && field<int>(from, id * 0x90) != 0 ? from + id * 0x90 : nullptr;
}

// ---- Cursor ----------------------------------------------------------------------------------------------------
POINT savedCursor{};                               // global 0x978088
void (*grabOriginal)(void*, u64, u64); void (*showOriginal)(void*); void (*hideOriginal)(void*);
void grabDetour(void* self, u64 a, u64 b) {        // 0x53b8a0: the game asks for the cursor every frame
    if (!ModuleManager::instance->find("ClickGui")->enabled) grabOriginal(self, a, b);
}
void hideDetour(void* window) {                    // 0x53b970: replaces the game's function
    if (!field<bool>(window, 0x4B9)) { while (ShowCursor(FALSE) >= 0) {} SetCapture(field<HWND>(window, 0x3A0)); }
    field<bool>(window, 0x398) = true;
}
void showDetour(void* window) {                    // 0x53b9c0: same
    while (ShowCursor(TRUE) < 0) {}
    ClipCursor(nullptr); ReleaseCapture(); SetCursorPos(savedCursor.x, savedCursor.y);
    field<bool>(window, 0x398) = false;
}
#pragma pack(push, 2)
struct MouseAction { short x, y, dx, dy; std::uint8_t button; std::int8_t action; std::byte rest[10]; };
#pragma pack(pop)
static_assert(sizeof(MouseAction) == 0x14);
void* cursorOwner() { return field<void*>(at.client, 0x78); }   // 0x1636c0
HWND gameWindow() { void* w = field<void*>(at.client, 0x40); return w ? field<HWND>(w, 0xC8) : nullptr; }
std::uintptr_t mouseDevice = 0; bool screenJustChanged = false;
void reportCursor() {                              // tells the game where the cursor really is
    const HWND w = gameWindow(); POINT p{}; RECT r{}; GetCursorPos(&p); ScreenToClient(w, &p); GetClientRect(w, &r);
    if (!mouseDevice) mouseDevice = ripTarget(byGetter(0x1661F0), 2, 6);
    if (!mouseDevice) return;
    MouseAction a{}; a.x = static_cast<short>(p.x - r.left + 1); a.y = static_cast<short>(p.y - r.top + 1);
    field<std::vector<MouseAction>>(reinterpret_cast<void*>(mouseDevice), 0x18).push_back(a);
}

// ---- Command suggestions in the chat ---------------------------------------------------------------------------
struct Suggestion {                                // 0x80 bytes, read by the game's suggestion list
    std::string label, text, description;
    int matchAt = 0, matchLength = 0;
    u64 one = 1, two = 1, zero = 0;
};
#ifndef _DEBUG
static_assert(sizeof(Suggestion) == 0x80);
#endif
std::string lower(std::string s) { for (char& c : s) c = static_cast<char>(std::tolower(static_cast<unsigned char>(c))); return s; }
std::vector<std::string> split(const std::string& s) {   // 0x5bbe0: nothing gives nothing, a trailing space gives an empty argument
    std::vector<std::string> out; if (s.empty()) return out;
    out.emplace_back(); for (const char c : s) if (c == ' ') out.emplace_back(); else out.back() += c;
    return out;
}
Command* commandNamed(const std::string& name) {
    for (const auto& c : CommandManager::instance->commands) if (std::find(c->aliases.begin(), c->aliases.end(), name) != c->aliases.end()) return c.get();
    return nullptr;
}
std::vector<std::string> arguments(Command& c, const std::vector<std::string>& args) { try { return c.complete(args); } catch (const std::exception&) { return {}; } }
// Those that start with what is typed come first, then those that contain it.
template <class List, class Text, class Add> void matching(const List& list, const std::string& typed, Text&& text, Add&& add) {
    for (const auto& e : list) if (text(e).starts_with(typed)) add(e, 0);
    if (!typed.empty()) for (const auto& e : list) if (const auto i = text(e).find(typed); i != std::string::npos && i != 0) add(e, static_cast<int>(i));
}
std::vector<Suggestion> suggestionsFor(const std::string& typed) {
    std::vector<Suggestion> out; const auto space = typed.find(' ');
    if (space == std::string::npos) {
        struct Name { Command* c; std::string alias; }; std::vector<Name> names;
        for (const auto& c : CommandManager::instance->commands) { names.push_back({c.get(), c->name}); for (const auto& a : c->aliases) if (a != c->name) names.push_back({c.get(), a}); }
        const std::string word = lower(typed.substr(1));
        matching(names, word, [](const Name& n) -> const std::string& { return n.alias; }, [&](const Name& n, int i) {
            out.push_back({n.c->usage.empty() ? n.alias : n.alias + " " + n.c->usage, n.alias, n.alias == n.c->name ? n.c->description : "Alias of " + n.c->name, i, static_cast<int>(word.size())});
        });
        return out;
    }
    Command* c = commandNamed(lower(typed.substr(1, space - 1))); if (!c) return out;
    const auto args = split(lower(typed.substr(space + 1))); const std::string last = args.empty() ? std::string() : args.back();
    matching(arguments(*c, args), last, [](const std::string& s) { return lower(s); }, [&](const std::string& s, int i) { out.push_back({s, s, "", i, static_cast<int>(last.size())}); });
    return out;
}
struct Weak { void* object; void* control; };
void releaseWeak(Weak& w) { if (w.control && _InterlockedDecrement(&field<long>(w.control, 12)) == 0) callVirtual<void>(w.control, 8); }
Weak copyWeak(const Weak& w) { if (w.control) _InterlockedIncrement(&field<long>(w.control, 12)); return w; }
bool isCommand(const std::string* text) { return text && !text->empty() && (*text)[0] == sdk::backend().commandPrefix; }
void (*suggestOriginal)(void*, Weak*, std::string*);
void suggestDetour(void* self, Weak* owner, std::string* text) {   // 0x545790
    static const auto itemsOf = reinterpret_cast<void* (*)(void*)>(callTarget(byGetter(0x165C50)));                       // 0x165b30
    static const auto layoutOf = reinterpret_cast<void** (*)(void*, void**, Weak*)>(callTarget(byGetter(0x1697B0)));      // 0x1695e0
    static const auto show = reinterpret_cast<void (*)(void*, std::vector<Suggestion>*, void*, void*, bool, bool)>(callTarget(byGetter(0x169500)));   // 0x1693b0
    if (!isCommand(text) || !itemsOf || !layoutOf || !show || !owner->object) { suggestOriginal(self, owner, text); return; }
    auto *from = field<std::byte*>(self, 0x50), *to = field<std::byte*>(self, 0x58);
    for (auto* e = from; e != to; e += 0xA0) field<std::string>(e, 0) = std::string();
    field<std::byte*>(self, 0x58) = from;
    std::vector<Suggestion> list = suggestionsFor(*text);
    void* items = itemsOf(owner->object); void* key = items ? field<void*>(items, 0x10) : nullptr;
    Weak copy = copyWeak(*owner); void* layout = nullptr; layoutOf(self, &layout, &copy);
    if (layout) { show(self, &list, layout, key, true, false); callVirtual<void*>(layout, 0, 1); }
    releaseWeak(*owner);
}
void (*completeOriginal)(void*, Weak*, std::string*, int);
void completeDetour(void* self, Weak* owner, std::string* text, int mode) {   // 0x53e9c0: Tab key
    static const auto inputMode = reinterpret_cast<int (*)(void*)>(callTarget(byGetter(0x168B00)));   // 0x1689e0
    void* view = at.screenView ? *at.screenView : nullptr; void* box = view ? field<void*>(view, 0x40) : nullptr;
    if (isCommand(text) && box && inputMode && inputMode(field<void*>(at.instance, 0x1E0)) == 1)
        if (const auto list = suggestionsFor(*text); !list.empty()) {
            const auto space = text->rfind(' ');
            *text = (space == std::string::npos ? std::string(1, sdk::backend().commandPrefix) : text->substr(0, space + 1)) + list.front().text;
            field<bool>(box, 0xEAD) = true; field<std::string>(box, 0xD60) = *text;   // 0x15d2f0
            releaseWeak(*owner); return;
        }
    completeOriginal(self, owner, text, mode);
}

// ---- Camera ----------------------------------------------------------------------------------------------------
// Rotations are stored as x, w, y, z.
Vec2 anglesOf(const float* q) { return {2 * std::atan2(q[2], q[1]) * 57.295776f, 2 * std::atan2(q[3], q[1]) * 57.295776f}; }   // 0x52560
void rotationOf(Vec2 a, float* q) {                // 0x52470
    const float x = a.x * 0.017453292f * 0.5f, y = a.y * 0.017453292f * 0.5f, cx = std::cos(x), sx = std::sin(x), cy = std::cos(y), sy = std::sin(y);
    q[0] = -sx * sy; q[1] = cx * cy; q[2] = sx * cy; q[3] = cx * sy;
}
void (*cameraOriginal)(void*, void*, void*);
void cameraDetour(void* camera, void* a, void* b) {   // 0x52bd70
    auto& look = MODULE(Freelook); float* q = &field<float>(camera, 0x30); sdk::backend().savedRotation = anglesOf(q);
    if (!look.enabled) { cameraOriginal(camera, a, b); return; }
    float before[4]; std::copy_n(q, 4, before);
    Vec2 r = look.savedPlayerRotation;
    if (look.perspective.selected == 1) { r.x = -r.x; r.y += 180; if (r.y >= 180) r.y -= 360; }
    rotationOf(r, q); cameraOriginal(camera, a, b); std::copy_n(before, 4, q);
}
int (*perspectiveOriginal)(void*);
int perspectiveDetour(void* self) {                // 0x536c70
    if (MODULE(Freelook).enabled) return MODULE(Freelook).perspective.selected == 0 ? 1 : 2;
    if (MODULE(SnapLook).enabled) return MODULE(SnapLook).mode.selected == 0 ? 2 : 1;
    return perspectiveOriginal(self);
}
float (*fovOriginal)(void*, float, int);
float fovDetour(void* self, float a, int b) {      // 0x52dfb0
    float fov = fovOriginal(self, a, b);
    if (MODULE(Zoom).enabled) fov *= MODULE(Zoom).current;
    return MODULE(MotionBlur).value = fov;
}
void (*turnOriginal)(void*, Vec2*);
void turnDetour(void* self, Vec2* by) {            // 0x524040: zoom sensitivity, then smooth camera
    auto& zoom = MODULE(Zoom); auto& cinematic = MODULE(CinematicCamera);
    static Vec2 rest{}; static std::int64_t last = now();
    Vec2 turn = *by; if (zoom.enabled && zoom.adjustCameraSensitivity) { turn.x *= 2 * zoom.current; turn.y *= 2 * zoom.current; }
    const std::int64_t t = now(), passed = t - last; last = t;
    if (!cinematic.enabled && (!zoom.enabled || !zoom.smoothCamera || zoom.disabling)) { rest = {}; turnOriginal(self, &turn); return; }
    const float strength = zoom.enabled && zoom.smoothCamera ? zoom.cameraSensitivityMultiplier : cinematic.sensitivityMultiplier;
    void* a = field<void*>(at.instance, 0xE00); void* list = a ? field<void*>(a, 0x348) : nullptr; void* o = list ? field<void*>(list, 0x10 + 8 * 0x2F) : nullptr;
    const float value = o && field<void*>(o, 8) && field<int>(field<void*>(o, 8), 0x1D4) == 2 ? field<float>(o, 0x18) : 0.0f;
    const float slow = value / (static_cast<float>(passed) / 13.0f * strength);
    turnOriginal(self, &rest);
    rest = {rest.x - rest.x / slow + turn.x / slow, rest.y - rest.y / slow + turn.y / slow};
}

// ---- World: sky, fog, weather, time, light ---------------------------------------------------------------------
Color rainbow(float a) {
    const float h = std::fmod(static_cast<float>(static_cast<int>(now() % 3000)) / 3000.0f, 1.0f) * 6, part = h - std::floor(h), down = 1 - part * 0.5f, up = 1 - (1 - part) * 0.5f;
    switch (static_cast<int>(h)) {
        case 0: return {1, up, 0.5f, a}; case 1: return {down, 1, 0.5f, a}; case 2: return {0.5f, 1, up, a};
        case 3: return {0.5f, down, 1, a}; case 4: return {up, 0.5f, 1, a}; default: return {1, 0.5f, down, a};
    }
}
Color chosenFog() { auto& m = MODULE(FogColor); return m.rainbow ? rainbow(1) : m.color; }   // 0x2e0650
// Current matrix of the game's stack (0x174600: instance + 0x360).
float* topMatrix(bool changed) {
    std::byte* s = static_cast<std::byte*>(at.instance) + 0x360; const u64 count = field<u64>(s, 0x60); if (!count) return nullptr;
    if (changed) field<bool>(s, 0x78) = true;
    return field<float**>(s, 0x48)[(count + field<u64>(s, 0x58) - 1) & (field<u64>(s, 0x50) - 1)];
}
void (*cloudsOriginal)(void*);
void cloudsDetour(void* clouds) {                  // 0x5213d0
    auto& m = MODULE(CloudChanger); if (!m.enabled) { cloudsOriginal(clouds); return; }
    if (m.disable_) return;
    void* tint = field<void*>(clouds, 0x18); float* matrix = topMatrix(true); if (!tint || !matrix) { cloudsOriginal(clouds); return; }
    const Color before = field<Color>(tint, 0xA8); float saved[16]; std::copy_n(matrix, 16, saved);
    if (m.changeColors) { Color c = m.rainbow ? rainbow(m.opacity) : m.color; c.a = m.opacity; field<Color>(tint, 0xA8) = c; }   // 0x3c8330
    if (m.changeHeight) for (int i = 0; i < 4; ++i) matrix[12 + i] += matrix[4 + i] * m.heightModifier;
    cloudsOriginal(clouds); topMatrix(true); std::copy_n(saved, 16, matrix); field<Color>(tint, 0xA8) = before;
}
void (*skyboxOriginal)(void*, void*, void*, void*, void**);
void skyboxDetour(void* a, void* b, void* c, void* d, void** material) {   // 0x51c550
    if (globals().skyboxFix && material && *material && field<std::string>(*material, 0x18) == "cubemap") if (float* matrix = topMatrix(false)) matrix[13] = 0;
    skyboxOriginal(a, b, c, d, material);
}
using ColourFunction = Color* (*)(void*, Color*, void*, float); ColourFunction skyOriginal, fogOriginal;
template <ColourFunction& original> Color* skyColour(void* self, Color* out, void* a, float b) {   // 0x517a20 and 0x524570
    if (MODULE(NightMode).enabled) *out = {0, 0, 0.2f, 1};
    else if (MODULE(FogColor).enabled) *out = chosenFog();
    else if (!MODULE(WeatherChanger).enabled) return original(self, out, a, b);
    else *out = MODULE(WeatherChanger).weather.selected == 0 ? Color{0.671f, 0.824f, 1, 1} : Color{0.4f, 0.4f, 0.4f, 1};
    return out;
}
float (*timeOriginal)(void*, int, float);
float timeDetour(void* self, int time, float a) {  // 0x524820: only for what is drawn
    if (renderThread != GetCurrentThreadId()) return timeOriginal(self, time, a);
    if (MODULE(NightMode).enabled) return 0.5f;
    if (auto& m = MODULE(TimeChanger); m.enabled) {
        if (m.realLifeTime) {                      // 0x21e2e0
            SYSTEMTIME t; GetLocalTime(&t);
            time = (t.wHour * 1000 + static_cast<int>((t.wMinute * 60 + t.wSecond) / 3.6f) + 18000) % 24000;
        } else if (m.customTimePassageSpeed) { if (m.currentTime != -1) time = m.currentTime; }
        else { time = m.time; a = 0; }
    }
    return timeOriginal(self, time, a);
}
void (*fogDistanceOriginal)(void*);
void fogDistanceDetour(void* renderer) {           // 0x51c060
    fogDistanceOriginal(renderer); void* p = player();
    if (auto& m = MODULE(NoRender); p && m.enabled && m.fog && !effect(p, 0x1E) && !effect(p, 0xF)) field<float>(renderer, 0x43C) = field<float>(renderer, 0x440) = 1000;
}
void (*rainOriginal)(void*, void*);
void rainDetour(void* renderer, void* a) {         // 0x52bf20
    void* w = field<void*>(renderer, 0x958);
    if (!MODULE(WeatherChanger).enabled || !w) { rainOriginal(renderer, a); return; }
    float& rain = field<float>(w, 0x2AA0); const float before = rain;
    rain = MODULE(WeatherChanger).weather.selected == 1 ? 1.0f : 0.0f; rainOriginal(renderer, a); rain = before;
}
void* (*atmosphereOriginal)(void*, void*, void*, void*);
void* atmosphereDetour(void* a, void* b, void* c, void* d) {   // 0x52e140
    void* s = atmosphereOriginal(a, b, c, d); auto& m = MODULE(WeatherChanger); if (!s || !m.enabled) return s;
    const int kind = m.weather.selected;
    field<Color>(s, 0x18) = kind == 0 ? Color{0.671f, 0.824f, 1, 1} : Color{0.4f, 0.4f, 0.4f, 1};
    field<Color>(s, 0x28) = kind == 0 ? Color{0.469f, 0.66f, 1, 1} : Color{0.5f, 0.5f, 0.5f, 1};
    field<float>(s, 0x31AC) = kind == 1 ? m.intensity : 0.0f; field<float>(s, 0x31B0) = kind == 0 || kind == 1 ? 0.0f : m.intensity;
    return s;
}
u64 (*weatherOriginal)(void*);
u64 weatherDetour(void* renderer) {                // 0x53a340
    auto& m = MODULE(WeatherChanger); void* p = m.enabled ? player() : nullptr;
    void* dimension = p ? field<void*>(p, 0x1C8) : nullptr; void* weather = dimension ? field<void*>(dimension, 0x1E8) : nullptr; void* w = field<void*>(renderer, 0x958);
    if (!weather || !w) return weatherOriginal(renderer);
    const float before = field<float>(weather, 0x38); field<float>(weather, 0x38) = m.weather.selected ? 1.0f : 0.0f;
    const auto apply = [&] {
        const int kind = m.weather.selected; if (kind < 0 || kind > 2) return;
        field<float>(w, 0x2C4) = field<float>(w, 0x2C8) = kind == 1 ? m.intensity : 0.0f; field<float>(w, 0x2CC) = field<float>(w, 0x2D0) = kind == 2 ? m.intensity : 0.0f;
    };
    apply(); const u64 r = weatherOriginal(renderer); apply(); field<float>(weather, 0x38) = before; return r;
}
std::uint8_t* (*lightOriginal)(void*, void*, const BlockPos*);
std::uint8_t* lightDetour(void* self, void* out, const BlockPos* block) {   // 0x536870
    std::uint8_t* light = lightOriginal(self, out, block); auto& m = MODULE(DynamicLighting); if (!m.enabled || !m.lit) return light;
    void* p = player(); const auto* where = p ? field<Vec3*>(p, 0x218) : nullptr; if (!where) return light;   // Actor_getPosition
    const int x = static_cast<int>(std::floor(where->x)) - block->x, y = static_cast<int>(std::floor(where->y)) - block->y, z = static_cast<int>(std::floor(where->z)) - block->z;
    if (const int level = static_cast<int>(m.level - std::sqrt(static_cast<float>(x * x + y * y + z * z))); level >= 0) light[1] = std::max(light[1], static_cast<std::uint8_t>(level & 15));
    return light;
}
void (*lightTextureOriginal)(void*, void*, void**);
void lightTextureDetour(void* self, void* a, void** settings) {   // 0x53af70
    if (auto& m = MODULE(Fullbright); m.enabled && field<std::uint8_t>(settings, 8) == 3) { field<bool>(*settings, 0) = true; field<float>(*settings, 4) = m.gamma; }
    lightTextureOriginal(self, a, settings);
}
float (*gammaOriginal)(void*);
float gammaDetour(void* options) { return MODULE(Fullbright).enabled ? MODULE(Fullbright).gamma : gammaOriginal(options); }   // 0x53b790
void (*animateOriginal)(void*, void*, void*);
void animateDetour(void* a, void* b, void* c) {    // 0x51adf0
    if (auto& m = MODULE(NoAnimTextures); m.enabled) {
        static std::int64_t last = 0; if (!m.throttleUpdates || m.updatesPerSecond <= 0 || now() - last < 1000 / m.updatesPerSecond) return;
        last = now();
    }
    animateOriginal(a, b, c);
}
void (*particleOriginal)(void*, void*, void*, u64);
void particleDetour(void* self, void* a, void* effectInfo, u64 b) {   // 0x51c200: critical hits only
    if (auto& m = MODULE(ParticleMultiplier); (field<std::uint8_t>(effectInfo, 0x38) & 0xFE) == 4 && m.enabled) { for (int i = 0; i < m.multiplier; ++i) particleOriginal(self, a, effectInfo, b); return; }
    particleOriginal(self, a, effectInfo, b);
}

// ---- Entities and items ----------------------------------------------------------------------------------------
bool hurt(void* actor) { return field<std::int16_t>(actor, 0x19C) >= 1 || (field<std::int16_t*>(actor, 0x418) && *field<std::int16_t*>(actor, 0x418) >= 1); }
Color hurtColour() { auto& m = MODULE(HurtColor); Color c = m.rainbow ? m.rainbowColor : m.color; c.a = m.opacity; return c; }
Color* (*overlayOriginal)(void*, void*, void*);
Color* overlayDetour(void* self, void* a, void* context) {   // 0x5191a0
    Color* c = overlayOriginal(self, a, context); void* actor = MODULE(HurtColor).enabled ? field<void*>(context, 0x38) : nullptr;
    if (actor && field<std::uint32_t>(actor, 0x210) & 2 && hurt(actor)) *c = hurtColour();
    return c;
}
thread_local bool drawingArmor = false;            // global 0x972eed
void (*armorOriginal)(void*, void*, int*, void*);
void armorDetour(void* self, void* a, int* slot, void* b) { drawingArmor = *slot < 5; armorOriginal(self, a, slot, b); drawingArmor = false; }   // 0x524440
using ItemDraw = void (*)(void*, void*, void*, Color*, u64, u64, void*, u64, u64, u64, u64, u64, u64, u64, u64, u64); ItemDraw itemOriginal;
void itemDetour(void* self, void* a, void* actor, Color* colour, u64 b, u64 c, void* glint, u64 d, u64 e, u64 f, u64 g, u64 h, u64 i, u64 j, u64 k, u64 l) {   // 0x51b7e0
    Color tint = *colour;
    if (drawingArmor && actor && MODULE(HurtColor).enabled && MODULE(HurtColor).armor && hurt(actor)) tint = hurtColour();
    if (MODULE(GlintColor).enabled) glint = &MODULE(GlintColor).applied;
    itemOriginal(self, a, actor, &tint, b, c, glint, d, e, f, g, h, i, j, k, l);
}
using GlintDraw = void (*)(void*, void*, void*, void*, void*, u64, u64, u64, u64, u64, u64, u64); GlintDraw glintOriginal;
void glintDetour(void* self, void* a, void* b, void* c, void* glint, u64 d, u64 e, u64 f, u64 g, u64 h, u64 i, u64 j) {   // 0x52d210
    glintOriginal(self, a, b, c, MODULE(GlintColor).enabled ? &MODULE(GlintColor).applied : glint, d, e, f, g, h, i, j);
}
void (*swingOriginal)(void*);
void swingDetour(void* actor) {                    // 0x53b3d0
    swingOriginal(actor); auto& m = MODULE(Swing); if (!m.enabled || !m.customAttackSwingSpeed || !m.swinging) return;
    float speed = 1;
    if (!m.ignoreEffects) {
        void *haste = effect(actor, 3), *conduit = effect(actor, 0x1A), *fatigue = effect(actor, 4);
        const int fast = std::max(haste ? field<int>(haste, 0x20) + 1 : 0, conduit ? field<int>(conduit, 0x20) + 1 : 0);
        if (fast) speed = 6.0f - static_cast<float>(fast);   // as in the original, not divided
        else if (fatigue) speed = 1.0f / static_cast<float>(field<int>(fatigue, 0x20) * 2 + 8) / 0.16666667f;
    }
    m.swingTicks += std::clamp(speed * m.swingSpeed, 0.001f, 1.0f);
    if (m.swingTicks >= 1) { m.swingTicks = 0; m.swinging = false; field<float>(actor, 0x40C) = 0; field<bool>(actor, 0x434) = false; }
    else field<float>(actor, 0x40C) = m.swingTicks;
}

// ---- Interface -------------------------------------------------------------------------------------------------
void (*guiScaleOriginal)(void*, u64, u64, u64);
void guiScaleDetour(void* gui, u64 a, u64 b, u64 c) {   // 0x514f30
    guiScaleOriginal(gui, a, b, c); auto& m = MODULE(GuiScaleChanger); if (!m.enabled) return;
    const float s = m.round ? std::trunc(m.scale + std::copysign(0.49999997f, m.scale)) : m.scale; const Vec2 size = field<Vec2>(gui, 0x48);
    field<float>(gui, 0x5C) = s; field<float>(gui, 0x60) = 1 / s; field<Vec2>(gui, 0x50) = {size.x / s, size.y / s};
}
bool hideWorldInfo() { return player() && field<bool>(at.mcGame, 0x1E8) && MODULE(DebugMenu).enabled && MODULE(DebugMenu).worldInformation; }
using Flag = u64 (*)(void*); Flag positionOriginal, daysOriginal, worldScreenOriginal;
u64 positionDetour(void* s) { return hideWorldInfo() ? 0 : positionOriginal(s); }   // 0x519310
u64 daysDetour(void* s) { return hideWorldInfo() ? 0 : daysOriginal(s); }           // 0x51bef0
u64 worldScreenDetour(void* s) {                   // 0x53b070
    const u64 r = worldScreenOriginal(s); if (r & 0xFF) return r;
    const std::string& name = sdk::backend().screenName; return name.empty() || name == "screen_world_controls_and_settings";
}
u64 (*hotbarTextOriginal)(void*, void*, void*);
u64 hotbarTextDetour(void* self, void* a, void* b) {   // 0x51c7f0
    if (auto& m = MODULE(BetterTooltips); m.enabled) {
        if (m.hotbarTooltips.selected == 1) { if (void* g = field<void*>(at.instance, 0x650)) field<std::string>(g, 0xE0).clear(); }
        else if (m.hotbarTooltips.selected == 2) return 0;
    }
    return hotbarTextOriginal(self, a, b);
}
void (*dollOriginal)(void*, void*, void*, void*);
void dollDetour(void* a, void* b, void* c, void* d) { if (!MODULE(PaperDoll).enabled || !MODULE(PaperDoll).disable_) dollOriginal(a, b, c, d); }   // 0x539780
struct Value { union { double number; void* map; }; std::uint8_t type; };
struct NameLess { bool operator()(const char* a, const char* b) const { return std::strcmp(a, b) < 0; } };
void (*chatScaleOriginal)(void*);
void chatScaleDetour(void* properties) {           // 0x539880
    chatScaleOriginal(properties); auto& m = MODULE(Chat); if (!m.enabled || m.scale == 1.0f || field<std::uint8_t>(properties, 0x10) != 7) return;
    void* tree = field<void*>(properties, 8); void* head = tree ? field<void*>(tree, 0) : nullptr; if (!head) return;
    std::vector<void*> todo{field<void*>(head, 8)};   // nodes of a std::map: left, parent, right, nil flag at 0x19
    while (!todo.empty()) {
        void* n = todo.back(); todo.pop_back(); if (!n || field<bool>(n, 0x19)) continue;
        if (const char* name = field<const char*>(n, 0x20); name && std::strcmp(name, "$chat_font_scale_factor") == 0 && field<std::uint8_t>(n, 0x30) == 3) { field<double>(n, 0x28) = m.scale; return; }
        todo.push_back(field<void*>(n, 0)); todo.push_back(field<void*>(n, 0x10));
    }
}
void (*chatSentOriginal)(void*);
void chatSentDetour(void* self) {                  // 0x53a1d0: "Stay", the call that closes the chat is skipped
    const std::uintptr_t close = globals().chatBehavior.selected == 1 ? byGetter(0xBFC30) : 0;
    if (!close) { chatSentOriginal(self); return; }
    std::uint8_t code[6]; memory::backup(close, code); memory::nop(close, 6); chatSentOriginal(self); memory::patch(close, code);
}
void (*presentOriginal)(void*, void*, void*, void*); bool syncPatched = false;
void setSync(bool off) {                           // 0xbf8f0 and 0xbfa90
    static const std::uint8_t disabled[] = {0x00, 0x08}, normal[] = {0x02, 0x00};
    if (const std::uintptr_t p = byGetter(0xBF9B0); p && off != syncPatched) { memory::patch(p + 4, off ? disabled : normal); syncPatched = off; }
}
void presentDetour(void* a, void* b, void* resolution, void* c) {   // 0x51b050
    if (globals().noVSync) field<std::uint8_t>(resolution, 0x2D) |= 8;
    setSync(globals().noVSync); presentOriginal(a, b, resolution, c);
}

// ---- World drawing and entities, second part -------------------------------------------------------------------
void* option(int id) {                             // 0x18ea90 then 0x166780
    void* a = field<void*>(at.instance, 0xE00); void* list = a ? field<void*>(a, 0x348) : nullptr; return list ? field<void*>(list, 0x10 + 8ull * id) : nullptr;
}
int optionType(void* o) { return o && field<void*>(o, 8) ? field<int>(field<void*>(o, 8), 0x1D4) : -1; }
// The game keeps its matrices in a std::deque<float[16]>; a detour changes the top one and puts it back.
struct Matrix {
    std::byte* stack; float* m = nullptr; float before[16]{};
    explicit Matrix(void* s) : stack(static_cast<std::byte*>(s)) {
        if (const u64 count = stack ? field<u64>(stack, 0x60) : 0) m = field<float**>(stack, 0x48)[(count + field<u64>(stack, 0x58) - 1) & (field<u64>(stack, 0x50) - 1)];
        if (m) { std::copy_n(m, 16, before); field<bool>(stack, 0x78) = true; }
    }
    ~Matrix() { if (m) { std::copy_n(before, 16, m); field<bool>(stack, 0x78) = true; } }
    Matrix(const Matrix&) = delete; Matrix& operator=(const Matrix&) = delete;
    void translate(float x, float y, float z) { for (int i = 0; i < 4; ++i) m[12 + i] += x * m[i] + y * m[4 + i] + z * m[8 + i]; }
    void scale(float x, float y, float z) { for (int i = 0; i < 4; ++i) { m[i] *= x; m[4 + i] *= y; m[8 + i] *= z; } }
    void rotate(int axis, float degrees) {         // around one axis, in the current space
        const float r = degrees * 0.01745329f, c = std::cos(r), s = std::sin(r); float *a = m + 4 * ((axis + 1) % 3), *b = m + 4 * ((axis + 2) % 3);
        for (int i = 0; i < 4; ++i) { const float u = a[i], v = b[i]; a[i] = c * u + s * v; b[i] = c * v - s * u; }
    }
};
void* gameStack() { return static_cast<std::byte*>(at.instance) + 0x360; }

void (*handOriginal)(void*, void*, void*, u64);
void handDetour(void* self, void* context, void* a, u64 flags) {   // 0x52c9c0
    auto& m = MODULE(ViewModel); if (!m.enabled || !(flags & 1)) { handOriginal(self, context, a, flags); return; }
    void* screen = field<void*>(context, 0x28); Matrix top(screen ? field<void*>(screen, 0x18) : nullptr);
    if (top.m) {
        if (m.swapHands) { for (int i = 0; i < 4; ++i) top.m[i] = -top.m[i]; std::memcpy(&m._unk84, top.m, 64); }
        if (m.translate) top.translate(m.translatex, m.translatey, m.translatez);
        if (m.scale) top.scale(m.scalex, m.scaley, m.scalez);
        if (m.rotate) { top.rotate(0, m.axisx); top.rotate(1, m.axisy); top.rotate(2, m.axisz); }
    }
    handOriginal(self, context, a, flags);
}

bool tagShadow = false;                            // global 0x978745
void (*nametagOriginal)(void*, void*, void*, void*, void*);
void nametagDetour(void* a, void* b, void* tag, void* c, void* d) {   // 0x519e90
    auto& m = MODULE(Nametag);
    if (m.enabled) {
        if (m.customTextColor) field<Color>(tag, 0x40) = m.textColor;
        if (m.customBackgroundColor && !m.noBackground) field<Color>(tag, 0x30) = m.backgroundColor;
        if (m.adjustYOffset) field<float>(tag, 0x54) += m.yOffset;
    }
    tagShadow = m.enabled && m.textShadow; nametagOriginal(a, b, tag, c, d); tagShadow = false;
}

// Rotation of a dropped item. The original stores it in an EnTT component of its own (0xeb873e36); here a map holds it.
struct Tumble { float angle[3]; int way[3]; float pause; float from[3], to[3]; bool settling = false; float progress = 0; };
std::map<std::pair<void*, std::uint32_t>, Tumble> tumbles;
Tumble& tumbleOf(void* item, bool onGround) {
    const std::pair key{field<void*>(item, 0x10), field<std::uint32_t>(item, 0x18)};
    if (const auto i = tumbles.find(key); i != tumbles.end()) return i->second;
    if (tumbles.size() > 4096) tumbles.clear();
    static std::mt19937 random{std::random_device{}()}; const auto pick = [](int a, int b) { return std::uniform_int_distribution<int>(a, b)(random); };
    Tumble t{}; for (float& a : t.angle) a = static_cast<float>(pick(0, 359));
    t.way[0] = pick(0, 1) ? 1 : -1; t.way[1] = pick(0, 1) ? 1 : -1; t.way[2] = pick(0, 1) ? 1 : -1; t.pause = onGround ? 0.0f : 0.5f;
    return tumbles.emplace(key, t).first->second;
}
bool grounded(void* actor) { return hasComponent(actor, 0xC29078A0); }   // 0x1929a0
void tumble(ItemPhysics& m, void** item, Matrix& top) {   // 0x36e9d0
    void* actor = *item; const bool ground = grounded(actor); Tumble& t = tumbleOf(actor, ground);
    const float fps = static_cast<float>(std::max(1, sdk::backend().fps)), step = m.speed / fps;
    t.pause = std::max(0.0f, t.pause - 0.5f / fps);
    if (!ground || t.pause > 0) { const float by[3] = {m.xMul, m.yMul, m.zMul}; for (int i = 0; i < 3; ++i) t.angle[i] = std::fmod(static_cast<float>(t.way[i]) * step * by[i] + t.angle[i] + 360, 360.0f); }
    float shown[3] = {t.angle[0], t.angle[1], t.angle[2]};
    if (ground && t.pause == 0 && !m.preserveRotation && (t.way[0] || (t.way[1] && t.way[2]))) {
        const bool block = field<void*>(actor, 0x3C8) != nullptr;   // a block lies flat on any face, an item on its side
        if (!m.smoothRotations) { shown[0] = block ? 0.0f : 90.0f; shown[block ? 2 : 1] = 0; }
        else {
            if (!t.settling) {
                std::copy_n(t.angle, 3, t.from); t.settling = true;
                t.to[0] = block ? (t.angle[0] < 180 ? 0.0f : 360.0f) : (t.angle[0] < 270 ? 90.0f : 450.0f);
                for (int i = 1; i < 3; ++i) t.to[i] = t.angle[i] < 180 ? 0.0f : 360.0f;
            }
            t.progress += 2 * sdk::backend().deltaTime; const float k = std::clamp(t.progress, 0.0f, 1.0f);
            const int still = block ? 1 : 2;       // this angle is kept
            for (int i = 0; i < 3; ++i) if (i != still) t.angle[i] = std::lerp(t.from[i], t.to[i], k);
            if (t.progress >= 1) { for (int i = 0; i < 3; ++i) { t.way[i] = 0; if (i != still) t.angle[i] = 0; } if (!block) t.angle[0] = 90; }
            std::copy_n(t.angle, 3, shown);
        }
    }
    const float* where = reinterpret_cast<const float*>(item + 2);
    top.translate(where[0], where[1] + t.pause, where[2]); for (int i = 0; i < 3; ++i) top.rotate(i, shown[i]);
}
void* (*droppedOriginal)(void*, void*, void**);
void* droppedDetour(void* self, void* a, void** item) {   // 0x52c300
    if (auto& m = MODULE(NoRender); m.enabled && m.items) return &m;
    auto& m = MODULE(ItemPhysics); if (!m.enabled) tumbles.clear(); if (!m.enabled || !item || !*item || field<bool>(*item, 0x460)) return droppedOriginal(self, a, item);
    field<bool>(*item, 0x460) = true; void* r;
    { Matrix top(gameStack()); if (top.m) tumble(m, item, top); r = droppedOriginal(self, a, item); }
    field<bool>(*item, 0x460) = false; return r;
}

void (*tntOriginal)(void*);
void tntDetour(void* actor) {                      // 0x536e20
    static const auto rename = reinterpret_cast<void (*)(void*, const std::string&)>(byGetter(0x192B60));   // 0x192a50
    auto& m = MODULE(TNTTimer); auto* shown = static_cast<bool*>(component(actor, 0x97D981A9, 2));   // second byte: name always visible
    if (!m.enabled) {
        void* entry = nullptr;
        if (rename && synched(actor, 4, 4, entry) && !field<std::string>(entry, 0x10).empty()) { rename(actor, std::string()); if (shown) shown[1] = false; }
    } else if (const int* fuse = static_cast<int*>(component(actor, 0xEBB59495, 0x30)); fuse && rename) {
        rename(actor, (m.timeOnly ? "" : "Time: ") + std::to_string(*fuse / 20 + 1)); if (shown) shown[1] = true;
    }
    tntOriginal(actor);
}

u64 (*outlineOriginal)(void*, void*, u64, u64);
u64 outlineDetour(void* self, void* a, u64 b, u64 c) {   // 0x526e70: the game asks whether it must outline the targeted block
    const u64 r = outlineOriginal(self, a, b, c); auto& m = MODULE(BlockOutline); if (!(r & 0xFF)) return 0;
    if (!m.enabled || !levelContext || !render::ready()) return 1;
    if (!m.outline && !m.overlay) return 0;
    at.session("BlockOutline", [&] {
        void* p = player(); if (!p) return;
        render::setGame(at.instance, at.mcGame); render::beginLevel(levelContext); render::loadMaterials(); world::readTarget(p);
        if (const auto& box = sdk::backend().targetBox) {   // 0x4d57f0
            Color over = m.rainbow ? rainbow(1) : m.overlayColor, line = m.rainbow ? rainbow(1) : m.outlineColor; over.a = m.overlayOpacity; line.a = m.outlineOpacity;
            render::outlineBlock(*box, m.showThroughBlocks, m.overlay ? &over : nullptr, m.outline ? &line : nullptr, m.outline ? m.outlineSize : 0.0f);
        }
    });
    render::finish(); return 0;
}

// Keeps the entities that can be seen. 0x539bb0, 0x2c00b0 and 0x1491e0
struct Entry { void* a; void* b; void* actor; };
bool clear(const Vec3& from, const Vec3& to, void* region) {   // 0x196850: nothing opaque between the two points
    static const std::function<bool(void*, void*, bool)> opaque = [](void* where, void* block, bool flag) {   // 0x196110
        void* type = field<void*>(block, 0x68); if (!type || field<std::int16_t>(type, 0x17E) == 0) return false;
        void* material = field<void*>(type, 0x28); const int kind = field<int>(material, 0);
        if (static_cast<unsigned>(kind - 7) < 0x12 && (0x23A1F >> (kind - 7)) & 1) return false;
        if (kind == 13 || !field<bool>(material, 8)) return false;
        for (const std::size_t slot : {0x130, 0xD0, 0xD8, 0xE0}) if (callVirtual<bool>(type, slot)) return false;
        float raw[6]{}; callVirtual<void*>(type, 0x58, block, static_cast<float*>(raw));
        if (!(raw[0] == raw[3] && raw[1] == raw[4] && raw[2] == raw[5]) && (raw[3] - raw[0] < 0.7f || raw[4] - raw[1] < 0.7f || raw[5] - raw[2] < 0.7f)) return false;
        return callVirtual<bool>(type, 0x220, where, block, flag);
    };
    alignas(16) std::byte hit[0x100]{};
    callVirtual<void*>(region, 0x198, static_cast<void*>(hit), &from, &to, false, false, 0x46, true, false, nullptr, &opaque, false);
    const bool free = field<int>(hit, 0x18) != 0;
    if (void* control = field<void*>(hit, 0x40)) if (_InterlockedDecrement(&field<long>(control, 12)) == 0) callVirtual<void>(control, 8);
    return free;
}
bool worthDrawing(EntityCulling& m, void* actor, void* region) {
    if (m.ignorePlayers && hasComponent(actor, 0xF95D258F)) return true;
    const Vec3 eye = sdk::backend().cameraPosition; const auto* where = static_cast<Vec3*>(component(actor, 0xE53C7221, 12)); const float* box = field<float*>(actor, 0x220);
    if (!where || !box) return true;
    const float x = eye.x - where->x, y = eye.y - where->y, z = eye.z - where->z, distance = std::sqrt(x * x + y * y + z * z);
    if (distance < m.minimumDistance || box[3] - box[0] >= m.maxHitboxWidth || box[4] - box[1] >= m.maxHitboxHeight || box[5] - box[2] >= m.maxHitboxLength) return true;
    const bool feet = distance < 40 && m.checkFeet; if (!feet && !m.checkHead) return true;
    static const auto point = reinterpret_cast<Vec3* (*)(void*, Vec3*, int, float)>(byGetter(0x192FB0)); if (!point) return true;   // 0x192e80
    Vec3 high{}, low{}; if (m.checkHead) { point(actor, &high, 3, 0); if (clear(eye, high, region)) return true; }
    if (!feet) return false;
    point(actor, &low, 0, 0); return clear(eye, low, region);
}
void (*actorsOriginal)(void*, void*);
void actorsDetour(void* list, void* a) {
    auto& m = MODULE(EntityCulling); void* p = m.enabled ? player() : nullptr; void* region = p ? world::region(p) : nullptr;
    if (region) { auto& actors = field<std::vector<Entry>>(list, 0x10); std::erase_if(actors, [&](const Entry& e) { return !e.actor || !worthDrawing(m, e.actor, region); }); }
    actorsOriginal(list, a);
}

// ---- Crosshair -------------------------------------------------------------------------------------------------
bool aiming() {                                    // 0x16bd20: an entity is targeted
    void* p = player(); void* level = p ? field<void*>(p, 0x1D8) : nullptr; void* hit = level ? field<void*>(level, 0x1E8) : nullptr; return hit && field<int>(hit, 0x18) == 1;
}
void (*crosshairOriginal)(void*, void*, void*, void*, std::uint32_t, void*);
void crosshairDetour(void* self, void* context, void* instance, void* area, std::uint32_t a, void* b) {   // 0x51cc90
    if (auto& debug = MODULE(DebugMenu); debug.enabled && debug.crosshair) return;   // DebugMenu draws its own
    auto& m = MODULE(CustomCrosshair);
    if (sdk::backend().cameraMode != 0 && !m.thirdPersonCrosshair) return;
    void* name = field<void*>(self, 0x30);
    if (!m.enabled || !name || !render::ready() || field<std::string>(name, 8) != "textures/ui/cross_hair") { crosshairOriginal(self, context, instance, area, a, b); return; }
    if (void* hidden = option(0x1A5); optionType(hidden) == 0 && field<bool>(hidden, 0x10)) return;
    const bool hit = m.hitHelper && aiming(); if (!m.customCrosshair && !m.customColor && !hit) { crosshairOriginal(self, context, instance, area, a, b); return; }
    void* gui = field<void*>(instance, 0x650); const float x = field<float>(gui, 0x50) * 0.5f, y = field<float>(gui, 0x54) * 0.5f;
    const Vec2 size = m.customCrosshair && m.customCrosshairSize ? Vec2{m.crosshairSize, m.crosshairSize} : Vec2{16, 16}; const Vec2 usual = field<Vec2>(area, 0x48);
    const Vec2 corner = m.customCrosshair && m.customCrosshairSize ? Vec2{x - size.x * 0.5f, y - size.y * 0.5f} : Vec2{x - usual.x * 0.5f, y - usual.y * 0.5f};
    bool drawn = false;
    at.session("crosshair", [&] {
        render::setGame(at.instance, at.mcGame); render::beginUI(context); render::loadMaterials();
        const Color c = hit ? m.hitHelperColor : m.customColor ? m.color : Color{1, 1, 1, 1};
        std::string file; if (m.customCrosshair) file = m.image.ends_with(".gif") ? (sdk::backend().gifFrame ? sdk::backend().gifFrame("Crosshair/" + m.image) : "") : "Crosshair/" + m.image;
        drawn = render::crosshair(file, field<void*>(self, 0x20), corner, size, c, m.customCrosshair && !m.customColor); if (!m.image.ends_with(".gif")) m.reload = false;
    });
    render::finish(); if (!drawn) crosshairOriginal(self, context, instance, area, a, b);
}

// ---- Names -----------------------------------------------------------------------------------------------------
struct Text { const char* data; u64 size; };
bool renamed(std::string& s) {                     // 0x27b130
    void* a = field<void*>(at.instance, 0xE00); if (!a) return false;
    const std::string& mine = field<std::string>(a, 0x358); if (mine.empty() || mine.size() > 64 || sdk::backend().screenName == "pause_screen") return false;
    const std::string& other = MODULE(Nick).nickname;
    if (s.size() > 3 && s.ends_with("...") && mine.starts_with(std::string_view(s).substr(0, s.size() - 3))) { s = other; return true; }   // name cut by the game
    bool changed = false; const std::string by = "§o" + other + "§r";
    for (std::size_t i = 0; (i = s.find(mine, i)) != std::string::npos; i += by.size()) { s.replace(i, mine.size(), by); changed = true; }
    return changed;
}
u64 (*textWidthOriginal)(void*, Text*, std::uint32_t, bool);
u64 textWidthDetour(void* font, Text* text, std::uint32_t a, bool b) {   // 0x52c070
    if (!MODULE(Nick).enabled || !text->data) return textWidthOriginal(font, text, a, b);
    std::string s(text->data, text->size); if (!renamed(s)) return textWidthOriginal(font, text, a, b);
    Text other{s.data(), s.size()}; return textWidthOriginal(font, &other, a, b);
}
using DrawText = void (*)(void*, void*, Text*, float, float, void*, u64, u64, u64, void*, u64, u64, float, void*, void*, u64, u64, void*, u64); DrawText drawTextOriginal;
void drawTextDetour(void* font, void* screen, Text* text, float x, float y, void* c, u64 d, u64 e, u64 f, void* g, u64 h, u64 shadow, float depth, void* i, void* j, u64 k, u64 l, void* m, u64 n) {   // 0x5377c0
    std::string s; Text other = *text;
    if (MODULE(Nick).enabled && text->data) { s.assign(text->data, text->size); if (renamed(s)) other = {s.data(), s.size()}; }
    if (tagShadow) { shadow = 1; depth += 0.0001f; }   // "Text shadow" of Nametag; the original also shades smooth fonts itself
    drawTextOriginal(font, screen, &other, x, y, c, d, e, f, g, h, shadow, depth, i, j, k, l, m, n);
}

// ---- Controller ------------------------------------------------------------------------------------------------
struct PadEvent { int type, id; union { int state; float pull; }; float x, y; };
bool padDown[64]{};
bool padButton(int id, int shown, bool down) {     // 0x4acdc0; true = the game must not see it
    if (id < 0 || id >= 64 || std::exchange(padDown[id], down) == down) return false;
    bool cancel = false; at.session("controller", [&] { for (const auto& m : ModuleManager::instance->modules) if (m->enabled) m->onControllerEvent(shown, down, &cancel); }); return cancel;
}
PadEvent* (*padOriginal)(void*, PadEvent*);
PadEvent* padDetour(void* self, PadEvent* out) {   // 0x51b0d0
    PadEvent* e = padOriginal(self, out); if (!e) return e; const bool open = MODULE(ClickGui).enabled;
    if (e->type == 1) {
        if (auto& m = MODULE(StickSensitivity); m.enabled) {
            const bool right = e->id == 1; const float dx = right ? m.deadZoneRSX : m.deadZoneLSX, dy = right ? m.deadZoneRSY : m.deadZoneLSY;
            if (std::abs(e->x) <= dx) e->x = 0; if (std::abs(e->y) <= dy) e->y = 0;
            e->x *= right ? m.multiplierRSX : m.multiplierLSX; e->y *= right ? m.multiplierRSY : m.multiplierLSY;
        }
        if (open && e->state != 2) { e->state = 2; e->x = e->y = 0; }
    } else if (e->type == 0) { if (padButton(e->id, e->id, e->state == 1) || (open && e->state == 1)) e->state = 0; }
    else if (e->type == 2) { if (padButton(e->id + 32, e->id - 2, e->pull > 0.05f) || (open && e->pull != 0)) e->pull = 0; }
    return e;
}

// ---- Subtitles -------------------------------------------------------------------------------------------------
struct SoundName { int id; const char* name; };
constexpr SoundName soundNames[] = {
#include "SoundNames.inc"
};
void heard(const std::string& name, const Vec3* where) { if (MODULE(Subtitles).enabled && where && !name.empty()) at.session("Subtitles", [&] { MODULE(Subtitles).add(name, *where, false); }); }
void heard(int id, const Vec3* where) { if (MODULE(Subtitles).enabled) for (const auto& s : soundNames) if (s.id == id) { heard(std::string(s.name), where); return; } }
void (*soundOriginal)(void*, u64, int, const Vec3*, u64, void*, u64);
void soundDetour(void* a, u64 b, int id, const Vec3* where, u64 c, void* d, u64 e) { heard(id, where); soundOriginal(a, b, id, where, c, d, e); }   // 0x53ba10
void (*sound2Original)(void*, u64, int, const Vec3*, u64, void*, u64);
void sound2Detour(void* a, u64 b, int id, const Vec3* where, u64 c, void* d, u64 e) { heard(id, where); sound2Original(a, b, id, where, c, d, e); }   // 0x53bd40
void (*sound3Original)(void*, void*);
void sound3Detour(void* a, void* event) { heard(field<std::string>(event, 0), &field<Vec3>(event, 0x20)); sound3Original(a, event); }   // 0x53c070
void (*sound4Original)(void*, int, const Vec3*, u64, u64);
void sound4Detour(void* a, int id, const Vec3* where, u64 b, u64 c) { heard(id, where); sound4Original(a, id, where, b, c); }   // 0x53c150
void (*sound5Original)(void*, int, const Vec3*, void*, void*, u64);
void sound5Detour(void* a, int id, const Vec3* where, void* b, void* c, u64 d) { heard(id, where); sound5Original(a, id, where, b, c, d); }   // 0x53c470

// ---- Global settings on the inventory and the camera -----------------------------------------------------------
bool containerDropped = false;                     // global 0x972eec
void (*slotDropOriginal)(void*, const std::string*, u64, void*);
void slotDropDetour(void* manager, const std::string* container, u64 slot, void* amount) {   // 0x51c340
    const bool armor = globals().armorDropFix && container && *container == "armor_items"; slotDropOriginal(manager, container, slot, amount); if (armor) containerDropped = true;
}
void (*itemFlyOriginal)(void*, void*, void*, void*, u64, u64, u64, u64);
void itemFlyDetour(void* a, void* b, void* c, void* d, u64 e, u64 f, u64 g, u64 h) {   // 0x524a40: the item that flies to its slot
    if (!globals().noItemAnimations || (GetAsyncKeyState(VK_SHIFT) < 0 && globals().shiftBypass)) itemFlyOriginal(a, b, c, d, e, f, g, h);
}
void (*historyOriginal)(void*, void*, void*, void*);
void historyDetour(void* a, void* b, void* c, void* d) { if (!globals().noChatHistoryKeys) historyOriginal(a, b, c, d); }   // 0x536e00
void (*climbOriginal)(void*, void*, void*, void*);
void climbDetour(void* a, void* b, void* c, void* d) { if (!globals().noClimbingOffset) climbOriginal(a, b, c, d); }   // 0x51c1e0
void setMenuAnimation(bool old) {                  // 0xbf400 and 0xbf770
    static bool patched = false; static std::uint8_t first[6], second[6]; if (old == patched) return;
    const std::uintptr_t a = byGetter(0xBF5B0), b = byGetter(0xBF690); if (!a || !b) return;
    if (old) { memory::backup(a, first); memory::backup(b + 8, second); memory::nop(a, 6); memory::nop(b + 8, 6); }
    else { memory::patch(a, first); memory::patch(b + 8, second); }
    patched = old;
}

// ---- Game interface elements hidden by a module ----------------------------------------------------------------
const std::string& nameOf(void* control) { return field<std::string>(control, 0x20); }
bool inside(void* control, const char* ancestor) {
    for (int i = 0; control && i < 16; ++i) { if (nameOf(control) == ancestor) return true; void* owner = field<void*>(control, 0x90); control = owner && field<long>(owner, 8) > 0 ? field<void*>(control, 0x88) : nullptr; }
    return false;
}
bool aboveHeads(Chat& m, void* control) {          // 0x3a1890: chat lines above the visible area while heads are shown
    return m.headsShown && m.control && field<Vec2>(control, 0x10).y < m.control->position.y;
}
void (*textControlOriginal)(void*, void*);
void textControlDetour(void* self, void* context) {   // 0x51eb10
    void* c = field<void*>(self, 8); if (!c || !player()) { textControlOriginal(self, context); return; }
    const std::string& name = nameOf(c);
    if (auto& m = MODULE(BossBar); m.enabled && m.disable_ && name == "boss_name") return;
    if (auto& m = MODULE(Chat); m.enabled && name == "chat_text" && (m.disable_ || aboveHeads(m, c))) return;
    if (auto& m = MODULE(DaysPlayed); m.enabled && m.disable_ && name == "number_of_days_played_text") return;
    if (auto& m = MODULE(Position); m.enabled && m.disable_ && name == "player_position_text") return;
    if (auto& m = MODULE(Scoreboard); m.enabled) { if (m.noNumbers && name == "scoreboard_sidebar_score") return; if (m.disable_ && inside(c, "sidebar")) return; }
    textControlOriginal(self, context);
}
void (*imageControlOriginal)(void*, void*);
void imageControlDetour(void* self, void* context) {   // 0x517cd0
    void* c = field<void*>(self, 8); if (!c || !player()) { imageControlOriginal(self, context); return; }
    const std::string& name = nameOf(c);
    if (auto& m = MODULE(BossBar); m.enabled && m.disable_ && name.find("progress_bar") != std::string::npos && inside(c, "boss_health_panel")) return;
    if (auto& m = MODULE(Chat); m.enabled && name == "chat_background" && (m.noBackground || m.disable_ || aboveHeads(m, c))) return;
    if (auto& m = MODULE(DaysPlayed); m.enabled && (m.noBackground || m.disable_) && name == "number_of_days_played") return;
    if (auto& m = MODULE(Position); m.enabled && (m.noBackground || m.disable_) && name == "player_position") return;
    if (auto& m = MODULE(Scoreboard); m.enabled && (m.noBackground || m.disable_) && inside(c, "sidebar")) return;
    imageControlOriginal(self, context);
}

// ---- Chat messages ---------------------------------------------------------------------------------------------
std::string plainText(const std::string& s) {      // without the colour codes
    std::string out; for (std::size_t i = 0; i < s.size(); ++i) if (s.compare(i, 2, "§") == 0) { if (++i + 1 < s.size()) ++i; } else out += s[i];
    return out;
}
void (*messageOriginal)(void*, void*);
void messageDetour(void* gui, void* message) {     // 0x524a70
    at.session("chat message", [&] {
        std::string& text = field<std::string>(message, 0x90); auto& b = sdk::backend();
        if (MODULE(MessageLogger).enabled) { std::ofstream file(b.dataFolder + "msglog.txt", std::ios::app); file << plainText(text) << '\n'; }
        auto& m = MODULE(AntiSpam); if (!m.enabled || text.empty()) return;
        const int count = ++m.counts[text]; if (count < 2) return;
        void* data = field<void*>(at.instance, 0x650); constexpr std::size_t size = 0x110;   // GuiMessage
        auto *from = field<std::byte*>(data, 0x150), *to = field<std::byte*>(data, 0x158); const std::string before = text + " §c[";
        for (auto* e = to; e != from;) {
            e -= size; const std::string& old = field<std::string>(e, 0x90); if (old != text && !old.starts_with(before)) continue;
            // The line is taken out: the bytes of the following ones move down. Its own memory is not given back.
            std::memmove(e, e + size, static_cast<std::size_t>(to - e) - size); field<std::byte*>(data, 0x158) = to - size; break;
        }
        void* view = at.screenView ? *at.screenView : nullptr; void* box = view ? field<void*>(view, 0x40) : nullptr;
        if (box && b.screenName == "chat_screen") field<bool>(box, 0xDA0) = true;          // 0x15d290: list to rebuild
        if (box && b.screenName == "hud_screen") field<bool>(box, 0x1115) = true;          // 0x15d3f0
        text += " §c[" + std::to_string(count) + "]";
    });
    messageOriginal(gui, message);
}

template <class F> void add(const char* name, u64 key, bool call, F* detour, F*& original) {
    const std::uintptr_t found = byKey(key); at.install(name, call ? callTarget(found) : found, reinterpret_cast<void*>(detour), reinterpret_cast<void**>(&original));
}
template <class F> void addVirtual(const char* name, void* object, std::size_t slot, F* detour, F*& original) {
    const std::uintptr_t target = object ? field<std::uintptr_t>(field<void*>(object, 0), slot) : 0;
    at.install(name, at.inCode(target) ? target : 0, reinterpret_cast<void*>(detour), reinterpret_cast<void**>(&original));
}
}

void setRenderThread(void* context) { if (context) renderThread = GetCurrentThreadId(); levelContext = context; }
void screenChanged() { screenJustChanged = true; }
void fixMousePosition() {
    if (!at.mcGame) return;                        // the first frames come before install()
    static bool wasGrabbed = false; static bool again = false;
    const bool grabbed = field<bool>(at.mcGame, 0x1E8); const auto& b = sdk::backend();
    if (screenJustChanged) { screenJustChanged = false; if (std::exchange(again, false)) reportCursor(); }
    if (globals().mousePosFix && b.screenName != "chat_screen" && !(b.screenName == "hud_screen" && b.localPlayer) && wasGrabbed && !grabbed) { again = true; reportCursor(); }
    wasGrabbed = grabbed;
}
void centreCursor(void* device) {
    if (!at.client) return;
    void* owner = cursorOwner(); const HWND w = gameWindow(); if (!owner || !w) return;
    if (!field<bool>(owner, 0x398)) { GetCursorPos(&savedCursor); return; }
    auto& events = field<std::vector<MouseAction>>(device, 0x18);
    RECT r{}; GetClientRect(w, &r); POINT middle{(r.right + r.left) / 2, (r.bottom + r.top) / 2}, p = middle;
    ClientToScreen(w, &p); SetCursorPos(p.x, p.y); const RECT point{p.x, p.y, p.x, p.y}; ClipCursor(&point);
    const int behaviour = globals().mouseBehavior.selected;
    if (behaviour == 1 || (behaviour == 2 && std::any_of(events.begin(), events.end(), [](const MouseAction& a) { return a.button == 0 && (a.dx || a.dy); }))) savedCursor = p;
    for (auto& a : events) if (a.button == 0) { a.x = static_cast<short>(middle.x - r.left); a.y = static_cast<short>(middle.y - r.top); }
}
void install(const Context& context) {
    at = context; GetCursorPos(&savedCursor);
    addVirtual("cursor request", at.mcGame, 0x438, grabDetour, grabOriginal);
    addVirtual("cursor hide", cursorOwner(), 0x1A0, hideDetour, hideOriginal);
    addVirtual("cursor show", cursorOwner(), 0x1A8, showDetour, showOriginal);
    add("suggestions", 0x7901E641CEE601ACull, true, suggestDetour, suggestOriginal);
    add("completion", 0x22875AA578447A48ull, false, completeDetour, completeOriginal);
    add("camera", 0x7F0506F8175CBC64ull, false, cameraDetour, cameraOriginal);
    add("perspective", 0x1F2FB7B90EE5CF9Bull, false, perspectiveDetour, perspectiveOriginal);
    add("field of view", 0x3C38E4ABBE76A180ull, false, fovDetour, fovOriginal);
    add("camera turn", 0xEE48D87779A4B07Eull, false, turnDetour, turnOriginal);
    add("sky colour", 0x035FFA5F2552D2E2ull, false, skyColour<skyOriginal>, skyOriginal);
    add("fog colour", 0xE70AD18EB7AEBB1Aull, false, skyColour<fogOriginal>, fogOriginal);
    add("time of day", 0x598DA32251571955ull, false, timeDetour, timeOriginal);
    add("fog distance", 0x1BF5EE3B81072330ull, false, fogDistanceDetour, fogDistanceOriginal);
    add("rain", 0xB619738190B110B3ull, true, rainDetour, rainOriginal);
    add("atmosphere", 0xFBE2C2A0B0F6F495ull, false, atmosphereDetour, atmosphereOriginal);
    add("weather", 0x067B6AADC0F834C4ull, false, weatherDetour, weatherOriginal);
    add("light", 0x8A933A16875EE602ull, false, lightDetour, lightOriginal);
    add("light texture", 0x3D775C1B08D4BDEFull, false, lightTextureDetour, lightTextureOriginal);
    void* options = field<void*>(at.instance, 0xE00); addVirtual("gamma", options ? field<void*>(options, 0x348) : nullptr, 0x3F8, gammaDetour, gammaOriginal);
    add("texture animation", 0x83AD655A022E72BFull, false, animateDetour, animateOriginal);
    add("clouds", 0xA6A33B7D5B35BB8Full, false, cloudsDetour, cloudsOriginal);
    add("skybox", 0xA1E899851F169BDBull, true, skyboxDetour, skyboxOriginal);
    add("dropped items", 0x3C310FE527462A85ull, false, droppedDetour, droppedOriginal);
    add("particles", 0x8797F118484F3B0Dull, false, particleDetour, particleOriginal);
    add("hurt overlay", 0xE8D65C16AE9F41DCull, true, overlayDetour, overlayOriginal);
    add("armor", 0xC58FF0FDB7EF78E7ull, false, armorDetour, armorOriginal);
    add("item", 0xB20284F9AC724874ull, true, itemDetour, itemOriginal);
    add("glint", 0x90DBEA194A8C538Eull, false, glintDetour, glintOriginal);
    add("interface scale", 0x7E871C1D72531520ull, false, guiScaleDetour, guiScaleOriginal);
    add("coordinates", 0x302265FD7BDD0C8Full, true, positionDetour, positionOriginal);
    add("days played", 0x5534778EF2CE4091ull, true, daysDetour, daysOriginal);
    addVirtual("world screen", at.instance, 0x558, worldScreenDetour, worldScreenOriginal);
    add("hotbar text", 0x283EBC7044226073ull, true, hotbarTextDetour, hotbarTextOriginal);
    add("paper doll", 0x7C039C5F400E706Cull, false, dollDetour, dollOriginal);
    add("chat scale", 0xD9AF8655363961CCull, false, chatScaleDetour, chatScaleOriginal);
    add("chat sent", 0x35A85BD70F2085CBull, false, chatSentDetour, chatSentOriginal);
    add("present", 0xDA677E86DE0BE19Cull, false, presentDetour, presentOriginal);
    add("hand", 0x3C9FC37A52FCA13Eull, false, handDetour, handOriginal);
    add("name tags", 0x2C40135A1B6A2D79ull, true, nametagDetour, nametagOriginal);
    add("TNT", 0x2DBBEF0CCA74A554ull, false, tntDetour, tntOriginal);
    add("block outline", 0x768FCDED18D89E92ull, true, outlineDetour, outlineOriginal);
    add("entity list", 0x6FEDF020FFC0381Cull, true, actorsDetour, actorsOriginal);
    add("crosshair", 0x215CA57ECFD6FCB7ull, false, crosshairDetour, crosshairOriginal);
    add("text width", 0xE500FD6437167C76ull, false, textWidthDetour, textWidthOriginal);
    add("text drawing", 0x56C04B774ECF1AB8ull, false, drawTextDetour, drawTextOriginal);
    add("controller", 0x136521CD46CE0110ull, false, padDetour, padOriginal);
    add("slot drop", 0x780883296BF46121ull, false, slotDropDetour, slotDropOriginal);
    add("item animation", 0xC0916D121ED793FBull, false, itemFlyDetour, itemFlyOriginal);
    add("chat history", 0xC25A6A71B3C6E3FFull, false, historyDetour, historyOriginal);
    add("climbing", 0xEAB3956110826097ull, false, climbDetour, climbOriginal);
    add("text controls", 0xC1FB5DF4BE9777F5ull, false, textControlDetour, textControlOriginal);
    add("image controls", 0x7D74C3881BF2243Full, true, imageControlDetour, imageControlOriginal);
    add("chat message", 0xDF60E0B8FF30BE66ull, true, messageDetour, messageOriginal);
    if (const std::uintptr_t table = ripTarget(byKey(0x69C93537F129E0D9ull), 3, 7)) {   // level virtual table
        void* fake = reinterpret_cast<void*>(table);
        addVirtual("sound 1", &fake, 0x5D8, soundDetour, soundOriginal); addVirtual("sound 2", &fake, 0x5E0, sound2Detour, sound2Original); addVirtual("sound 3", &fake, 0x5E8, sound3Detour, sound3Original);
        addVirtual("sound 4", &fake, 0x5F0, sound4Detour, sound4Original); addVirtual("sound 5", &fake, 0x5F8, sound5Detour, sound5Original);
    }
    if (const std::uintptr_t table = ripTarget(byKey(0xE05ABDC3E4E43A32ull), 3, 7)) {   // player virtual table
        void* fake = reinterpret_cast<void*>(table); addVirtual("swing", &fake, 0x478, swingDetour, swingOriginal);
    }
}
void everyFrame() { if (at.mcGame) setMenuAnimation(globals().oldMenuAnimation); }
void inventoryFrame(void* manager) {               // 0x51bc10
    if (!at.client) return; void* selection = static_cast<std::byte*>(manager) + 0x1098; int& slot = field<int>(selection, 0x20);
    if (std::exchange(containerDropped, false) && field<int>(manager, 0xE00) != field<int>(manager, 0xE04)) {
        static const auto hover = reinterpret_cast<void (*)(void*, void*, int)>(byGetter(0x15DA30)); if (hover) hover(manager, selection, slot);   // 0x15d8d0
    }
    static const auto itemAt = reinterpret_cast<void* (*)(void*, void*, int)>(callTarget(byGetter(0x15D590))); static const auto drop = reinterpret_cast<void (*)(void*, void*, int, void*)>(byGetter(0x15D750));
    static bool held = false; const int key = globals().quickDrop; const bool now = key > 0 && GetAsyncKeyState(key) < 0;
    if (now && !std::exchange(held, now) && slot != -1 && itemAt && drop) {
        void* stack = itemAt(manager, selection, slot); void* shared = stack ? field<void*>(stack, 8) : nullptr; void* item = shared ? field<void*>(shared, 0) : nullptr;
        if (item && field<std::int16_t>(item, 0xAA) != 0) { alignas(8) int whole[4] = {1}; drop(manager, selection, slot, whole); }
    }
    held = now;
    if (globals().noOffhandAutoPlace) if (void* head = field<void*>(manager, 0x1150)) {   // 0x15db10: places a shift-click may fill
        struct Place { std::string container; u64 rest; }; std::vector<void*> todo{field<void*>(head, 8)};
        while (!todo.empty()) {
            void* n = todo.back(); todo.pop_back(); if (!n || field<bool>(n, 0x19)) continue;
            std::erase_if(field<std::vector<Place>>(n, 0x30), [](const Place& p) { return p.container == "offhand_items"; });
            todo.push_back(field<void*>(n, 0)); todo.push_back(field<void*>(n, 0x10));
        }
    }
}
void remove() { setMenuAnimation(false); setSync(false); ClipCursor(nullptr); }
}
