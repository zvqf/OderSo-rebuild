#pragma once
// Hook engine of the rebuild. The original embeds MinHook (0x727a60); this one does the same job:
// a 5-byte jump to a nearby relay, and a copy of the moved instructions so the game function can be called back.
#include <cstddef>
#include <cstdint>
#include <string>
namespace hook {
// Length of an x64 instruction, 0 if unknown. ripAt: position of the RIP-relative displacement, otherwise 0.
struct Insn { int length = 0; int ripAt = 0; int relAt = 0; int relSize = 0; std::uint8_t op = 0; bool two = false; };
Insn decode(const std::uint8_t* p);

bool create(void* target, void* detour, void** original, std::string* error = nullptr);
void* allocateNear(const void* target, std::size_t size);   // memory less than 2 GB from target, never released
void removeAll();                                  // puts the original bytes back
std::size_t count();
}
