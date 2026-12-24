#include "Memory.h"
#include <cstring>
#include <malloc.h>
namespace memory {
static int hex(char c) { return c >= '0' && c <= '9' ? c - '0' : c >= 'A' && c <= 'F' ? c - 'A' + 10 : c >= 'a' && c <= 'f' ? c - 'a' + 10 : -1; }
std::optional<Pattern> Pattern::parse(std::string_view t) {
    Pattern p;
    for (std::size_t i = 0; i < t.size();) {
        if (t[i] == ' ') { ++i; continue; }
        if (t[i] == '?') { p.bytes.push_back(-1); while (i < t.size() && t[i] == '?') ++i; continue; }
        if (i + 1 >= t.size() || hex(t[i]) < 0 || hex(t[i + 1]) < 0) return std::nullopt;
        p.bytes.push_back(hex(t[i]) * 16 + hex(t[i + 1])); i += 2;
    }
    if (p.bytes.empty()) return std::nullopt;
    return p;
}
const std::uint8_t* find(std::span<const std::uint8_t> im, const Pattern& p) {
    const std::size_t n = p.bytes.size();
    for (std::size_t i = 0; i + n <= im.size(); ++i) {
        std::size_t j = 0;
        while (j < n && (p.bytes[j] < 0 || im[i + j] == p.bytes[j])) ++j;
        if (j == n) return im.data() + i;
    }
    return nullptr;
}
const std::uint8_t* resolveRelative(const std::uint8_t* at, int off, int len) {
    std::int32_t d; std::memcpy(&d, at + off, 4); return at + len + d;
}
static const Signature table[] = {
#include "Signatures.inc"
};
const std::span<const Signature> signatures{table};

Backend& backend() { static Backend b; return b; }
std::uintptr_t address(std::uint32_t rva) { return backend().resolve ? backend().resolve(rva) : 0; }
void patch(std::uintptr_t at, std::span<const std::uint8_t> b) { if (at && backend().write) backend().write(at, b); }
void nop(std::uintptr_t at, std::size_t n) { const std::vector<std::uint8_t> b(n, 0x90); patch(at, b); }
void backup(std::uintptr_t at, std::span<std::uint8_t> out) { if (at && backend().read) backend().read(at, out); }
void* allocateNear(std::uintptr_t at, std::size_t size) { return backend().allocate ? backend().allocate(at, size) : _aligned_malloc(size, 16); }
void releaseNear(void* p) { if (!backend().allocate) _aligned_free(p); }   // memory near the game stays reserved: a thread may still read it
std::int32_t readDisplacement(std::uintptr_t at) { std::uint8_t b[4]{}; backup(at, b); std::int32_t d; std::memcpy(&d, b, 4); return d; }
void redirect(std::uintptr_t at, const void* target) {
    const auto d = static_cast<std::int32_t>(reinterpret_cast<std::uintptr_t>(target) - at - 4);
    std::uint8_t b[4]; std::memcpy(b, &d, 4); patch(at, b);
}
}
