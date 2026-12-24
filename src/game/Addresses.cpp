#include <cstring>
#include <emmintrin.h>
#include <intrin.h>
#include <atomic>
#include <thread>
#include "../core/Memory.h"
#include "Addresses.h"
namespace game {
static std::vector<std::uintptr_t> found;
Module32 describe(const void* imageBase) {
    Module32 m; m.base = static_cast<const std::uint8_t*>(imageBase);
    const auto u32 = [&](std::size_t o) { std::uint32_t v; std::memcpy(&v, m.base + o, 4); return v; };
    const auto u16 = [&](std::size_t o) { std::uint16_t v; std::memcpy(&v, m.base + o, 2); return v; };
    const std::uint32_t pe = u32(0x3C); const int sections = u16(pe + 6); const std::uint32_t table = pe + 24 + u16(pe + 20);
    for (int i = 0; i < sections; ++i)
        if (!std::memcmp(m.base + table + 40 * i, ".text\0\0", 8)) m.code = {m.base + u32(table + 40 * i + 12), u32(table + 40 * i + 8)};
    return m;
}
// Two fixed bytes act as an anchor (SSE2), then the whole pattern is compared.
static std::uintptr_t search(std::span<const std::uint8_t> code, const memory::Pattern& p) {
    const int n = static_cast<int>(p.bytes.size()); int first = -1, second = -1;
    static const auto common = [](int b) { return b == 0x48 || b == 0x00 || b == 0x8B || b == 0xFF || b == 0x0F || b == 0x24 || b == 0x89 || b == 0xCC || b == 0x4C || b == 0x41; };
    for (const bool rareOnly : {true, false})
        for (int i = 0; i < n; ++i) {
            if (p.bytes[i] < 0 || (rareOnly && common(p.bytes[i])) || i == first) continue;
            if (first < 0) first = i; else if (second < 0) second = i;
        }
    if (first < 0) return 0;
    if (second < 0) second = first;
    const __m128i a = _mm_set1_epi8(static_cast<char>(p.bytes[first])), b = _mm_set1_epi8(static_cast<char>(p.bytes[second]));
    const std::uint8_t* d = code.data(); const std::size_t size = code.size();
    const auto matches = [&](std::size_t i) { for (int j = 0; j < n; ++j) if (p.bytes[j] >= 0 && d[i + j] != p.bytes[j]) return false; return true; };
    std::size_t i = 0;
    for (; i + n + 16 <= size; i += 16) {
        const __m128i x = _mm_cmpeq_epi8(a, _mm_loadu_si128(reinterpret_cast<const __m128i*>(d + i + first)));
        const __m128i y = _mm_cmpeq_epi8(b, _mm_loadu_si128(reinterpret_cast<const __m128i*>(d + i + second)));
        unsigned mask = _mm_movemask_epi8(_mm_and_si128(x, y)); unsigned long bit;
        while (_BitScanForward(&bit, mask)) { mask &= mask - 1; if (matches(i + bit)) return reinterpret_cast<std::uintptr_t>(d + i + bit); }
    }
    for (; i + n <= size; ++i) if (matches(i)) return reinterpret_cast<std::uintptr_t>(d + i);
    return 0;
}
int scanAll(const Module32& m, unsigned threads) {
    found.assign(memory::signatures.size(), 0);
    if (m.code.empty()) return 0;
    std::atomic<std::size_t> next{0}; std::atomic<int> hits{0};
    const auto work = [&] {
        for (std::size_t i; (i = next++) < memory::signatures.size();)
            if (const auto p = memory::Pattern::parse(memory::signatures[i].pattern)) if ((found[i] = search(m.code, *p)) != 0) ++hits;
    };
    std::vector<std::thread> pool;
    for (unsigned i = 1; i < threads; ++i) pool.emplace_back(work);
    work();
    for (auto& t : pool) t.join();
    return hits;
}
void assume(std::uint64_t key, std::uintptr_t at) {
    found.resize(memory::signatures.size());
    for (std::size_t i = 0; i < found.size(); ++i) if (memory::signatures[i].key == key) found[i] = at;
}
std::uintptr_t byKey(std::uint64_t key) {
    for (std::size_t i = 0; i < found.size(); ++i) if (memory::signatures[i].key == key && found[i]) return found[i];   // a key can have two patterns
    return 0;
}
static const struct { std::uint32_t rva; std::uint64_t key; } getters[] = {
#include "Getters.inc"
};
std::uintptr_t byGetter(std::uint32_t rva) {
    for (const auto& g : getters) if (g.rva == rva) return byKey(g.key);
    return 0;
}
std::uintptr_t callTarget(std::uintptr_t at) { return ripTarget(at, 1, 5); }
std::uintptr_t ripTarget(std::uintptr_t at, int off, int length) {
    if (!at) return 0;
    std::int32_t d; std::memcpy(&d, reinterpret_cast<const void*>(at + off), 4);
    return at + length + d;
}
}
