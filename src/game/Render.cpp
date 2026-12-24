#define NOMINMAX
#include <windows.h>
#include <cmath>
#include <cstring>
#include <filesystem>
#include <map>
#include <memory>
#include <string_view>
#include <vector>
#include "../sdk/Game.h"
#include "Addresses.h"
#include "Entity.h"
#include "Picture.h"
#include "Render.h"
namespace game::render {
namespace {
struct HashedString {                              // 0xc7430: 64-bit FNV-1
    std::uint64_t hash; std::string text; const HashedString* last = nullptr;
    explicit HashedString(const char* s) : hash(0xcbf29ce484222325ull), text(s) { for (const char c : text) hash = hash * 0x100000001b3ull ^ static_cast<std::uint64_t>(static_cast<std::int64_t>(c)); }
};
static_assert(sizeof(HashedString) == 0x30);
std::uintptr_t renderMesh = 0, materialGroup = 0, uploadImage = 0, itemContext = 0, itemRender = 0, blockRender = 0;
void *client = nullptr, *mcGame = nullptr, *ui = nullptr, *screen = nullptr;
Tessellator* tess = nullptr;
// 0xc4aa0: "ui_fill_color" (0x975780), "ui_textured" (0x975788), "selection_overlay" (0x975798), "name_tag_depth_tested" (0x9757c8), "sign_text" (0x9757d8), "ui_item" (0x975808)
struct Materials { void *fill, *textured, *overlay, *depthTested, *sign, *item, *crosshair; } materials{};
void*& fill = materials.fill; void*& overlay = materials.overlay;
Vec3 camera; bool level = false;
std::map<int, void*> fonts;

void* material(const char* name) {                 // 0x13f610
    const HashedString h(name); void* out[2]{};
    callVirtual<void>(reinterpret_cast<void*>(materialGroup), 8, static_cast<void*>(out), &h);
    return out[0];                                 // the reference is kept for the whole game
}
void release(void* control) { releaseShared(control); }
struct Mesh {                                      // 0x278 bytes, see 0x163cd0 and 0x13f8d0
    alignas(16) std::byte raw[0x280]{};
    explicit Mesh(Tessellator& t) {                // 0x151d80
        new (raw + 0x58) MeshData;
        for (const std::size_t o : {0x1F0, 0x214, 0x238}) { std::memset(raw + o + 2, 0xFF, 0x1E); field<std::uint16_t>(raw, o + 0x20) = 0; raw[o + 0x22] = std::byte{1}; }
        void* control = field<void*>(&t, 0x2B8);
        if (!control || field<long>(control, 8) == 0) return;
        raw[0x40] = std::byte{1}; raw[0x41] = field<std::byte>(&t, 8);
        field<void*>(raw, 0x48) = field<void*>(&t, 0x2B0); field<void*>(raw, 0x50) = control;
        InterlockedIncrement(&field<long>(control, 12));   // weak reference
        field<MeshData>(raw, 0x58) = field<MeshData>(&t, 8);
        valid = true;
    }
    ~Mesh() {
        for (const std::size_t o : {0x1C0, 0x1D8, 0x08}) {   // buffers created by the game: two references (0x13f9e0)
            void* control = field<void*>(raw, o + 8);
            if (field<void*>(raw, o) && control) InterlockedDecrement(&field<long>(control, 8));
            release(control);
        }
        field<std::vector<std::byte>>(raw, 0x260).~vector();
        field<MeshData>(raw, 0x58).~MeshData();
        if (void* control = field<void*>(raw, 0x50)) if (InterlockedDecrement(&field<long>(control, 12)) == 0) callVirtual<void>(control, 8);
    }
    Mesh(const Mesh&) = delete; Mesh& operator=(const Mesh&) = delete;
    bool alive() const { auto* r = const_cast<std::byte*>(raw); void* control = field<void*>(r, 0x50); return valid && control && field<long>(control, 8) != 0; }   // 0x140090
    bool valid = false;
};
struct TextureList {                               // eight variants of 0x28 bytes, then their count; the game destroys the one it receives
    struct Slot { void* q[4]{}; std::uint8_t kind = 0; std::byte pad[7]{}; } slot[8]; std::uint64_t count = 0;
};
static_assert(sizeof(TextureList) == 0x148);
void show(Mesh& mesh, void* mat, void* texture = nullptr) {   // 0x140190, 0x140690
    if (!mat || !screen || !mesh.alive()) return;
    alignas(16) TextureList textures; alignas(16) std::byte a[0x40]{}, b[0x48]{};   // two empty optionals
    if (texture) {
        auto& s = textures.slot[0]; for (int i = 0; i < 3; ++i) s.q[i] = field<void*>(texture, 8 * i);
        if (s.q[2]) InterlockedIncrement(&field<long>(s.q[2], 8));
        s.kind = 2; textures.count = 1;
    }
    reinterpret_cast<void (*)(void*, void*, void*, void*, int, int, void*, void*, void*)>(renderMesh)(mesh.raw, static_cast<std::byte*>(screen) + 0x10, mat, &textures, 0, 0, a, nullptr, b);
}
bool hasVertices() { return !field<std::vector<MeshData::B12>>(tess, 0x10).empty(); }
void draw(void* mat, void* texture = nullptr) {    // 0x163cd0, 0x163eb0
    if (!tess || !tess->building()) return;
    if (hasVertices()) { Mesh mesh(*tess); show(mesh, mat, texture); }
    tess->clear();
}
std::unique_ptr<Mesh> unit;                        // unit square for images, prepared in advance (0x9777d8)
std::map<int, std::unique_ptr<Mesh>> kept;         // meshes kept from one frame to the next (0x151d80)

// ---- Textures ---------------------------------------------------------------------------------------------------
struct Location {                                  // ResourceLocation: 0 = resource packs, 2 = file on disk
    int system = 0; std::string path; std::uint64_t hash = 0, full = 0;
    Location(const std::string& p, int s) : system(s), path(p) {
        if (!p.empty()) hash = HashedString(p.c_str()).hash;
        full = ((0xcbf29ce484222325ull ^ static_cast<std::uint64_t>(s)) * 0x100000001b3ull) ^ hash;
    }
};
static_assert(sizeof(Location) == 0x38);
struct Reference {                                 // TexturePtr: two std::shared_ptr
    void* q[4]{}; Reference() = default; Reference(const Reference&) = delete; Reference& operator=(const Reference&) = delete;
    ~Reference() { release(q[3]); release(q[1]); }
};
void* textures() { return mcGame ? field<void*>(mcGame, 0x6B0) : nullptr; }   // 0x164680
void* known(const std::string& path) {             // 0x141f90, 0x142390: tree sorted by path
    void* group = textures(); void* head = group ? field<void*>(group, 0x1A8) : nullptr; if (!head) return nullptr;
    int guard = 0;
    for (void* n = field<void*>(head, 8); n && !field<bool>(n, 0x19) && ++guard < 128;) {
        const int c = path.compare(field<std::string>(n, 0x28));
        if (c == 0) return field<void*>(n, 0x58);
        n = field<void*>(n, c < 0 ? 0x00 : 0x10);
    }
    return nullptr;
}
struct Picture4 { void (*free)(void*) = nullptr; void* data = nullptr; std::size_t size = 0; int width = 0, height = 0, format = 0; std::uint8_t usage = 0, pad = 0; int depth = 1;
    Picture4() = default; Picture4(Picture4&& o) noexcept { std::memcpy(static_cast<void*>(this), &o, sizeof o); o.data = nullptr; }
    ~Picture4() { if (data) free(data); } };   // 0x13e860
std::uintptr_t storageTable = 0;
struct Storage {                                   // 0x13eb60: game object that stores images; it calls its virtual table
    std::uintptr_t table = storageTable; std::vector<Picture4> images;
};
static_assert(sizeof(Picture4) == 0x30 && sizeof(Storage) == 0x20 && offsetof(Storage, images) == 8);
struct Container {                                 // 0x141900
    std::shared_ptr<Storage> image; int width = 0, height = 0, format = 0; std::uint16_t usage = 0; int depth = 1, layers = 1; std::uint64_t levels = 1;
    float color[4] = {1, 1, 1, 1}; int a40 = 0; std::uint8_t a44 = 0; int a48 = 8; std::uint8_t a4C = 0, pad[3]{}, valid = 1;
};
static_assert(offsetof(Picture4, format) == 0x20 && offsetof(Picture4, depth) == 0x28 && sizeof(Container) == 0x58 && offsetof(Container, valid) == 0x50 && offsetof(Container, levels) == 0x28);
bool enroll(const std::string& name, const sdk::Image& i) {   // 0xcd340: gives the game an image under this name
    void* group = textures(); const std::size_t size = std::size_t(i.width) * i.height * 4;
    if (!group || !uploadImage || !storageTable || !size || i.pixels.size() < size) return false;
    Container c; c.image = std::make_shared<Storage>(); auto& p = c.image->images.emplace_back();
    p.data = HeapAlloc(GetProcessHeap(), 0, size); if (!p.data) return false;
    p.free = [](void* d) { HeapFree(GetProcessHeap(), 0, d); }; std::memcpy(p.data, i.pixels.data(), size); p.size = size;
    p.width = c.width = i.width; p.height = c.height = i.height; p.format = c.format = 0x1C; p.usage = 1; c.usage = 1;   // R8G8B8A8
    const Location at(name, 0); alignas(16) std::byte none[0x20]{};
    reinterpret_cast<void* (*)(void*, const void*, void*, void*)>(uploadImage)(group, &at, &c, none);   // 0x141b50
    return true;
}
std::map<std::string, int> tried;                  // our images, one attempt each
void* own(const std::string& name) {               // "mario/..."
    if (void* t = known(name)) return t;
    if (++tried[name] > 1) return nullptr;
    const auto image = picture::embedded(name);
    return image && enroll(name, *image) ? known(name) : nullptr;
}
void* ask(const std::string& path, int system, Reference& r) {   // 0x1425b0: the game loads what it does not know yet
    if (path.starts_with("mario/")) return own(path);
    void* group = textures(); if (!group) return nullptr;
    const Location at(path, system);
    callVirtual<void>(static_cast<std::byte*>(group) + 0x18, 8, static_cast<void*>(&r), static_cast<const void*>(&at), 0, std::uint64_t(0), false);
    return r.q[0];
}
std::string onDisk(const std::string& path) {      // 0xc7d10
    return std::filesystem::path(path).is_absolute() || path.starts_with("mario/") ? path : sdk::backend().dataFolder + "Images\\" + path;
}
void* atlas() { void* r = client ? field<void*>(client, 0x1C0) : nullptr; return r ? field<void*>(r, 0x1C0) : nullptr; }   // 0x162d70

// ---- Matrices ---------------------------------------------------------------------------------------------------
float* savedTop = nullptr; float base[16];         // top of the game's stack when drawing starts
float* top() {                                     // 0x174600: std::deque of matrices
    std::byte* d = client ? static_cast<std::byte*>(client) + 0x3A0 : nullptr; if (!d) return nullptr;
    auto* map = field<float**>(d, 8); const auto size = field<std::uint64_t>(d, 0x10), n = field<std::uint64_t>(d, 0x20);
    return map && size && n ? map[(field<std::uint64_t>(d, 0x18) + n - 1) & (size - 1)] : nullptr;
}
void touched() { field<bool>(client, 0x3D8) = true; }
void transform(const float* m) {                   // relative to the game's matrix
    float* t = savedTop ? savedTop : top(); if (!t) return;
    if (!savedTop) { std::memcpy(base, t, sizeof base); savedTop = t; }
    for (int c = 0; c < 4; ++c) for (int r = 0; r < 4; ++r) t[c * 4 + r] = base[r] * m[c * 4] + base[4 + r] * m[c * 4 + 1] + base[8 + r] * m[c * 4 + 2] + base[12 + r] * m[c * 4 + 3];
    touched();
}
struct Pushed {                                    // copy of the top, given back on exit
    float* t = top(); float old[16]; Pushed() { if (t) std::memcpy(old, t, sizeof old); } ~Pushed() { if (t) { std::memcpy(t, old, sizeof old); touched(); } }
    void translate(float x, float y, float z) { for (int i = 0; i < 4; ++i) t[12 + i] += x * t[i] + y * t[4 + i] + z * t[8 + i]; touched(); }
    void scale(float x, float y, float z) { for (int i = 0; i < 4; ++i) { t[i] *= x; t[4 + i] *= y; t[8 + i] *= z; } touched(); }
};
void white(float alpha = 1) { if (float* t = field<float*>(screen, 0x30)) { t[0] = t[1] = t[2] = 1; t[3] = alpha; reinterpret_cast<bool&>(t[4]) = true; } }

bool clipped = false;
void clip(const float* v) {                        // 0x141380: clip area as fractions of the screen
    void* g = client ? field<void*>(client, 0x650) : nullptr; if (!g) return;
    float* out = &field<float>(screen, 0x68); for (int i = 0; i < 4; ++i) out[i] = std::min(v[i] / field<float>(g, i & 1 ? 0x54 : 0x50), 1.0f);
    field<bool>(screen, 0x78) = true; clipped = true;
}
void unclip() { if (screen) field<bool>(screen, 0x78) = false; clipped = false; }   // 0x141430

// ---- Items and blocks -------------------------------------------------------------------------------------------
void item(void* stack, float x, float y, float alpha, float scale, bool glint) {   // 0xc9260
    void* shared = stack ? field<void*>(stack, 8) : nullptr; if (!shared || !field<void*>(shared, 0) || !itemContext || !itemRender) return;
    alignas(16) std::byte context[0x400]{};        // BaseActorRenderContext
    reinterpret_cast<void* (*)(void*, void*, void*, void*)>(itemContext)(context, screen, client, mcGame);
    if (void* r = field<void*>(context, 0x58))
        reinterpret_cast<void (*)(void*, void*, void*, int, float, float, bool, float, float, float, int)>(itemRender)(r, context, stack, 0, x, y, glint, alpha, 1.0f, scale, 0x11);
    if (tess->building()) draw(materials.item, atlas());
    release(field<void*>(context, 0x40));
}
void block(void* stack) {                          // 0x1749c0, at the origin of the current matrix
    void* shared = stack ? field<void*>(stack, 8) : nullptr; void* kind = shared ? field<void*>(shared, 0) : nullptr;
    void* type = kind ? field<void*>(kind, 0x178) : nullptr; void* b = type ? field<void*>(type, 0x240) : nullptr;
    void* level = field<void*>(client, 0x1C0); void* renderer = level ? field<void*>(level, 0x390) : nullptr;
    if (!b || !renderer || !blockRender) return;
    const int at[3] = {0, 0, 0};
    field<std::uint64_t>(tess, 0x1CC) = 0; field<int>(tess, 0x1D4) = 0;   // 0x151d60
    tess->beginFull(1);
    reinterpret_cast<void (*)(void*, void*, void*, const int*, bool)>(blockRender)(renderer, tess, b, at, false);
    draw(materials.sign, atlas()); tess->clearFull();
}

// ---- Heads ------------------------------------------------------------------------------------------------------
void* head(const std::string& player, Reference& r, bool otherwise = true) {   // 0xd35b0, 0xd2c60
    void* p = sdk::backend().localPlayer; void* l = p ? field<void*>(p, 0x1D8) : nullptr; void* list = l ? field<void*>(l, 0x4E0) : nullptr; void* first = list ? field<void*>(list, 8) : nullptr;
    int guard = 0;
    if (first) for (void* n = field<void*>(first, 0); n != first && ++guard < 1000; n = field<void*>(n, 0)) {
        const std::string& name = field<std::string>(n, 0x38);
        if (_stricmp(name.c_str(), player.c_str()) != 0) continue;
        static std::map<std::string, std::pair<std::uint64_t, std::uint64_t>> done;   // skin already sent for this connection
        const std::pair id{field<std::uint64_t>(n, 0x10), field<std::uint64_t>(n, 0x18)}; const std::string key = "mario/" + name;
        void* skin = field<void*>(n, 0xA0);
        if (skin && (!known(key) || done[name] != id)) {
            sdk::Image i; i.width = field<int>(skin, 0xA4); i.height = field<int>(skin, 0xA8); const auto* data = field<std::uint8_t*>(skin, 0xC0); const std::size_t size = std::size_t(i.width) * i.height * 4;
            if (field<int>(skin, 0xA0) == 4 && data && i.width >= 64 && i.width <= 4096 && i.height >= 32 && i.height <= 4096 && field<std::size_t>(skin, 0xC8) >= size) { i.pixels.assign(data, data + size); if (enroll(key, i)) done[name] = id; }
        }
        if (void* t = known(key)) return t;
        break;
    }
    return otherwise ? ask("textures/entity/steve", 0, r) : nullptr;
}
void face(const float* v, const std::string& player) {   // 0xd4c10
    Reference r; void* t = head(player, r); void* g = client ? field<void*>(client, 0x650) : nullptr; Pushed m; if (!t || !g || !m.t) return;
    const float k = field<float>(g, 0x5C), inv = field<float>(g, 0x60);
    const float side = std::max(std::round(v[2] * k * 0.5f) * 2.0f, 8.0f), pad = (v[2] - side * inv) * 0.5f;
    m.translate(std::round((v[0] + pad) * k) * inv, std::round((v[1] + pad) * k) * inv, 0); m.scale(inv, inv, 1);
    white(); tess->begin(2); tess->color(1, 1, 1, 1);
    for (const float u : {0.12562501f, 0.625625f}) {   // face, then hat
        const float c = 0.12562501f, d = 0.12374999f, x1 = side, y1 = side;
        tess->vertexUV(0, 0, 0, u, c); tess->vertexUV(0, y1, 0, u, c + d); tess->vertexUV(x1, 0, 0, u + d, c);
        tess->vertexUV(0, y1, 0, u, c + d); tess->vertexUV(x1, y1, 0, u + d, c + d); tess->vertexUV(x1, 0, 0, u + d, c);
    }
    draw(materials.textured, t);
}
void corner(const float* v, const std::string& player) {   // 0xd4ff0, 3D head
    Reference r; void* t = head(player, r); Pushed m; if (!t || !m.t) return;
    m.translate(v[0], v[1], v[2] * -2.0f);
    const float s = v[2] * 0.6f;
    for (int i = 0; i < 4; ++i) {
        const float a = m.t[i] * 0.70710677f, b = m.t[4 + i], c = m.t[8 + i] * 0.70710677f, x = a - c, z = a + c;
        m.t[i] = (x * 0.9082502f - b * 0.40824434f + z * 0.09174976f) * s;
        m.t[4 + i] = (x * 0.40824434f + b * 0.8165005f - z * 0.40824434f) * s;
        m.t[8 + i] = (x * 0.09174976f + b * 0.40824434f + z * 0.9082502f) * s;
    }
    touched(); white();
    tess->begin(2); tess->color(1, 1, 1, 1);       // 0xd5330: front, top, side, each with its hat layer
    const auto quad = [](const float (&p)[4][3], float u, float w) {
        const float q[4][2] = {{u, w}, {u, w + 0.125f}, {u + 0.125f, w}, {u + 0.125f, w + 0.125f}};
        for (const int k : {0, 1, 2, 1, 3, 2}) tess->vertexUV(p[k][0], p[k][1], p[k][2], q[k][0], q[k][1]);
    };
    for (int layer = 0; layer < 2; ++layer) { const float h = layer ? 0.5625f : 0.5f, u = layer * 0.5f; const float p[4][3] = {{-h, -h, h}, {-h, h, h}, {h, -h, h}, {h, h, h}}; quad(p, u + 0.125f, 0.125f); }
    for (int layer = 0; layer < 2; ++layer) { const float h = layer ? 0.5625f : 0.5f, u = layer * 0.5f; const float p[4][3] = {{-h, -h, -h}, {-h, -h, h}, {h, -h, -h}, {h, -h, h}}; quad(p, u + 0.125f, 0); }
    for (int layer = 0; layer < 2; ++layer) { const float h = layer ? 0.5625f : 0.5f, u = layer * 0.5f; const float p[4][3] = {{-h, -h, -h}, {-h, h, -h}, {-h, -h, h}, {-h, h, h}}; quad(p, u, 0.125f); }
    draw(materials.textured, t);
}
void* gui() { return client ? field<void*>(client, 0x650) : nullptr; }
float snap(float v) { void* g = gui(); return g ? static_cast<float>(static_cast<int>(v * field<float>(g, 0x5C))) * field<float>(g, 0x60) : v; }

void* font(int id) {                               // 0x164b10
    if (const auto f = fonts.find(id); f != fonts.end()) return f->second;
    static const char* const names[] = {"MinecraftTenEmoticon", "MinecraftTen", "DefaultFont", "SmoothFontLatin", "RuneFont", "SmoothSmall", "UIFont", "OldSmoothFont", "UnicodeFont", "SmoothWithEmoticons", "SmoothFontWithHangulFallback"};
    void* repo = mcGame ? field<void*>(mcGame, 0x730) : nullptr;
    if (!repo) return nullptr;
    struct Shared { void* object; void* control; };
    auto* first = field<Shared*>(repo, 0x40); const std::size_t n = field<Shared*>(repo, 0x48) - first;
    if (!n || !first) return nullptr;
    void* found = first[0].object;                 // 0x164b10
    if (id >= 0 && id < 11) {
        void* head = field<void*>(repo, 0x60); int guard = 0;
        for (void* k = field<void*>(head, 0); k != head && ++guard < 256; k = field<void*>(k, 0))
            if (field<std::string>(k, 0x10) == names[id]) { const auto i = field<std::uint64_t>(k, 0x30); if (i < n) found = first[i].object; break; }
    }
    // The smooth font is only kept once the right one is loaded (in the main menu another one still replaces it).
    if (id == 7 && found && callVirtual<int>(found, 0x78, 0) == 3 && field<std::string>(found, 0x2B0) != "font/smooth/smooth_") return found;
    return fonts[id] = found;
}
int kind(void* f) { return callVirtual<int>(f, 0x78, 0); }                    // 0x1681a0
int measure(void* f, const std::string& s, float size) {   // 0x168070
    // The last argument is a boolean (count the "§"): anything other than 0 or 1 gives a zero width.
    const std::string_view v = s; return callVirtual<int>(f, 0x30, static_cast<const std::string_view*>(&v), size, false);
}
float lineHeight(void* f) { return callVirtual<float>(f, 0x38); }            // 0x1680e0
float pixel(void* f) { return callVirtual<float>(f, 0x48); }                 // 0x168140
void emit(void* f, float x, float y, const std::string& s, Color c, float size, float alpha, bool shadow) {
    const float area[4] = {x, 0, y, 0};
    struct { float size; int gap; bool shadow; std::byte pad[7]; } measure{size, 0, shadow, {}}; std::uint64_t caret = 0;
    const std::string copy = s;                    // the DLL passes a copy too
    callVirtual<void>(ui, 0x28, f, area, &copy, static_cast<const Color*>(&c), alpha, 0, static_cast<void*>(&measure), static_cast<void*>(&caret));
}
}
bool ready() { return renderMesh && materialGroup; }
bool locate() {
    renderMesh = callTarget(byGetter(0x140460));
    materialGroup = ripTarget(byGetter(0x13f610), 3, 7);
    // these may be missing: then only images, items or blocks disappear
    storageTable = ripTarget(byGetter(0x13e9b0), 3, 7); uploadImage = byGetter(0x141c90); itemContext = byGetter(0x122ba0); itemRender = callTarget(byGetter(0x169c00)); blockRender = callTarget(byGetter(0x1974c0));
    return ready();
}
void setGame(void* c, void* g) { if (mcGame != g) { fonts.clear(); tried.clear(); } client = c; mcGame = g; }
static void freshMatrices() { auto& b = sdk::backend(); b.matrices.assign(1, sdk::Matrix{}); b.lastMatrix = sdk::Matrix{}; }
static void useScreen(void* context) {             // 0xc4960
    screen = context; tess = field<Tessellator*>(context, 0xB8);
    savedTop = nullptr; freshMatrices();
    if (void* r = field<void*>(client, 0x1C0)) if (void* v = field<void*>(r, 0x468)) camera = field<Vec3>(v, 0x660);
}
void loadMaterials() {                             // separate: without a material, text is still shown
    const auto want = [](void*& m, const char* name) { if (!m) m = material(name); };
    want(materials.fill, "ui_fill_color"); want(materials.textured, "ui_textured"); want(materials.overlay, "selection_overlay");
    want(materials.depthTested, "name_tag_depth_tested"); want(materials.sign, "sign_text"); want(materials.item, "ui_item"); want(materials.crosshair, "ui_crosshair");
}
void beginUI(void* context) {
    ui = context; level = false; useScreen(field<void*>(context, 0x10));
    if (tess && !tess->building() && (!unit || !unit->alive())) {
        tess->begin(1); tess->color(1, 1, 1, 1);
        tess->vertexUV(0, 0, 0, 0, 0); tess->vertexUV(0, 1, 0, 0, 1); tess->vertexUV(1, 1, 0, 1, 1); tess->vertexUV(1, 0, 0, 1, 0);
        unit = std::make_unique<Mesh>(*tess); tess->clear();
    }
}
void beginLevel(void* context) { ui = nullptr; level = true; useScreen(context); }
void finish() {
    if (tess && tess->building()) tess->clear();
    if (clipped) unclip();
    if (savedTop) { std::memcpy(savedTop, base, sizeof base); savedTop = nullptr; touched(); }
    freshMatrices(); ui = screen = nullptr; tess = nullptr;
}
void forget() { kept.clear(); unit.reset(); }
float textWidth(const std::string& s, float size, int id) {
    void* f = font(id); if (!f) return 0;
    return static_cast<float>(measure(f, s, size));
}
float textHeight(float size, int id) { void* f = font(id); return f ? lineHeight(f) * size : 0; }
float fontHeight(float size, int id) {
    void* f = font(id); if (!f) return size * 7.0f;
    const int k = kind(f);
    return size * (k < 2 ? pixel(f) * 7.0f : k == 3 ? 5.51f : lineHeight(f));
}
void text(Vec2 at, const std::string& s, Color c, float size, float alpha, int id, bool shadow) {
    if (void* f = ui ? font(id) : nullptr) emit(f, snap(at.x), snap(at.y - 1.0f), s, c, size, alpha, shadow);
}
void flush() { if (ui) callVirtual<void>(ui, 0x30, 1.0f, std::uint64_t(0)); }   // empty optional

static void middleText(const std::vector<float>& v, const std::string& s) {   // 0xc7960
    void* f = ui ? font(static_cast<int>(v[8])) : nullptr; void* g = gui(); if (!f || !g) return;
    const float size = v[6]; const int k = kind(f);
    const float h = k < 2 ? pixel(f) * 7.0f : k == 3 ? 5.51f : lineHeight(f), off = k == 3 ? 1.57f : 0.0f, unit = k < 2 ? pixel(f) * size : 1.0f;
    const float q = (v[1] - (h * 0.5f + off) * size) * field<float>(g, 0x5C) / unit;
    const float y = (std::ceil(std::trunc(q + std::copysign(0.5f, q)) * unit - 0.001f) + 0.25f) * field<float>(g, 0x60);
    emit(f, snap(v[0]), snap(y - 1.0f), s, {v[2], v[3], v[4], v[5]}, size, v[7], v[9] != 0);
}
static void centeredText(const std::vector<float>& v, const std::string& s) {   // 0xc8650
    void* f = ui ? font(static_cast<int>(v[7])) : nullptr; if (!f) return;
    float x = v[0], y = v[1];
    if (v[9] != 0) x += textWidth(s, v[5], static_cast<int>(v[7])) * -0.5f;
    if (v[10] != 0) y += lineHeight(f) * v[5] * -0.5f;
    emit(f, snap(x), snap(y - 1.0f), s, {v[2], v[3], v[4], sdk::backend().centeredAlpha}, v[5], v[6], v[8] != 0);
}
static void fittedText(const std::vector<float>& v, const std::string& s) {   // 0xc8980
    const int id = static_cast<int>(v[9]); void* f = ui ? font(id) : nullptr; if (!f) return;
    const float wide = textWidth(s, v[7], id), size = wide > 0 ? std::min(v[7], v[6] / wide * v[7]) : v[7];
    const float x = v[11] != 0 ? v[0] + textWidth(s, size, id) * -0.5f : v[0], y = v[12] != 0 ? v[1] + lineHeight(f) * size * -0.5f : v[1];
    emit(f, snap(x), snap(y - 1.0f), s, {v[2], v[3], v[4], v[5]}, size, v[8], v[10] != 0);
}
static void* worldFont() { return font(2); }
static float width3D(void* f, const std::string& s) { return static_cast<float>(measure(f, s, 1.0f)); }
static void text3D(float x, float y, const std::string& s, Color c) {   // 0x168520 then 0x167eb0
    void* f = worldFont(); if (!f || !materials.sign) return;
    const std::string_view v = s; alignas(16) const float none[8]{}; alignas(16) std::byte empty[0x40]{};
    callVirtual<void>(f, 0x20, screen, static_cast<const std::string_view*>(&v), x, y, static_cast<const Color*>(&c), false, false, false, materials.sign, -1, false, 0.0f, static_cast<const void*>(none), static_cast<const void*>(none + 4), 0.0f, 0.0f, static_cast<void*>(empty), false);
}
static void groundText(const std::vector<float>& v, const std::string& s) {   // 0x246690: lying down, facing the sky
    Pushed m; void* f = worldFont(); if (!m.t || !f) return;
    m.translate(v[0], v[1], v[2]);
    for (int i = 0; i < 4; ++i) { const float a = m.t[i], b = m.t[4 + i], c = m.t[8 + i]; m.t[i] = -a * v[7]; m.t[4 + i] = (b * 4.371139e-08f - c) * v[7]; m.t[8 + i] = (-b - c * 4.371139e-08f) * v[7]; }
    touched(); text3D(width3D(f, s) * -0.5f, 0, s, {v[3], v[4], v[5], v[6]});
}
bool hasHead(const std::string& player) { Reference r; return head(player, r, false) != nullptr; }   // 0xd35b0
std::optional<Vec2> toScreen(Vec3 at) {            // 0xca030, 0x163bd0
    void* g = gui(); void* a = client ? field<void*>(client, 0x1A8) : nullptr; void* camera0 = a ? field<void*>(a, 0x1440) : nullptr; if (!g || !camera0) return std::nullopt;
    const float* m = &field<float>(client, 0x360 + 0xC0); const float* p = &field<float>(camera0, 0x408);   // vue, projection
    const float x = at.x - camera.x, y = at.y - camera.y, z = at.z - camera.z;
    const auto row = [&](int i) { return m[i * 4] * x + m[i * 4 + 1] * y + m[i * 4 + 2] * z + m[i * 4 + 3]; };   // l'original transpose d'abord (0x163b50)
    const float depth = row(2); if (depth >= 0) return std::nullopt;
    const float w = field<float>(g, 0x50) * 0.5f, h = field<float>(g, 0x54) * 0.5f;
    return Vec2{w - row(0) * w / depth * p[0], row(1) * h / depth * p[5] + h};
}
float labelHeight(const std::string& s) {          // 0x168370
    void* f = worldFont(); if (!f) return 9.0f;
    const float unit = lineHeight(f) * pixel(f); float h = std::max((pixel(f) - 1.0f) * 4.0f + 8.0f, unit);
    for (const char c : s) if (c == '\n') h += unit;
    return h;
}
bool addImage(const std::string& name, const sdk::Image& image) { return known(name) != nullptr || enroll(name, image); }
static void picture(float x, float y, float w, float h, const float* uv, void* mat, void* texture) {
    if (!texture) { tess->clear(); return; }
    tess->vertexUV(x, y, 0, uv[0], uv[1]); tess->vertexUV(x, y + h, 0, uv[0], uv[1] + uv[3]); tess->vertexUV(x + w, y + h, 0, uv[0] + uv[2], uv[1] + uv[3]); tess->vertexUV(x + w, y, 0, uv[0] + uv[2], uv[1]);
    draw(mat, texture);
}
static void* namedStack(const std::string& name) { const auto& make = sdk::backend().stackNamed; return make ? const_cast<void*>(make(name)) : nullptr; }
static void box(const std::vector<float>& v) {     // 0xca110, twelve edges
    const float x[2] = {v[0] - camera.x, v[3] - camera.x}, y[2] = {v[1] - camera.y, v[4] - camera.y}, z[2] = {v[2] - camera.z, v[5] - camera.z};
    tess->color(v[7], v[8], v[9], v[10]);
    for (int a = 0; a < 2; ++a) for (int b = 0; b < 2; ++b) {
        tess->vertex(x[0], y[a], z[b]); tess->vertex(x[1], y[a], z[b]);
        tess->vertex(x[a], y[0], z[b]); tess->vertex(x[a], y[1], z[b]);
        tess->vertex(x[a], y[b], z[0]); tess->vertex(x[a], y[b], z[1]);
    }
}
void execute(const std::string& op, const std::vector<float>& v, const std::string& s) {
    if (!screen || !tess) return;
    enum Op { None, Begin, End, Tint, Vertex, VertexUV, ColorA, ColorB, Rect, Round, RoundIn, Outline, Circle, Line, Ring, Centered, Quad, Middle, Text, Box,
        Matrix, Image, ImageFile, EndTexture, EndFile, Stack, Block, Item, Flush, Keep, Replay, ReplayTextured, Clip, Unclip, Text3D, Ground, Face, Corner, OutlineIn, Fitted };
    static const std::map<std::string_view, std::pair<Op, int>> ops = {{"debut", {Begin, 1}}, {"fin", {End, 0}}, {"teinte", {Tint, 4}}, {"sommet", {Vertex, 3}}, {"sommetUV", {VertexUV, 5}}, {"couleur4", {ColorA, 4}},
        {"couleurRGBA", {ColorA, 4}}, {"couleur", {ColorB, 5}}, {"rect", {Rect, 8}}, {"arrondi", {Round, 11}}, {"arrondiLot", {RoundIn, 11}}, {"contour", {Outline, 16}}, {"cercle", {Circle, 9}}, {"trait", {Line, 9}},
        {"anneau", {Ring, 10}}, {"texteCentre", {Centered, 11}}, {"quad", {Quad, 8}}, {"texteMilieu", {Middle, 10}}, {"texte", {Text, 10}}, {"boite", {Box, 11}},
        {"matrice", {Matrix, 16}}, {"image", {Image, 4}}, {"imageFichier", {ImageFile, 14}}, {"finTexture", {EndTexture, 0}}, {"finTextureFichier", {EndFile, 1}}, {"pile", {Stack, 5}}, {"bloc", {Block, 0}}, {"objet", {Item, 3}},
        {"vide", {Flush, 0}}, {"memorise", {Keep, 0}}, {"rejoue", {Replay, 0}}, {"rejoueTexture", {ReplayTextured, 0}}, {"cadre", {Clip, 4}}, {"finCadre", {Unclip, 0}}, {"texte3d", {Text3D, 6}}, {"texteSol", {Ground, 8}},
        {"tete", {Face, 3}}, {"teteIso", {Corner, 3}}, {"contourLot", {OutlineIn, 16}}, {"texteAjuste", {Fitted, 13}}};
    const auto k = ops.find(op);
    if (k == ops.end() || v.size() < static_cast<std::size_t>(k->second.second)) return;
    const auto step = [](float a) { return a >= 1.0f ? a : 1.0f; };   // a zero step would loop forever
    switch (k->second.first) {
        case Begin: tess->begin(static_cast<int>(v[0])); break;
        case End: draw(level ? overlay : fill); break;
        case Tint: if (float* t = field<float*>(screen, 0x30)) { std::memcpy(t, v.data(), 16); reinterpret_cast<bool&>(t[4]) = true; } break;
        case Vertex: tess->vertex(v[0], v[1], v[2]); break;
        case VertexUV: tess->vertexUV(v[0], v[1], v[2], v[3], v[4]); break;
        case ColorA: tess->color(v[0], v[1], v[2], v[3]); break;
        case ColorB: tess->color(v[0], v[1], v[2], v[4]); break;
        case Rect: tess->rect(v[0], v[1], v[2], v[3], v[4], v[5], v[6], v[7]); break;
        case Round: tess->begin(2); tess->rounded(v[0], v[1], v[2], v[3], step(v[4]), {v[5], v[6], v[7], v[8]}, v[10]); draw(fill); break;
        case RoundIn: tess->rounded(v[0], v[1], v[2], v[3], step(v[4]), {v[5], v[6], v[7], v[8]}, v[10], static_cast<int>(v[9])); break;
        case Outline: tess->begin(2); tess->outline(v[0], v[1], v[2], v[3], step(v[4]), {v[5], v[6], v[7], v[8]}, {v[9], v[10], v[11], v[12]}, v[13], v[15]); draw(fill); break;
        case OutlineIn: tess->outline(v[0], v[1], v[2], v[3], step(v[4]), {v[5], v[6], v[7], v[8]}, {v[9], v[10], v[11], v[12]}, v[13], v[15], static_cast<int>(v[14])); break;
        case Fitted: fittedText(v, s); break;
        case Circle: tess->circle({v[0], v[1]}, {v[2], v[3]}, {v[4], v[5], v[6], v[7]}, step(v[8])); break;
        case Line: tess->line({v[0], v[1]}, {v[2], v[3]}, v[4], {v[5], v[6], v[7], v[8]}); break;
        case Ring: tess->ring({v[0], v[1]}, {v[2], v[3]}, {v[4], v[5], v[6], v[7]}, step(v[8]), v[9]); break;
        case Quad: tess->begin(1); for (int i = 0; i < 8; i += 2) tess->vertex(v[i], v[i + 1]); draw(fill); break;
        case Centered: centeredText(v, s); break;
        case Middle: middleText(v, s); break;
        case Text: text({v[0], v[1]}, s, {v[2], v[3], v[4], v[5]}, v[6], v[7], static_cast<int>(v[8]), v[9] != 0); break;
        case Box: box(v); break;
        case Matrix: transform(v.data()); break;
        case Flush: flush(); break;
        case Clip: clip(v.data()); break;
        case Unclip: unclip(); break;
        case Image: {                               // 0xccf90: does not touch the current batch of shapes, the menu depends on it
            void* t = own(s); Pushed m; if (!t || !m.t || !unit) break;
            m.translate(v[0], v[1], 0); m.scale(v[2], v[3], 1); show(*unit, materials.textured, t); break;
        }
        case ImageFile: { Reference r; tess->begin(1); tess->color(v[9], v[10], v[11], v[13]); picture(v[0], v[1], v[2], v[3], &v[4], materials.textured, ask(onDisk(s), 2, r)); break; }   // 0xc8c40
        case EndTexture: { Reference r; if (void* t = ask(s, 0, r)) draw(level ? materials.depthTested : materials.textured, t); else tess->clear(); break; }
        case EndFile: { Reference r; if (void* t = ask(onDisk(s), 2, r)) draw(v[0] != 0 ? materials.textured : materials.depthTested, t); else tess->clear(); break; }
        case Stack: item(const_cast<void*>(sdk::backend().drawnStack), v[0], v[1], v[2], v[3], v[4] != 0); break;
        case Item: item(namedStack(s), v[0], v[1], 1.0f, v[2], false); break;
        case Block: block(const_cast<void*>(sdk::backend().drawnStack)); break;
        case Keep: { auto& m = kept[std::atoi(s.c_str())]; m.reset(); if (tess->building() && hasVertices()) m = std::make_unique<Mesh>(*tess); tess->clear(); break; }
        case Replay: if (const auto m = kept.find(std::atoi(s.c_str())); m != kept.end() && m->second) show(*m->second, level ? overlay : fill); break;
        case ReplayTextured: {
            const auto m = kept.find(std::atoi(s.c_str())); const auto space = s.find(' '); if (m == kept.end() || !m->second || space == std::string::npos) break;
            Reference r; if (void* t = ask(s.substr(space + 1), 0, r)) show(*m->second, level ? materials.sign : materials.textured, t);
            break;
        }
        case Text3D: text3D(v[0], v[1], s, {v[2], v[3], v[4], v[5]}); break;
        case Ground: groundText(v, s); break;
        case Face: face(v.data(), s); break;
        case Corner: corner(v.data(), s); break;
        default: break;
    }
}
void outlineBlock(const sdk::Box& box, bool through, const Color* inside, const Color* edge, float width) {
    if (!tess || !screen || tess->building()) return;
    void* mat = through ? materials.fill : materials.depthTested; constexpr float out = 0.001f;
    const Vec3 at{box.min.x - camera.x, box.min.y - camera.y, box.min.z - camera.z}, size{box.max.x - box.min.x, box.max.y - box.min.y, box.max.z - box.min.z};
    const auto tint = [](const Color& c) { if (float* t = field<float*>(screen, 0x30)) { std::memcpy(t, &c, 16); reinterpret_cast<bool&>(t[4]) = true; } };
    struct Corner { float u, v; };
    // Six sides, each seen from outside: axis, side, and whether u and v are swapped to keep the same orientation.
    const auto put = [&](int axis, bool high, Corner c) {
        float p[3]; p[axis] = high ? 1 + out : -out; p[(axis + 1) % 3] = c.u; p[(axis + 2) % 3] = c.v;
        tess->vertex(at.x + p[0] * size.x, at.y + p[1] * size.y, at.z + p[2] * size.z);
    };
    const auto sides = [&](auto&& f) { for (int axis = 0; axis < 3; ++axis) for (const bool high : {false, true}) f([&, axis, high](Corner c) { put(axis, high, high ? c : Corner{c.v, c.u}); }); };
    const float low = width - out, up = 1 + out - width;
    if (inside) {
        tint(*inside); tess->begin(2);
        sides([&](auto&& p) { const Corner q[4] = {{low, low}, {up, low}, {up, up}, {low, up}}; for (const int k : {0, 1, 2, 0, 2, 3}) p(q[k]); });
        draw(mat);
    }
    if (edge) {
        tint(*edge);
        if (width > 0) {
            tess->begin(2);
            sides([&](auto&& p) {
                const Corner o[4] = {{-out, -out}, {1 + out, -out}, {1 + out, 1 + out}, {-out, 1 + out}}, i[4] = {{low, low}, {up, low}, {up, up}, {low, up}};
                for (int k = 0; k < 4; ++k) { const int n = (k + 1) % 4; for (const Corner& c : {o[k], o[n], i[n], o[k], i[n], i[k]}) p(c); }
            });
        } else {                                   // twelve lines
            tess->begin(4);
            for (int axis = 0; axis < 3; ++axis) for (int k = 0; k < 4; ++k) for (int end = 0; end < 2; ++end) {
                float p[3]; p[axis] = end ? 1 + out : -out; p[(axis + 1) % 3] = k & 1 ? 1 + out : -out; p[(axis + 2) % 3] = k & 2 ? 1 + out : -out;
                tess->vertex(at.x + p[0] * size.x, at.y + p[1] * size.y, at.z + p[2] * size.z);
            }
        }
        draw(mat);
    }
    white();
}
bool crosshair(const std::string& file, void* texture, Vec2 at, Vec2 size, Color c, bool inverted) {
    if (!tess || !screen || tess->building()) return false;
    Reference r; if (!file.empty()) texture = ask(onDisk(file), 2, r);
    if (!texture) return false;
    white(); tess->begin(1); tess->color(c.r, c.g, c.b, c.a); const float uv[4] = {0, 0, 1, 1};
    picture(at.x, at.y, size.x, size.y, uv, inverted ? materials.crosshair : materials.textured, texture); return true;
}
}
