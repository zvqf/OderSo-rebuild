#pragma once
// Finds in the loaded game the addresses the original looks for by signature (table 0x978470).
#include <cstdint>
#include <span>
#include <string>
#include <vector>
namespace game {
struct Module32 { const std::uint8_t* base = nullptr; std::span<const std::uint8_t> code; };
Module32 describe(const void* imageBase);          // .text section of an already loaded PE image
int scanAll(const Module32& module, unsigned threads = 4);   // returns the number of signatures found
void assume(std::uint64_t key, std::uintptr_t at);  // forces an address (tests outside the game)
std::uintptr_t byKey(std::uint64_t key);           // first match, 0 if missing
std::uintptr_t byGetter(std::uint32_t rva);        // original function that reads this address
std::uintptr_t callTarget(std::uintptr_t at);      // E8 rel32
std::uintptr_t ripTarget(std::uintptr_t at, int displacementAt, int length);
}
