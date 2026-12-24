#pragma once
// Access to game objects: entity components, NBT tags, virtual calls.
#include <cstddef>
#include <cstdint>
#include <map>
#include <string>
#include <string_view>
#include <intrin.h>
#include "Tessellator.h"
namespace game {
template <class R, class... A> R callVirtual(void* o, std::size_t slot, A... a) { return (*reinterpret_cast<R (***)(void*, A...)>(o))[slot / 8](o, a...); }
inline void releaseShared(void* control) {         // the game's std::shared_ptr
    if (!control || _InterlockedDecrement(&field<long>(control, 8)) != 0) return;
    callVirtual<void>(control, 0);
    if (_InterlockedDecrement(&field<long>(control, 12)) == 0) callVirtual<void>(control, 8);
}
// Same lookup as the DLL (0x193400, 0x173ba0, 0x21f500).
inline void* pool(void* reg, std::uint32_t type) {
    if (!reg) return nullptr;
    auto* buckets = field<std::int64_t*>(reg, 0x48); const std::size_t n = field<std::int64_t*>(reg, 0x50) - buckets; auto* dense = field<std::byte*>(reg, 0x68);
    if (!n || !dense) return nullptr;
    for (std::int64_t i = buckets[(n - 1) & type]; i != -1; i = field<std::int64_t>(dense + i * 0x20, 0)) if (field<std::uint32_t>(dense + i * 0x20, 8) == type) return field<void*>(dense + i * 0x20, 0x10);
    return nullptr;
}
inline bool indexOf(void* pool, std::uint32_t id, std::uint32_t& index) {
    if (!pool) return false;
    auto** sparse = field<std::uint32_t**>(pool, 8); const std::size_t page = (id & 0x3FFFF) >> 11;
    if (page >= static_cast<std::size_t>(field<std::uint32_t**>(pool, 0x10) - sparse) || !sparse[page]) return false;
    const std::uint32_t v = sparse[page][id & 0x7FF];
    if (((id & 0xFFFC0000) ^ v) >= 0x3FFFF) return false;   // entity missing or recycled
    index = v & 0x3FFFF; return true;
}
inline void* componentOf(void* reg, std::uint32_t id, std::uint32_t type, std::size_t size, unsigned pageBits = 7) {
    void* p = pool(reg, type); std::uint32_t v;
    if (!indexOf(p, id, v)) return nullptr;
    std::byte* data = field<std::byte**>(p, 0x50)[v >> pageBits];
    return data ? data + (v & ((1u << pageBits) - 1)) * size : nullptr;
}
inline void* component(void* actor, std::uint32_t type, std::size_t size, unsigned pageBits = 7) { return componentOf(field<void*>(actor, 0x10), field<std::uint32_t>(actor, 0x18), type, size, pageBits); }
inline bool hasComponent(void* actor, std::uint32_t type) { std::uint32_t v; return indexOf(pool(field<void*>(actor, 0x10), type), field<std::uint32_t>(actor, 0x18), v); }   // tag without data
inline bool synched(void* actor, int id, int type, void*& entry) {   // 0x14e5e0, 0x14e6e0
    void** list = field<void**>(actor, 0x128); if (!list) return false;
    void** from = static_cast<void**>(list[0]); void** to = static_cast<void**>(list[1]);
    if (!from || to - from <= id || !(entry = from[id])) return false;
    return field<std::uint8_t>(entry, 8) == type;
}
// CompoundTag: virtual table, then a std::map of variants (0x11c0, 0xd8b0).
struct Tag { alignas(8) std::byte data[0x28]{}; std::uint8_t type = 0; };
using TagMap = std::map<std::string, Tag, std::less<>>;
enum TagType : std::uint8_t { TagByte = 1, TagShort, TagInt, TagInt64, TagFloat, TagDouble, TagBytes, TagString, TagList, TagCompound, TagInts };
inline TagMap* tags(void* compound) { return compound && field<void*>(compound, 8) ? &field<TagMap>(compound, 8) : nullptr; }
template <class T> T* tag(void* compound, const char* name, TagType type) {
    TagMap* m = tags(compound); if (!m) return nullptr;
    const auto i = m->find(std::string_view(name));
    return i != m->end() && i->second.type == type ? &field<T>(i->second.data, 8) : nullptr;
}
inline void* child(void* compound, const char* name) {   // 0x150fc0
    TagMap* m = tags(compound); if (!m) return nullptr;
    const auto i = m->find(std::string_view(name)); return i != m->end() && i->second.type == TagCompound ? i->second.data : nullptr;
}
}
