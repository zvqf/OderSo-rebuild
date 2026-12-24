#pragma once
#include <cstdint>
#include <functional>
#include <optional>
#include <span>
#include <string_view>
#include <vector>
namespace memory {
struct Pattern {
    std::vector<int> bytes;                        // -1 = "?"
    static std::optional<Pattern> parse(std::string_view text);
};
const std::uint8_t* find(std::span<const std::uint8_t> image, const Pattern& p);
const std::uint8_t* resolveRelative(const std::uint8_t* at, int dispOffset, int length);   // ex. 0x16a920: (3, 7)

struct Signature { std::uint64_t key; std::uint32_t mask; std::uint32_t scanRva; const char* pattern; const char* usedBy; };
extern const std::span<const Signature> signatures;

// Writes into the game's code. The DLL uses VirtualProtect; here everything goes to the Backend, which does nothing by default.
struct Backend {
    std::function<void*(std::uintptr_t near, std::size_t size)> allocate;   // 0xb44f0
    std::function<std::uintptr_t(std::uint32_t scanRva)> resolve;
    std::function<void(std::uintptr_t at, std::span<const std::uint8_t> bytes)> write;
    std::function<void(std::uintptr_t at, std::span<std::uint8_t> out)> read;
};
Backend& backend();
std::uintptr_t address(std::uint32_t scanRva);                              // 0 if not found
void patch(std::uintptr_t at, std::span<const std::uint8_t> bytes);         // 0x51260
void nop(std::uintptr_t at, std::size_t count);                             // 0x51130
void backup(std::uintptr_t at, std::span<std::uint8_t> out);                // 0x511c0
// Replaces a 32-bit relative displacement so it points at `target` (nearby allocation: 0xb44f0).
void redirect(std::uintptr_t displacementAt, const void* target);
// Variable the game's code can read through a 32-bit displacement; aligned on 16 bytes (movaps).
void* allocateNear(std::uintptr_t at, std::size_t size);                    // 0xb44f0
void releaseNear(void* p);                                                  // 0xb4b00
std::int32_t readDisplacement(std::uintptr_t at);
}
