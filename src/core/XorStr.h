#pragma once
// String encryption as observed: the encrypted text is copied into a thread_local slot
// on first use, then decrypted in place by XOR with an 8-byte key specific to the string.
// The original keys are drawn at compile time; these are therefore equivalent, not identical.
#include <cstddef>
#include <cstdint>

namespace xorstr {
constexpr std::uint64_t makeKey(const char* s, std::size_t n, std::uint64_t seed) {
    std::uint64_t h = 0xcbf29ce484222325ull ^ (seed * 0x9E3779B97F4A7C15ull);
    for (std::size_t i = 0; i < n; ++i) h = (h ^ static_cast<unsigned char>(s[i])) * 0x100000001b3ull;
    return h | 1;
}
template <std::size_t N, std::uint64_t Key>
struct Encrypted {
    char data[N]{};
    consteval explicit Encrypted(const char (&s)[N]) {
        for (std::size_t i = 0; i < N; ++i) data[i] = static_cast<char>(s[i] ^ static_cast<char>(Key >> (8 * (i % 8))));
    }
};
template <std::size_t N, std::uint64_t Key>
struct Slot {
    char data[N];
    bool encrypted;
    explicit Slot(const Encrypted<N, Key>& e) : encrypted(true) { for (std::size_t i = 0; i < N; ++i) data[i] = e.data[i]; }
    const char* get() {
        if (encrypted) {
            for (std::size_t i = 0; i < N; ++i) data[i] ^= static_cast<char>(Key >> (8 * (i % 8)));
            encrypted = false;
        }
        return data;
    }
};
}
#define XS(str) ([]() -> const char* { \
    constexpr std::uint64_t k = xorstr::makeKey(str, sizeof(str), __LINE__); \
    static constexpr xorstr::Encrypted<sizeof(str), k> enc(str); \
    thread_local xorstr::Slot<sizeof(str), k> slot(enc); \
    return slot.get(); }())
