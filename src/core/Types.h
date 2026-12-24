#pragma once
#include <cstddef>
#include <cstdint>
#include <functional>
#include <string>
#include <variant>
#include <vector>

struct Vec2 { float x = 0, y = 0; };
struct Vec3 { float x = 0, y = 0, z = 0; };
struct BlockPos { int x = 0, y = 0, z = 0; };
struct ChunkPos { int x = 0, z = 0; };
struct Color { float r = 0, g = 0, b = 0, a = 1; };

// Compares the rebuilt memory layout with the one observed in the DLL.
#define ODERSO_OFFSET(Class, member, off) \
    static_assert(offsetof(Class, member) == (off), #Class "::" #member " is not at its original offset")

// Method body identified but not translated yet.
#define ODERSO_UNPORTED(rva) (void)0
