#include <cmath>
#include <cstring>
#include <deque>
#include <memory>
#include <unordered_map>
#include "Addresses.h"
#include "World.h"
namespace game::world {
namespace {
template <class F> F at(std::uint32_t getter) { return reinterpret_cast<F>(byGetter(getter)); }
template <class F> F through(std::uint32_t getter) { return reinterpret_cast<F>(callTarget(byGetter(getter))); }

// ---- Built items ------------------------------------------------------------------------------------------------
std::uintptr_t stackTable() { static const std::uintptr_t t = ripTarget(byGetter(0x16A9F0), 3, 7); return t; }
struct GameStack {                                 // game ItemStack, released by its own destructor
    alignas(16) std::byte raw[0x100]{};
    GameStack() = default; GameStack(const GameStack&) = delete; GameStack& operator=(const GameStack&) = delete;
    ~GameStack() { if (field<void*>(raw, 0)) callVirtual<void>(raw, 0, 0); }   // 0x174b00
};
using Made = std::shared_ptr<GameStack>;
Made fromItem(void* item) {                        // 0x16aad0
    const std::uintptr_t table = stackTable(); if (!item || !table) return nullptr;
    auto s = std::make_shared<GameStack>(); field<std::uintptr_t>(s->raw, 0) = table;
    callVirtual<void>(s->raw, 0x18, item, 1, 0);
    return s;
}
Made fromTag(void* compound) {                     // 0x16a920 then 0x16abb0
    static const auto load = through<void (*)(void*, void*)>(0x16AC80); const std::uintptr_t table = stackTable(); if (!load || !table || !compound) return nullptr;
    auto s = std::make_shared<GameStack>(); field<std::uintptr_t>(s->raw, 0) = table;
    load(s->raw, compound); field<std::uint64_t>(s->raw, 0x28) = 0;
    return s;
}
// NBT tags: the original embeds its own (0x7a5870 and following), so do we.
struct Nbt {
    virtual ~Nbt() = default; virtual void deleteChildren() {} virtual void write(void*) const {} virtual void* load(void* out, void*) { return out; }
    virtual std::string toString() const { return {}; } virtual int getId() const = 0; virtual bool equals(const Nbt&) const { return false; }
    virtual void print(void*) const {} virtual void print(const std::string&, void*) const {} virtual void copy(void** out) const { *out = nullptr; } virtual std::uint64_t hash() const { return 0; }
};
struct Byte : Nbt { std::uint8_t v; explicit Byte(std::uint8_t x) : v(x) {} int getId() const override { return TagByte; } };
struct Short : Nbt { std::int16_t v; explicit Short(std::int16_t x) : v(x) {} int getId() const override { return TagShort; } };
struct Text : Nbt { std::string v; explicit Text(std::string x) : v(std::move(x)) {} int getId() const override { return TagString; } };
struct Compound : Nbt { TagMap map; int getId() const override { return TagCompound; } };
static_assert(sizeof(Text) <= sizeof(Tag::data) && offsetof(Text, v) == 8 && offsetof(Compound, map) == 8 && sizeof(Tag) == 0x30);
Made byName(const std::string& name, int data) {   // like Waila (0x16ffe0): a stack written as NBT, read back by the game
    Compound c; Text* text = nullptr;
    { Tag& t = c.map["Count"]; new (t.data) Byte(1); t.type = TagByte; }
    { Tag& t = c.map["Damage"]; new (t.data) Short(static_cast<std::int16_t>(data)); t.type = TagShort; }
    { Tag& t = c.map["Name"]; text = new (t.data) Text(name); t.type = TagString; }
    { Tag& t = c.map["WasPickedUp"]; new (t.data) Byte(0); t.type = TagByte; }
    Made s = fromTag(&c); text->~Text();
    return s;
}
std::map<void*, Made> byItem; std::map<std::pair<std::string, int>, Made> named; std::map<const void*, Made> ofBlock;
void* handle(const Made& s) { return s ? s->raw : nullptr; }

// ---- Blocks and chunks -------------------------------------------------------------------------------------------
void* here = nullptr;                              // the player's BlockSource, read again every tick
std::unordered_map<const void*, sdk::BlockView> views;
void* typeOf(void* block) { return block ? field<void*>(block, 0x68) : nullptr; }
const sdk::BlockView* view(void* block) {
    void* type = typeOf(block); if (!type) return nullptr;
    const auto known = views.find(block); if (known != views.end()) return &known->second;
    sdk::BlockView v; v.handle = block; v.id = field<std::uint16_t>(type, 0x17E); v.data = field<std::uint16_t>(block, 0x50);
    v.name = field<std::string>(type, 0xE8); v.shortName = field<std::string>(type, 0x98); v.layer = field<std::uint8_t>(type, 0x162);
    if (void* m = field<void*>(type, 0x28)) { v.material = field<int>(m, 0); v.liquid = field<bool>(m, 5); }
    if (void* states = child(&field<std::byte>(block, 0xF0), "states")) if (TagMap* m = tags(states)) for (auto& [key, t] : *m) {   // 0x1d6b20
        std::string text;
        switch (t.type) {
            case TagByte: text = field<std::uint8_t>(t.data, 8) ? "true" : "false"; break;
            case TagShort: text = std::to_string(field<std::int16_t>(t.data, 8)); break;
            case TagInt: text = std::to_string(field<int>(t.data, 8)); break;
            case TagString: text = field<std::string>(t.data, 8); break;
            default: continue;
        }
        v.states.emplace_back(key, std::move(text));
    }
    return &views.emplace(block, std::move(v)).first->second;
}
void* blockAt(BlockPos p) { return here ? callVirtual<void*>(here, 0x10, static_cast<const BlockPos*>(&p)) : nullptr; }      // 0x174510
void* liquidAt(BlockPos p) { return here ? callVirtual<void*>(here, 0x28, static_cast<const BlockPos*>(&p)) : nullptr; }    // 0x196590
void* chunkOf(int cx, int cz) { const int at[2] = {cx, cz}; return here ? callVirtual<void*>(here, 0x148, static_cast<const int*>(at)) : nullptr; }   // 0x1967a0
std::uint64_t fnv(std::uint32_t v) { std::uint64_t h = 0xcbf29ce484222325ull; for (int i = 0; i < 4; ++i) h = (h ^ (v >> (8 * i) & 0xFF)) * 0x100000001b3ull; return h; }
void* loadedChunk(int cx, int cz) {                // 0x196e80: table of loaded chunks
    void* source = here ? field<void*>(here, 0x28) : nullptr; void* buckets = source ? field<void*>(source, 0x88) : nullptr; if (!buckets) return nullptr;
    std::uint64_t h = fnv(cx) + 0x9e3779b9; h = ((h >> 2) + 0x9e3779b9 + h * 0x40 + fnv(cz)) ^ h;
    const std::size_t slot = (h & field<std::uint64_t>(source, 0xA0)) * 0x10; void* end = field<void*>(source, 0x78); void* n = field<void*>(buckets, slot + 8); void* first = field<void*>(buckets, slot);
    if (n == end) return nullptr;
    for (int guard = 0; n && guard < 4096; ++guard, n = field<void*>(n, 8)) {
        if (field<int>(n, 0x10) == cx && field<int>(n, 0x14) == cz) {
            void* chunk = field<void*>(n, 0x18);
            return chunk && field<std::uint8_t>(chunk, 0xF0) == 0x0B && field<bool>(chunk, 0x10D1) ? chunk : nullptr;   // 0x1627f0
        }
        if (n == first) break;
    }
    return nullptr;
}
std::byte* section(void* chunk, int i) {           // 0x1626d0
    auto* from = field<std::byte*>(chunk, 0x140); const auto n = (field<std::byte*>(chunk, 0x148) - from) / 0x68;
    return from && i >= 0 && i < n ? from + i * std::ptrdiff_t(0x68) : nullptr;
}
int floorHeight() { return sdk::backend().minHeight; }
}

std::optional<sdk::ItemStack> stack(void* s) {
    void* shared = s ? field<void*>(s, 8) : nullptr; void* item = shared ? field<void*>(shared, 0) : nullptr; if (!item) return std::nullopt;
    sdk::ItemStack r; r.handle = s; r.name = field<std::string>(item, 0xD8); r.count = field<std::uint8_t>(s, 0x22); r.rarity = field<std::uint8_t>(item, 0x1BC);
    r.sword = r.name.find("sword") != std::string::npos;
    r.maxDamage = callVirtual<short>(item, 0x120);   // 0x16a260
    void* data = field<void*>(s, 0x10);
    if (const int* d = tag<int>(data, "Damage", TagInt)) r.damage = static_cast<std::uint16_t>(*d);   // 0x169e70
    const TagMap* all = tags(data);
    r.enchanted = r.name == "enchanted_golden_apple" || r.name == "experience_bottle" || (all && all->find(std::string_view("ench")) != all->end());   // 0x16ad60
    if (void* type = field<void*>(item, 0x178)) if (void* b = field<void*>(type, 0x240)) r.lightLevel = field<std::uint8_t>(b, 0xA4);   // 0x193e30
    return r;
}
void* slotOf(void* container, int i) { return container ? callVirtual<void*>(container, 0x38, i) : nullptr; }
void* region(void* player) { void** r = static_cast<void**>(component(player, 0xA2E26A5A, 16)); return r ? *r : nullptr; }

void readBody(void* player) {
    auto& b = sdk::backend(); here = region(player);
    for (auto& a : b.armor) a.reset();
    b.effects.clear(); b.mainHandFood.reset();
    if (void* e = component(player, 0xB06141A9, 16)) for (int i = 0; i < 4; ++i) b.armor[i] = stack(slotOf(field<void*>(e, 8), i));   // 0x192d90
    if (void* v = component(player, 0xE6A1B550, 0x18)) {
        static const std::uintptr_t table = ripTarget(byGetter(0x166040), 3, 7);
        for (auto* e = field<std::byte*>(v, 0); e && e < field<std::byte*>(v, 8) && b.effects.size() < 64; e += 0x90) {
            sdk::Effect f; f.id = field<int>(e, 0); f.duration = field<int>(e, 4); f.amplifier = field<int>(e, 0x20);
            if (table && f.id > 0 && f.id < 0x26) if (void* k = reinterpret_cast<void**>(table)[f.id]) f.name = field<std::string>(k, 0xB0);
            b.effects.push_back(std::move(f));
        }
    }
    if (const Vec2* h = static_cast<Vec2*>(component(player, 0xBABE7211, 8))) b.headYaw = h->x;
    if (void* d = field<void*>(player, 0x1C8)) { b.minHeight = field<std::int16_t>(d, 0xC8); b.maxHeight = field<std::int16_t>(d, 0xCA); }
    if (b.mainHand) if (void* shared = field<void*>(const_cast<void*>(b.mainHand->handle), 8)) if (void* item = field<void*>(shared, 0)) if (void* food = field<void*>(item, 0x1C8))
        b.mainHandFood = sdk::Food{field<int>(food, 0x10), field<float>(food, 0x14), field<bool>(food, 0x7C)};
}
void readTarget(void* player) {
    auto& b = sdk::backend(); b.targetBox.reset(); b.target = {}; b.target.found = false; here = region(player);
    void* level = field<void*>(player, 0x1D8); void* hit = level ? field<void*>(level, 0x1E8) : nullptr; if (!hit) return;
    b.hit.face = field<std::uint8_t>(hit, 0x1C);
    const int type = field<int>(hit, 0x18);
    if (type == 0) {
        const BlockPos p = field<BlockPos>(hit, 0x20); void* block = blockAt(p); void* kind = typeOf(block); if (!kind) return;
        const sdk::BlockView* v = view(block); b.target.name = v->name; b.target.shortName = v->shortName; b.target.found = true;
        float raw[6]{};
        if (const float* box = callVirtual<const float*>(kind, 0x40, block, here, static_cast<const BlockPos*>(&p), static_cast<float*>(raw))) b.targetBox = sdk::Box{{box[0], box[1], box[2]}, {box[3], box[4], box[5]}};   // 0x195e20
        const auto known = ofBlock.find(block); const Made made = known != ofBlock.end() ? known->second : (ofBlock[block] = byName(v->name, v->data));
        if (made) b.target.item = stack(made->raw).value_or(sdk::ItemStack{});
    } else if (void* control = field<void*>(hit, 0x40); type == 1 && field<void*>(hit, 0x38) && control && field<long>(control, 8) != 0) {   // 0x169100
        void* reg = static_cast<std::byte*>(field<void*>(hit, 0x38)) + 0x30;   // here the full registry: its tables are 0x30 further
        void** p = static_cast<void**>(componentOf(reg, field<std::uint32_t>(hit, 0x48), 0x85B93800, 8)); void* a = p ? *p : nullptr; if (!a) return;
        b.target.found = true;
        if (const auto* x = static_cast<std::uint8_t*>(component(a, 0xC67426F3, 0x18))) b.target.excluded = (*x & 0x20) != 0;   // 0x173870
        if (void* d = component(a, 0xDEB6534F, 0xB0)) { b.target.shortName = field<std::string>(d, 0x20); b.target.name = field<std::string>(d, 0x88); }
        void* entry = nullptr; if (synched(a, 4, 4, entry)) b.target.nametag = field<std::string>(entry, 0x10);   // 0x173950
        if (void* list = component(a, 0xFD3B0613, 0x50))
            for (auto* e = field<std::byte*>(list, 0x18); e != field<std::byte*>(list, 0x20); e += 0x88)
                if (void* d = field<void*>(e, 8)) b.target.attributes[field<std::string>(d, 0x10)] = {field<float>(e, 0x74), field<float>(e, 0x78), field<float>(e, 0x7C)};
    }
}
void readHovered(void* manager) {                  // 0x1f2f90, 0x4cf3c0
    auto& h = sdk::backend().hovered; static const auto slotItem = through<void* (*)(void*, void*, int)>(0x15D590); if (!manager || !slotItem) return;
    void* selection = static_cast<std::byte*>(manager) + 0x1098; const int slot = field<int>(selection, 0x20);
    void* s = slotItem(manager, selection, slot); const bool moved = slot != h.slot;
    h.slot = slot; h.item = stack(s); h.mapId = 0;
    if (!h.item) { h.hasItems = false; h.items.clear(); h.label.clear(); return; }
    void* data = field<void*>(s, 0x10);
    if (const auto* id = tag<std::int64_t>(data, "map_uuid", TagInt64)) h.mapId = *id;
    if (!moved) return;
    static std::deque<std::vector<Made>> kept;     // a module may still draw the old ones: freed much later
    if (kept.size() > 32) kept.pop_front();
    kept.emplace_back(); h.items.clear(); h.hasItems = false; h.label.clear();
    if (void* list = tag<std::byte>(data, "Items", TagList)) {
        h.hasItems = true;
        // ListTag: vector of pointers right after the virtual table; "tag" already returns that vector
        for (void** p = field<void**>(list, 0); p && p != field<void**>(list, 8) && h.items.size() < 54; ++p) {
            const auto* at = tag<std::uint8_t>(*p, "Slot", TagByte); const Made made = fromTag(*p); if (!at || !made) continue;
            kept.back().push_back(made); if (auto i = stack(made->raw)) h.items.emplace_back(*at, *i);
        }
    }
    static const auto label = at<void (*)(void*, void*, void*, int)>(0x16A840); void* player = sdk::backend().localPlayer;
    if (label && player) {                         // 0x16a770: name, then the name given by the player if there is one
        struct { std::string name, custom; bool has = false; std::byte rest[0x40]{}; } out;
        label(s, &out, field<void*>(player, 0x1D8), 0); h.label = out.has ? out.custom : out.name;
    }
}
void forget() {
    views.clear(); ofBlock.clear(); here = nullptr;
    auto& b = sdk::backend(); b.target = {}; b.targetBox.reset(); b.hovered = {}; b.effects.clear(); b.mainHandFood.reset(); for (auto& a : b.armor) a.reset();
}

void wire() {
    auto& b = sdk::backend();
    b.worldBlock = [](BlockPos p) { return view(blockAt(p)); };
    b.worldLiquid = [](BlockPos p) { return view(liquidAt(p)); };
    b.chunkLoaded = [](BlockPos p) { void* c = chunkOf(p.x >> 4, p.z >> 4); return c && field<std::uint8_t>(c, 0xF0) == 0x0B; };
    b.blockAt = [](BlockPos p) -> std::optional<sdk::WorldBlock> {
        void* block = blockAt(p); void* type = typeOf(block); if (!type) return std::nullopt;
        sdk::WorldBlock w; w.id = field<std::uint16_t>(type, 0x17E); w.emission = field<std::uint8_t>(block, 0xA4);
        if (w.id != 0) w.solidTop = callVirtual<bool>(type, 0x90, block, 1, 1);   // 0x195e90
        return w;
    };
    b.lightAt = [](BlockPos p) {                   // 0x196b90, 0x14e4c0
        sdk::LightPair out; void* chunk = loadedChunk(p.x >> 4, p.z >> 4); const int above = p.y - floorHeight(); if (!chunk || above < -16) return out;
        const std::byte* s = section(chunk, (above + 1 < 0 ? above + 16 : above + 1) >> 4); if (!s) return out;
        const int i = ((p.z & 15) * 16 + (p.x & 15) * 256 + ((above + 1) & 15)) / 2;
        void* m = const_cast<std::byte*>(s); const auto *sky = field<std::uint8_t*>(m, 8), *lamp = field<std::uint8_t*>(m, 0x10);
        if (sky) out.sky = sky[i]; else if (field<bool>(m, 0x1C)) out.sky = 0xFF;
        if (lamp) out.block = lamp[i];
        return out;
    };
    b.sectionReady = [](int cx, int cz, int y) {   // 0x245d00: same index as the light
        void* chunk = loadedChunk(cx, cz); const int above = y - floorHeight(); if (above < -16) return false;
        std::byte* s = chunk ? section(chunk, (above + 1 < 0 ? above + 16 : above + 1) >> 4) : nullptr;
        const int state = s ? field<int>(s, 0x18) : -1; return state == 0 || state == 7;
    };
    b.chunkInfo = [](int cx, int cz) -> std::optional<sdk::ChunkInfo> {
        void* chunk = loadedChunk(cx, cz); if (!chunk) return std::nullopt;
        sdk::ChunkInfo c; c.state = field<int>(chunk, 0xF4); c.complete = true;
        for (int i = 0; i < 64; ++i) { std::byte* s = section(chunk, i); if (!s) break; ++c.sections; c.states.push_back(field<int>(s, 0x18)); c.complete &= c.states.back() != -1; }
        return c;
    };
    b.mapColors = [](BlockPos from, BlockPos to, int width, int height) -> std::optional<std::vector<std::optional<Color>>> {
        static const auto paint = through<bool (*)(void*, int, const BlockPos*, const BlockPos*, int, int, void*, void*, void*)>(0x1638C0); if (!paint || !here) return std::nullopt;
        struct Pixel { Color c{1, 1, 1, 1}; std::uint64_t set = 0, more = 0; }; static_assert(sizeof(Pixel) == 0x20);
        std::vector<Pixel> pixels(std::size_t(width) * height);
        if (!paint(here, 1, &from, &to, width, height, &pixels, nullptr, nullptr)) return std::nullopt;
        std::vector<std::optional<Color>> out; out.reserve(pixels.size());
        for (const Pixel& p : pixels) out.push_back(p.set ? std::optional(p.c) : std::nullopt);
        return out;
    };
    b.readBlocks = [](BlockPos from, int side, std::vector<const void*>& blocks) {
        static const auto fetch = at<void (*)(void*, const BlockPos*, void*)>(0x162B80); if (!fetch || !here || side <= 0) return false;
        blocks.assign(std::size_t(side) * side * side, nullptr);
        struct { const void **begin, **end; int x, y, z, bottom; } volume{blocks.data(), blocks.data() + blocks.size(), side, side, side, floorHeight()};
        bool all = true;
        for (int cx = from.x >> 4; cx <= (from.x + side - 1) >> 4; ++cx) for (int cz = from.z >> 4; cz <= (from.z + side - 1) >> 4; ++cz)
            if (void* c = chunkOf(cx, cz)) fetch(c, &from, &volume); else all = false;
        return all;
    };
    b.blockNamed = [](const std::string& name) -> const sdk::BlockView* {   // 0x197ab0
        static const auto find = at<void* (*)(std::uintptr_t, const void*, void*)>(0x197C80); static const std::uintptr_t registry = ripTarget(byGetter(0x1979D0), 3, 7); if (!find || !registry) return nullptr;
        struct { std::uint64_t hash = 0xcbf29ce484222325ull; std::string text; const void* last = nullptr; } key; key.text = name;   // HashedString
        for (const unsigned char c : name) key.hash = (key.hash * 0x100000001b3ull) ^ c;
        if (name.empty()) key.hash = 0;
        return view(find(registry, &key, nullptr));
    };
    b.makeStack = [](std::int64_t item) {
        auto& s = byItem[reinterpret_cast<void*>(item)]; if (!s) s = fromItem(reinterpret_cast<void*>(item));
        return s ? stack(s->raw).value_or(sdk::ItemStack{}) : sdk::ItemStack{};
    };
    b.stackNamed = [](const std::string& name) -> const void* {
        const auto key = std::pair(name, 0); const auto known = named.find(key);
        return handle(known != named.end() ? known->second : (named[key] = byName(name, 0)));
    };
    b.stackChanges = [](const void* packet) {      // 0x298b10
        std::vector<sdk::StackChange> out; void* p = const_cast<void*>(packet); if (field<std::uint8_t>(p, 0x168) != 0) return out;
        void* head = field<void*>(p, 0x60); if (!head) return out;
        const auto name = [](void* shared) { void* item = shared ? field<void*>(shared, 8) : nullptr; return item ? field<std::string>(item, 0xD8) : std::string(); };
        for (void* n = field<void*>(head, 0); n != head; n = field<void*>(n, 0)) {
            if (field<int>(n, 0x10) != 0 || field<bool>(n, 0x14)) continue;   // player inventory only
            for (auto* a = field<std::byte*>(n, 0x20); a != field<std::byte*>(n, 0x28); a += 0x200) {
                sdk::StackChange c; c.beforeCount = field<std::uint16_t>(a, 0x20); c.afterCount = field<std::uint16_t>(a, 0x80);
                void* after = field<void*>(a, 0x78); if (!after) continue;
                if (c.beforeCount) c.before = name(field<void*>(a, 0x18));
                c.after = name(after); c.item = field<std::int64_t>(after, 8); out.push_back(std::move(c));
            }
        }
        return out;
    };
}
}
